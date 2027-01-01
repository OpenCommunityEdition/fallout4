#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x142406370
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,0,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142406380 {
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
extern int DAT_146593658;
extern void (*AS3_ThunkFunc1_Method)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method(data + DAT_146593658, text, flag);
}
}   // namespace f4m_142406380

// @f4 0x1424063d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,9,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1424063e0 {
struct RefCountedMember { char pad0[0x18]; int32_t refCount; };
struct SubsystemBlock { char pad0[0x40]; RefCountedMember member; };
struct Subsystem { char pad0[0x208]; SubsystemBlock* block; };
struct OwnerNode { char pad0[0x10]; Subsystem* subsystem; char pad1[0x90]; uint8_t suppressed; };
struct ContextNode { char pad0[0x10]; char* base; };
extern int32_t DAT_146593b48;
extern void (*AS3_ThunkFunc0_Method)(void* adjusted, RefCountedMember** holder);
void AS3_Value_AssignUnsafe(void* target, RefCountedMember** holder);
void GFx_ASStringNode_ReleaseNode(RefCountedMember* holder);
struct CallFrame {
    OwnerNode* owner;
    void* target;
    RefCountedMember* holder;
};

void AS3_ThunkFunc0_Func(void*, OwnerNode* owner, ContextNode* context, void* target)
{
    char* base = context->base;
    CallFrame frame;
    frame.owner = owner;
    frame.target = target;
    OwnerNode* node = frame.owner;
    frame.holder = &node->subsystem->block->member;
    frame.holder->refCount++;
    AS3_ThunkFunc0_Method(base + DAT_146593b48, &frame.holder);
    if (frame.owner->suppressed == 0) {
        AS3_Value_AssignUnsafe(frame.target, &frame.holder);
    }
    RefCountedMember* holder = frame.holder;
    if (--holder->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(holder);
    }
}
}   // namespace f4m_1424063e0

// @f4 0x142406440
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,0,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142406450 {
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
extern int DAT_1465936d8;
extern void (*AS3_ThunkFunc1_Method_2)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_2(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_2(data + DAT_1465936d8, text, flag);
}
}   // namespace f4m_142406450

// @f4 0x1424065f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,1,bool>::Func   as3_marshalling.h:2626
namespace f4m_142406600 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406600
{
    virtual ~NativeBaseA_142406600();
};

struct NativeBaseB_142406600
{
    virtual ~NativeBaseB_142406600();
};

struct NativeTarget_142406600 : NativeBaseA_142406600, NativeBaseB_142406600
{
};

extern void (NativeTarget_142406600::*AS3_ThunkFunc0_Method_2)(bool& result);

struct CallState_142406600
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

struct CallArgs_142406600
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406600* target;  // 0x10
};

struct ResultValue_142406600
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406600(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406600
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406600 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406600* state;
    ResultSlot_142406600* out;
    bool result;
};

void AS3_ThunkFunc0_Func_2(void* self, CallState_142406600* state, CallArgs_142406600* args, ResultSlot_142406600* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_2)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406600* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406600(flag);
    }
}
}   // namespace f4m_142406600

// @f4 0x142406660
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,1,bool>::Func   as3_marshalling.h:2626
namespace f4m_142406670 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406670
{
    virtual ~NativeBaseA_142406670();
};

struct NativeBaseB_142406670
{
    virtual ~NativeBaseB_142406670();
};

struct NativeTarget_142406670 : NativeBaseA_142406670, NativeBaseB_142406670
{
};

extern void (NativeTarget_142406670::*AS3_ThunkFunc0_Method_3)(bool& result);

struct CallState_142406670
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

struct CallArgs_142406670
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406670* target;  // 0x10
};

struct ResultValue_142406670
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406670(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406670
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406670 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406670* state;
    ResultSlot_142406670* out;
    bool result;
};

void AS3_ThunkFunc0_Func_3(void* self, CallState_142406670* state, CallArgs_142406670* args, ResultSlot_142406670* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_3)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406670* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406670(flag);
    }
}
}   // namespace f4m_142406670

// @f4 0x142406780
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::MakeClassTraits   as3_obj_gfx_extensions.cpp:328
namespace f4m_142406790 {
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
extern const ClassInfo AS3_fl_gfx_ExtensionsCI;
extern const void* const DAT_142f17110[];
extern const void* const DAT_142f17170[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f17110;
    }
    static Pickable<Extensions> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class Extensions;
}}

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t EDGEAA_INHERIT;
    uint32_t EDGEAA_ON;
    uint32_t EDGEAA_OFF;
    uint32_t EDGEAA_DISABLE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(ClassTraits::fl_gfx::Extensions& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f17170;
        EDGEAA_INHERIT = 0;
        EDGEAA_ON = 1;
        EDGEAA_OFF = 2;
        EDGEAA_DISABLE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f145b0 (TypeInfo "Extensions", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::Extensions> ClassTraits::fl_gfx::Extensions::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Extensions> ctr(new (mh) Extensions(vm, AS3_fl_gfx_ExtensionsCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::Extensions> itr(static_cast<InstanceTraits::fl_gfx::Extensions*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_ExtensionsCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::Extensions> cl(new (mh) Classes::fl_gfx::Extensions(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142406790

// @f4 0x142406870
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142406880 {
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
extern int DAT_1465936f8;
extern void (*AS3_ThunkFunc1_Method_3)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_3(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_3(data + DAT_1465936f8, text, flag);
}
}   // namespace f4m_142406880

// @f4 0x1424068d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,2,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1424068e0 {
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
extern int DAT_146593678;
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
        AS3_ThunkFunc1_Method_4(DAT_146593678 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1424068e0

// @f4 0x142406a50
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::MakeClassTraits   as3_obj_gfx_keyboardeventex.cpp:102
namespace f4m_142406a60 {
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

extern "C" void fl_events_KeyboardEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_KeyboardEvent_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_gfx_KeyboardEventExCI;
extern const void* const DAT_142f17c90[];
extern const void* const DAT_142f17c10[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_KeyboardEvent_ctor(this, vm, ci);
        vtable = DAT_142f17c90;
    }
    static Pickable<KeyboardEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_KeyboardEvent_ctor_2(this, vm, ci);
        vtable = DAT_142f17c10;
    }
};
}}

namespace Classes { namespace fl_gfx {
class KeyboardEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16190 (TypeInfo "KeyboardEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::KeyboardEventEx> ClassTraits::fl_gfx::KeyboardEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyboardEventEx> ctr(new (mh) KeyboardEventEx(vm, AS3_fl_gfx_KeyboardEventExCI));
    Pickable<InstanceTraits::fl_gfx::KeyboardEventEx> itr(new (mh) InstanceTraits::fl_gfx::KeyboardEventEx(vm, AS3_fl_gfx_KeyboardEventExCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142406a60

// @f4 0x142406b30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_142406b40 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142406b40
{
    virtual ~NativeBaseA_142406b40();
};

struct NativeBaseB_142406b40
{
    virtual ~NativeBaseB_142406b40();
};

struct NativeTarget_142406b40 : NativeBaseA_142406b40, NativeBaseB_142406b40
{
};

extern void (NativeTarget_142406b40::*AS3_ThunkFunc0_Method_4)(bool& result);

struct CallState_142406b40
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

struct CallArgs_142406b40
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142406b40* target;  // 0x10
};

struct ResultValue_142406b40
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142406b40(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142406b40
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142406b40 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142406b40* state;
    ResultSlot_142406b40* out;
    bool result;
};

void AS3_ThunkFunc0_Func_4(void* self, CallState_142406b40* state, CallArgs_142406b40* args, ResultSlot_142406b40* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_4)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142406b40* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142406b40(flag);
    }
}
}   // namespace f4m_142406b40

// @f4 0x142406ba0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,3,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_142406bb0 {
extern void (*AS3_ThunkFunc0_Method_5)(void* target, void* slot);
extern int32_t DAT_146593688;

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

void AS3_ThunkFunc0_Func_5(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_5(anchor + DAT_146593688, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142406bb0

// @f4 0x142406d10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_142406d20 {
struct StringManager;
struct MovieValue;
struct Movie;
struct CallbackContext;

struct StringNode
{
    char* text;
    StringManager* manager;
    StringNode* link;
    uint32_t references;
};

struct MovieString
{
    StringNode* node;
};

struct CallbackArguments
{
    void* callback;
    MovieValue* arguments;
    Movie* movie;

    bool HasException() const
    {
        const size_t exceptionOffset = 0xa8;
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + exceptionOffset);
    }
};

struct CallbackTarget
{
    void* vtable;
    void* binding;
    char* target;
};

void AS3_Value_AssignUnsafe(MovieValue* result, const MovieString* value);
void GFx_ASStringNode_ReleaseNode(StringNode* node);

extern int32_t DAT_146593698;
extern void (*AS3_ThunkFunc0_Method_6)(void* object, MovieString* result);

inline StringNode* EmptyString(Movie* movie)
{
    const size_t stringManagerOffset = 0x208;
    const size_t emptyStringOffset = 0x40;
    StringManager* manager = *reinterpret_cast<StringManager**>(
        reinterpret_cast<char*>(movie) + stringManagerOffset);
    return reinterpret_cast<StringNode*>(reinterpret_cast<char*>(manager) + emptyStringOffset);
}

void AS3_ThunkFunc0_Func_6(CallbackContext*, CallbackArguments* arguments, CallbackTarget* target, MovieValue* result)
{
    struct Invocation
    {
        CallbackArguments* arguments;
        MovieValue* result;
        MovieString value;
    };

    char* object = target->target;
    Invocation invocation;
    invocation.arguments = arguments;
    invocation.result = result;
    invocation.value.node = EmptyString(invocation.arguments->movie);
    ++invocation.value.node->references;
    AS3_ThunkFunc0_Method_6(object + DAT_146593698, &invocation.value);
    if (!invocation.arguments->HasException())
        AS3_Value_AssignUnsafe(invocation.result, &invocation.value);

    StringNode* node = invocation.value.node;
    if (--node->references == 0)
        GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace f4m_142406d20

// @f4 0x142406d80
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *,bool>::Fun   as3_marshalling.h:2653
namespace f4m_142406d90 {
extern "C" {
void AS3_Impl_CoerceInternal(void* object, void* key, void* result, void* context);
bool AS3_Value_Convert2Boolean(void* value);
void AS3_Value_ReleaseInternal(void* value);
void AS3_Value_ReleaseWeakRef(void* value);
extern void* AS3_fl_display_InteractiveObjectTI;
extern int DAT_146593908;
extern void (*AS3_ThunkFunc2_Method)(void* target, void* context, void* data, bool truthy);
}

// A temporary script value whose reference is released when the value goes out of scope.
struct ScriptValue {
    int32_t type;
    int32_t reserved;
    void* ref;
    void* data;
    uint64_t extra;

    ScriptValue() : type(0), ref(nullptr) {}

    ~ScriptValue()
    {
        if ((type & 0x1f) > 9) {
            uint8_t flags = (uint8_t)((uint32_t)type >> 9);
            if ((flags & 1) != 0)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Owner {
    char reserved[0xa8];
    bool skipDispatch;
};

struct Holder {
    char reserved[0x10];
    void* table;
};

struct Context {
    char reserved[0x20];
    uint32_t testValue;
};

// Looks up a script value for the given context, then dispatches it unless the owner suppresses dispatch.
extern "C" void AS3_ThunkFunc2_Func(void* arg1, Owner* owner, Holder* holder, void* context, uint32_t count, Context* extra)
{
    void* table = holder->table;
    Context* extraPtr = extra;
    void* data = nullptr;
    void* contextPtr = context;
    Owner* ownerPtr = owner;

    if (count > 0) {
        ScriptValue value;
        AS3_Impl_CoerceInternal(ownerPtr, &AS3_fl_display_InteractiveObjectTI, &value, extraPtr);
        data = value.data;
    }

    bool truthy = false;
    if (!ownerPtr->skipDispatch && count > 1)
        truthy = AS3_Value_Convert2Boolean(&extraPtr->testValue);

    if (!ownerPtr->skipDispatch)
        AS3_ThunkFunc2_Method((char*)table + DAT_146593908, contextPtr, data, truthy);
}
}   // namespace f4m_142406d90

// @f4 0x142406fa0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,10,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_142406fb0 {
extern int DAT_146593878;
extern void (*AS3_ThunkFunc0_Method_7)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_7(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_7(static_cast<long long>(DAT_146593878) + source->offset, &lookup.code);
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
}   // namespace f4m_142406fb0

// @f4 0x142407010
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_142407020 {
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

extern LookupFn AS3_ThunkFunc0_Method_8;
extern int32_t DAT_1465936a8;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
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
    AS3_ThunkFunc0_Method_8(holder->unk10 + DAT_1465936a8, &l.obj);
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
}   // namespace f4m_142407020

// @f4 0x1424071b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_1424071c0 {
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
extern int32_t DAT_146593888;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_9(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_9(holder->unk10 + DAT_146593888, &l.obj);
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
}   // namespace f4m_1424071c0

// @f4 0x142407260
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::MakeClassTraits   as3_obj_gfx_texteventex.cpp:124
namespace f4m_142407270 {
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

extern "C" void fl_events_TextEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_TextEvent_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_gfx_TextEventExCI;
extern const void* const DAT_142f18370[];
extern const void* const DAT_142f182f0[];
extern const void* const DAT_142f183d0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_TextEvent_ctor(this, vm, ci);
        vtable = DAT_142f18370;
    }
    static Pickable<TextEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_TextEvent_ctor_2(this, vm, ci);
        vtable = DAT_142f182f0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINK_MOUSE_OVER;
    const char* LINK_MOUSE_OUT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(ClassTraits::fl_gfx::TextEventEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f183d0;
        LINK_MOUSE_OVER = "linkMouseOver";
        LINK_MOUSE_OUT = "linkMouseOut";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16328 (TypeInfo "TextEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextEventEx> ClassTraits::fl_gfx::TextEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextEventEx> ctr(new (mh) TextEventEx(vm, AS3_fl_gfx_TextEventExCI));
    Pickable<InstanceTraits::fl_gfx::TextEventEx> itr(new (mh) InstanceTraits::fl_gfx::TextEventEx(vm, AS3_fl_gfx_TextEventExCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::TextEventEx> cl(new (mh) Classes::fl_gfx::TextEventEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142407270

// @f4 0x142407790
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,12,bool>::Func   as3_marshalling.h:2626
namespace f4m_1424077a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424077a0
{
    virtual ~NativeBaseA_1424077a0();
};

struct NativeBaseB_1424077a0
{
    virtual ~NativeBaseB_1424077a0();
};

struct NativeTarget_1424077a0 : NativeBaseA_1424077a0, NativeBaseB_1424077a0
{
};

extern void (NativeTarget_1424077a0::*AS3_ThunkFunc0_Method_10)(bool& result);

struct CallState_1424077a0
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

struct CallArgs_1424077a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424077a0* target;  // 0x10
};

struct ResultValue_1424077a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424077a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424077a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424077a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424077a0* state;
    ResultSlot_1424077a0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_10(void* self, CallState_1424077a0* state, CallArgs_1424077a0* args, ResultSlot_1424077a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_10)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424077a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424077a0(flag);
    }
}
}   // namespace f4m_1424077a0

// @f4 0x142407900
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString cons   as3_marshalling.h:2653
namespace f4m_142407910 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_146593948;
extern "C" DispatchFn AS3_ThunkFunc2_Method_2;

extern "C" __declspec(noalias) void AS3_UnboxArgV2_ctor(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(resultNode);
}

void AS3_ThunkFunc2_Func_2(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      AS3_UnboxArgV2_ctor(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593948;
          auto t1 = args.arg1;
          AS3_ThunkFunc2_Method_2(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace f4m_142407910

// @f4 0x142407c50
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::MakeClassTraits   as3_obj_gfx_gamepad.cpp:141
namespace f4m_142407c60 {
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
extern "C" void fl_gfx_GamePad_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_gfx_GamePadCI;
extern const void* const DAT_142f17cf0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePad
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePad(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f17cf0;
    }
    static Pickable<GamePad> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePad;
}}

namespace Classes { namespace fl_gfx {
class GamePad;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14920 (TypeInfo "GamePad", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePad> ClassTraits::fl_gfx::GamePad::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePad> ctr(new (mh) GamePad(vm, AS3_fl_gfx_GamePadCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::GamePad> itr(static_cast<InstanceTraits::fl_gfx::GamePad*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_GamePadCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x3f0, 0);
    if (cl)
        fl_gfx_GamePad_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142407c60

// @f4 0x142407d30
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,7,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_142407d40 {
// Garbage-collected script object; its reference count and flag bits share the dword at +0x20.
class GCObject
{
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;

    void AS3_RefCountBaseGC_ReleaseInternal();

    void AddRef()
    {
        ++refCount;
        refCount &= 0x8fbfffff;
    }

    void Release()
    {
        uint32_t count = refCount;
        if ((count & 0x3fffff) == 0)
            return;
        refCount = count - 1;
        AS3_RefCountBaseGC_ReleaseInternal();
    }
};

// Counted pointer whose low bit marks a weak reference.
struct ObjectPtr
{
    GCObject* object;

    void Release()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }
};

struct CheckResult
{
    bool result;

    CheckResult(bool value) : result(value) {}
};

class InstanceBase
{
public:
    virtual ~InstanceBase();
};

class InstanceTraits
{
public:
    virtual ~InstanceTraits();
};

class Instance : public InstanceBase, public InstanceTraits
{
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    Instance* object;
    void* unk18;

    CheckResult AS3_Value_Convert2UInt32(uint32_t& out) const;
    void AS3_Value_AssignUnsafe_2(GCObject* value);
};

class VM
{
public:
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct ThunkInfo;

extern void (Instance::*AS3_ThunkFunc1_Method_5)(ObjectPtr& result, uint32_t argument);

struct UnboxArgs
{
    VM& vm;
    Value& result;
    ObjectPtr r;
    uint32_t a0;

    UnboxArgs(VM& v, Value& res, unsigned argc, const Value* argv) : vm(v), result(res)
    {
        r.object = 0;
        a0 = 0;
        if (argc > 0)
            argv[0].AS3_Value_Convert2UInt32(a0);
    }

    void Finish()
    {
        if (!vm.IsException())
        {
            Value& target = result;
            ObjectPtr value = r;
            if (value.object)
                value.object->AddRef();
            target.AS3_Value_AssignUnsafe_2(value.object);
            value.Release();
        }
        r.Release();
    }
};

// Script method thunk: unboxes one unsigned argument, calls the bound method and boxes the object it returns.
void AS3_ThunkFunc1_Func_5(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs args(vm, result, argc, argv);
    if (!vm.IsException())
        (object->*AS3_ThunkFunc1_Method_5)(args.r, args.a0);
    args.Finish();
}
}   // namespace f4m_142407d40

// @f4 0x142407e30
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString cons   as3_marshalling.h:2653
namespace f4m_142407e40 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_146593958;
extern "C" DispatchFn AS3_ThunkFunc2_Method_3;

extern "C" __declspec(noalias) void AS3_UnboxArgV2_ctor(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(resultNode);
}

void AS3_ThunkFunc2_Func_3(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      AS3_UnboxArgV2_ctor(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593958;
          auto t1 = args.arg1;
          AS3_ThunkFunc2_Method_3(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace f4m_142407e40

// @f4 0x142407f10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,8,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_142407f20 {
extern int DAT_146593758;
extern void (*AS3_ThunkFunc0_Method_11)(long long, unsigned int*);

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
    AS3_ThunkFunc0_Method_11(static_cast<long long>(DAT_146593758) + source->offset, &lookup.code);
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
}   // namespace f4m_142407f20

// @f4 0x142408170
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::MakeClassTraits   as3_obj_gfx_textfieldex.cpp:704
namespace f4m_142408180 {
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
extern "C" void fl_gfx_TextFieldEx_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_gfx_TextFieldExCI;
extern const void* const DAT_142f17710[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextFieldEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldEx(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f17710;
    }
    static Pickable<TextFieldEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextFieldEx;
}}

namespace Classes { namespace fl_gfx {
class TextFieldEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14cc8 (TypeInfo "TextFieldEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextFieldEx> ClassTraits::fl_gfx::TextFieldEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldEx> ctr(new (mh) TextFieldEx(vm, AS3_fl_gfx_TextFieldExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::TextFieldEx> itr(static_cast<InstanceTraits::fl_gfx::TextFieldEx*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_TextFieldExCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0xa8, 0);
    if (cl)
        fl_gfx_TextFieldEx_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142408180

// @f4 0x142408250
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString cons   as3_marshalling.h:2653
namespace f4m_142408260 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_146593978;
extern "C" DispatchFn AS3_ThunkFunc2_Method_4;

extern "C" __declspec(noalias) void AS3_UnboxArgV2_ctor(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(resultNode);
}

void AS3_ThunkFunc2_Func_4(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      AS3_UnboxArgV2_ctor(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593978;
          auto t1 = args.arg1;
          AS3_ThunkFunc2_Method_4(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace f4m_142408260

// @f4 0x142408610
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::GamePad,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_142408620 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142408620
{
    virtual ~NativeBaseA_142408620();
};

struct NativeBaseB_142408620
{
    virtual ~NativeBaseB_142408620();
};

struct NativeTarget_142408620 : NativeBaseA_142408620, NativeBaseB_142408620
{
};

extern void (NativeTarget_142408620::*AS3_ThunkFunc0_Method_12)(bool& result);

struct CallState_142408620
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

struct CallArgs_142408620
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142408620* target;  // 0x10
};

struct ResultValue_142408620
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142408620(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142408620
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142408620 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142408620* state;
    ResultSlot_142408620* out;
    bool result;
};

void AS3_ThunkFunc0_Func_12(void* self, CallState_142408620* state, CallArgs_142408620* args, ResultSlot_142408620* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_12)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142408620* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142408620(flag);
    }
}
}   // namespace f4m_142408620

// @f4 0x142408680
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString cons   as3_marshalling.h:2653
namespace f4m_142408690 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_146593998;
extern "C" DispatchFn AS3_ThunkFunc2_Method_5;

extern "C" __declspec(noalias) void AS3_UnboxArgV2_ctor(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(resultNode);
}

void AS3_ThunkFunc2_Func_5(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      AS3_UnboxArgV2_ctor(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593998;
          auto t1 = args.arg1;
          AS3_ThunkFunc2_Method_5(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace f4m_142408690

// @f4 0x142408aa0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_142408ab0 {
struct CheckResult_142408ab0 { bool ok; };
struct RefCount_142408ab0 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_142408ab0 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_142408ab0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_142408ab0 { void* a; };
struct BaseB_142408ab0 { void* b; };
struct Obj_142408ab0 : BaseA_142408ab0, BaseB_142408ab0 {};

extern "C" CheckResult_142408ab0* AS3_Value_Convert2UInt32(const Value_142408ab0* self, CheckResult_142408ab0* outRet, uint32_t* outVal);
extern "C" void AS3_Value_AssignUnsafe_2(Value_142408ab0* dst, RefCount_142408ab0* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCount_142408ab0* obj);

struct SPtr_142408ab0 {
    RefCount_142408ab0* pObject;
    SPtr_142408ab0() : pObject(nullptr) {}
    void Release() {
        RefCount_142408ab0* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj_142408ab0::*Method_142408ab0)(SPtr_142408ab0&, uint32_t);
extern "C" Method_142408ab0 AS3_ThunkFunc1_Method_6;

struct CallState_142408ab0 {
    VM_142408ab0& vm;
    Value_142408ab0& result;
    SPtr_142408ab0 resVal;
    uint32_t a1;
    CallState_142408ab0(VM_142408ab0& v, Value_142408ab0& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x142408ab0
void Func_142408ab0(
    const void* ti,
    VM_142408ab0& vm,
    const Value_142408ab0& selfVal,
    Value_142408ab0& result,
    uint32_t argc,
    const Value_142408ab0* argv)
{
    (void)ti;
    Obj_142408ab0* obj = reinterpret_cast<Obj_142408ab0*>(selfVal.val0);
    CallState_142408ab0 st(vm, result);
    if (argc > 0) {
        CheckResult_142408ab0 cr; AS3_Value_Convert2UInt32(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc1_Method_6)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_142408ab0* r = &st.result;
        RefCount_142408ab0* p = st.resVal.pObject;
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
}   // namespace f4m_142408ab0

// @f4 0x142408ba0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::MakeClassTraits   as3_obj_gfx_mousecursorevent.cpp:109
namespace f4m_142408bb0 {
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

extern "C" void fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_Event_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_gfx_MouseCursorEventCI;
extern const void* const DAT_142f17380[];
extern const void* const DAT_142f17300[];
extern const void* const DAT_142f173e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor(this, vm, ci);
        vtable = DAT_142f17380;
    }
    static Pickable<MouseCursorEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor_2(this, vm, ci);
        vtable = DAT_142f17300;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* MOUSE_CURSOR_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(ClassTraits::fl_gfx::MouseCursorEvent& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f173e0;
        MOUSE_CURSOR_CHANGE = "mouseCursorChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14c68 (TypeInfo "MouseCursorEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseCursorEvent> ClassTraits::fl_gfx::MouseCursorEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursorEvent> ctr(new (mh) MouseCursorEvent(vm, AS3_fl_gfx_MouseCursorEventCI));
    Pickable<InstanceTraits::fl_gfx::MouseCursorEvent> itr(new (mh) InstanceTraits::fl_gfx::MouseCursorEvent(vm, AS3_fl_gfx_MouseCursorEventCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseCursorEvent> cl(new (mh) Classes::fl_gfx::MouseCursorEvent(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142408bb0

// @f4 0x142408e40
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::MakeClassTraits   as3_obj_gfx_focusmanager.cpp:547
namespace f4m_142408e50 {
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
extern const ClassInfo AS3_fl_gfx_FocusManagerCI;
extern const void* const DAT_142f16f90[];
extern const void* const DAT_142f16ff0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f16f90;
    }
    static Pickable<FocusManager> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusManager;
}}

namespace Classes { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(ClassTraits::fl_gfx::FocusManager& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f16ff0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f153b0 (TypeInfo "FocusManager", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusManager> ClassTraits::fl_gfx::FocusManager::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusManager> ctr(new (mh) FocusManager(vm, AS3_fl_gfx_FocusManagerCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::FocusManager> itr(static_cast<InstanceTraits::fl_gfx::FocusManager*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_FocusManagerCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::FocusManager> cl(new (mh) Classes::fl_gfx::FocusManager(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142408e50

// @f4 0x142409190
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::MakeClassTraits   as3_obj_gfx_mouseeventex.cpp:134
namespace f4m_1424091a0 {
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

extern "C" void fl_events_MouseEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_MouseEvent_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_gfx_MouseEventExCI;
extern const void* const DAT_142f17a20[];
extern const void* const DAT_142f179a0[];
extern const void* const DAT_142f17a80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_MouseEvent_ctor(this, vm, ci);
        vtable = DAT_142f17a20;
    }
    static Pickable<MouseEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_MouseEvent_ctor_2(this, vm, ci);
        vtable = DAT_142f179a0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT_BUTTON;
    uint32_t RIGHT_BUTTON;
    uint32_t MIDDLE_BUTTON;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(ClassTraits::fl_gfx::MouseEventEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f17a80;
        LEFT_BUTTON = 0;
        RIGHT_BUTTON = 1;
        MIDDLE_BUTTON = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14d28 (TypeInfo "MouseEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseEventEx> ClassTraits::fl_gfx::MouseEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseEventEx> ctr(new (mh) MouseEventEx(vm, AS3_fl_gfx_MouseEventExCI));
    Pickable<InstanceTraits::fl_gfx::MouseEventEx> itr(new (mh) InstanceTraits::fl_gfx::MouseEventEx(vm, AS3_fl_gfx_MouseEventExCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseEventEx> cl(new (mh) Classes::fl_gfx::MouseEventEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1424091a0

// @f4 0x142409290
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::MakeClassTraits   as3_obj_gfx_imeeventex.cpp:119
namespace f4m_1424092a0 {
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

extern "C" void fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_Event_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void fl_gfx_IMEEventEx_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_gfx_IMEEventExCI;
extern const void* const DAT_142f185e0[];
extern const void* const DAT_142f18560[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor(this, vm, ci);
        vtable = DAT_142f185e0;
    }
    static Pickable<IMEEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor_2(this, vm, ci);
        vtable = DAT_142f18560;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMEEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f152f0 (TypeInfo "IMEEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEventEx> ClassTraits::fl_gfx::IMEEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEventEx> ctr(new (mh) IMEEventEx(vm, AS3_fl_gfx_IMEEventExCI));
    Pickable<InstanceTraits::fl_gfx::IMEEventEx> itr(new (mh) InstanceTraits::fl_gfx::IMEEventEx(vm, AS3_fl_gfx_IMEEventExCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x90, 0);
    if (cl)
        fl_gfx_IMEEventEx_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1424092a0

// @f4 0x1424096f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::MakeClassTraits   as3_obj_gfx_displayobjectex.cpp:159
namespace f4m_142409700 {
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
extern const ClassInfo AS3_fl_gfx_DisplayObjectExCI;
extern const void* const DAT_142f174b0[];
extern const void* const DAT_142f17510[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f174b0;
    }
    static Pickable<DisplayObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class DisplayObjectEx;
}}

namespace Classes { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(ClassTraits::fl_gfx::DisplayObjectEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f17510;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15918 (TypeInfo "DisplayObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::DisplayObjectEx> ClassTraits::fl_gfx::DisplayObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplayObjectEx> ctr(new (mh) DisplayObjectEx(vm, AS3_fl_gfx_DisplayObjectExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::DisplayObjectEx> itr(static_cast<InstanceTraits::fl_gfx::DisplayObjectEx*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_DisplayObjectExCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::DisplayObjectEx> cl(new (mh) Classes::fl_gfx::DisplayObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142409700

// @f4 0x142409bc0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::MakeClassTraits   as3_obj_gfx_focuseventex.cpp:103
namespace f4m_142409bd0 {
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

extern "C" void fl_events_FocusEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_FocusEvent_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_gfx_FocusEventExCI;
extern const void* const DAT_142f181d0[];
extern const void* const DAT_142f18150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_FocusEvent_ctor(this, vm, ci);
        vtable = DAT_142f181d0;
    }
    static Pickable<FocusEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_FocusEvent_ctor_2(this, vm, ci);
        vtable = DAT_142f18150;
    }
};
}}

namespace Classes { namespace fl_gfx {
class FocusEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f158a0 (TypeInfo "FocusEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusEventEx> ClassTraits::fl_gfx::FocusEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusEventEx> ctr(new (mh) FocusEventEx(vm, AS3_fl_gfx_FocusEventExCI));
    Pickable<InstanceTraits::fl_gfx::FocusEventEx> itr(new (mh) InstanceTraits::fl_gfx::FocusEventEx(vm, AS3_fl_gfx_FocusEventExCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142409bd0

// @f4 0x142409da0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::MakeClassTraits   as3_obj_gfx_gamepadanalogevent.cpp:303
namespace f4m_142409db0 {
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

extern "C" void fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_Event_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_gfx_GamePadAnalogEventCI;
extern const void* const DAT_142f17f60[];
extern const void* const DAT_142f17ee0[];
extern const void* const DAT_142f17fc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor(this, vm, ci);
        vtable = DAT_142f17f60;
    }
    static Pickable<GamePadAnalogEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        fl_events_Event_ctor_2(this, vm, ci);
        vtable = DAT_142f17ee0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GAME_PAD_ANALOG_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(ClassTraits::fl_gfx::GamePadAnalogEvent& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f17fc0;
        GAME_PAD_ANALOG_CHANGE = "gamePadAnalogChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15778 (TypeInfo "GamePadAnalogEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePadAnalogEvent> ClassTraits::fl_gfx::GamePadAnalogEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePadAnalogEvent> ctr(new (mh) GamePadAnalogEvent(vm, AS3_fl_gfx_GamePadAnalogEventCI));
    Pickable<InstanceTraits::fl_gfx::GamePadAnalogEvent> itr(new (mh) InstanceTraits::fl_gfx::GamePadAnalogEvent(vm, AS3_fl_gfx_GamePadAnalogEventCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::GamePadAnalogEvent> cl(new (mh) Classes::fl_gfx::GamePadAnalogEvent(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142409db0

// @f4 0x14240a240
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_14240a250 {
extern int DAT_146593ab8;
extern void (*AS3_ThunkFunc0_Method_13)(long long, unsigned int*);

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
    AS3_ThunkFunc0_Method_13(static_cast<long long>(DAT_146593ab8) + source->offset, &lookup.code);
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
}   // namespace f4m_14240a250

// @f4 0x14240a2b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,1,bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_14240a2c0 {
struct Payload_14240a2c0
{
    union {
        uint64_t result;    // 0x00
        bool b;
    };
    uint64_t extra;         // 0x08
};

struct Var_14240a2c0
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    Payload_14240a2c0 payload;     // 0x10

    bool IsHeap() const { return (type >> 9) & 1; }
    void SetBool(bool b)
    {
        type = (type & ~0x1eu) | 1;
        Payload_14240a2c0 p;
        p.b = b;
        payload = p;
    }
};

struct VM_14240a2c0
{
    char pad00[0xa8];
    bool failed;        // 0xa8
};

struct Context_14240a2c0
{
    VM_14240a2c0* vm;               // 0x00
    Var_14240a2c0* result;          // 0x08
    bool flag;                      // 0x10
    uint64_t value;                 // 0x18
};

struct Target_14240a2c0
{
    char pad00[0x10];
    char* object;                   // 0x10
};

extern char AS3_fl_display_DisplayObjectTI;
extern int DAT_1465938b8;
extern void (*AS3_ThunkFunc1_Method_7)(void* self, bool* flag, uint64_t value);

void AS3_Impl_CoerceInternal(void* vm, void* type, Var_14240a2c0* out, const Var_14240a2c0* source);
void AS3_Value_ReleaseWeakRef(Var_14240a2c0* v);
void AS3_Value_ReleaseInternal(Var_14240a2c0* v);

void AS3_ThunkFunc1_Func_6(void* unused, VM_14240a2c0* vm, Target_14240a2c0* target, Var_14240a2c0* result, uint32_t argc, const Var_14240a2c0* argv)
{
    char* object = target->object;
    Context_14240a2c0 ctx;
    ctx.vm = vm;
    ctx.result = result;
    ctx.flag = false;
    ctx.value = 0;
    if (argc > 0)
    {
        Var_14240a2c0 v;
        v.type = 0;
        v.value = 0;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_display_DisplayObjectTI, &v, argv);
        ctx.value = v.payload.result;
        if ((int)(v.type & 0x1f) > 9)
        {
            if (v.IsHeap()) AS3_Value_ReleaseWeakRef(&v); else AS3_Value_ReleaseInternal(&v);
        }
    }
    if (!vm->failed)
        AS3_ThunkFunc1_Method_7(object + DAT_1465938b8, &ctx.flag, ctx.value);
    if (!ctx.vm->failed)
        ctx.result->SetBool(ctx.flag);
}
}   // namespace f4m_14240a2c0

// @f4 0x14240a3a0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::MakeClassTraits   as3_obj_gfx_systemex.cpp:195
namespace f4m_14240a3b0 {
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
extern const ClassInfo AS3_fl_gfx_SystemExCI;
extern const void* const DAT_142f16e60[];
extern const void* const DAT_142f16ec0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f16e60;
    }
    static Pickable<SystemEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class SystemEx;
}}

namespace Classes { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t constant_50;
    uint32_t constant_54;
    uint32_t constant_58;
    uint32_t constant_5c;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(ClassTraits::fl_gfx::SystemEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f16ec0;
        constant_50 = 1;
        constant_54 = 2;
        constant_58 = 4;
        constant_5c = 8;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15df0 (TypeInfo "SystemEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::SystemEx> ClassTraits::fl_gfx::SystemEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SystemEx> ctr(new (mh) SystemEx(vm, AS3_fl_gfx_SystemExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::SystemEx> itr(static_cast<InstanceTraits::fl_gfx::SystemEx*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_SystemExCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::SystemEx> cl(new (mh) Classes::fl_gfx::SystemEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240a3b0

// @f4 0x14240a4a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14240a4b0 {
struct ConvertResult_14240a4b0
{
    bool ok;
    ConvertResult_14240a4b0() {}
};

struct GFxValue
{
    ConvertResult_14240a4b0 AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA_14240a4b0
{
    virtual ~HandlerBaseA_14240a4b0();
};

struct HandlerBaseB_14240a4b0
{
    virtual ~HandlerBaseB_14240a4b0();
};

struct Handler : public HandlerBaseA_14240a4b0, public HandlerBaseB_14240a4b0
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_8;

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

struct CallArgs_14240a4b0
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_7(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_14240a4b0 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_8)(call.data, call.value);
    }
}
}   // namespace f4m_14240a4b0

// @f4 0x14240a510
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scaleform::GFx::AS   as3_marshalling.h:2653
namespace f4m_14240a520 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_1465938c8;
extern "C" DispatchFn AS3_ThunkFunc2_Method_6;

extern "C" __declspec(noalias) void AS3_UnboxArgV2_ctor_2(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(resultNode);
}

void AS3_ThunkFunc2_Func_6(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      AS3_UnboxArgV2_ctor_2(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_1465938c8;
          auto t1 = args.arg1;
          AS3_ThunkFunc2_Method_6(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace f4m_14240a520

// @f4 0x14240a5f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::MakeClassTraits   as3_obj_gfx_imecandidateliststyle.cpp:105
namespace f4m_14240a600 {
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
extern const ClassInfo AS3_fl_gfx_IMECandidateListStyleCI;
extern const void* const DAT_142f188e0[];
extern const void* const DAT_142f18860[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f188e0;
    }
    static Pickable<IMECandidateListStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f18860;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMECandidateListStyle;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15c80 (TypeInfo "IMECandidateListStyle", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMECandidateListStyle> ClassTraits::fl_gfx::IMECandidateListStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMECandidateListStyle> ctr(new (mh) IMECandidateListStyle(vm, AS3_fl_gfx_IMECandidateListStyleCI));
    Pickable<InstanceTraits::fl_gfx::IMECandidateListStyle> itr(new (mh) InstanceTraits::fl_gfx::IMECandidateListStyle(vm, AS3_fl_gfx_IMECandidateListStyleCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_14240a600

// @f4 0x14240a6d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,2,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_14240a6e0 {
extern int DAT_146593ad8;
extern void (*AS3_ThunkFunc0_Method_14)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_14(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_14(static_cast<long long>(DAT_146593ad8) + source->offset, &lookup.code);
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
}   // namespace f4m_14240a6e0

// @f4 0x14240a740
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> >::Func   as3_marshalling.h:2626
namespace f4m_14240a750 {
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

extern LookupFn AS3_ThunkFunc0_Method_15;
extern int32_t DAT_146593b58;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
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
    AS3_ThunkFunc0_Method_15(holder->unk10 + DAT_146593b58, &l.obj);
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
}   // namespace f4m_14240a750

// @f4 0x14240a8e0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::MakeClassTraits   as3_obj_gfx_imeex.cpp:294
namespace f4m_14240a8f0 {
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
extern "C" void* fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_gfx_IMEExCI;
extern const void* const DAT_142f18940[];
extern const void* const DAT_142f189a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f18940;
    }
    static Pickable<IMEEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEx;
}}

namespace Classes { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(ClassTraits::fl_gfx::IMEEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f189a0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16040 (TypeInfo "IMEEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEx> ClassTraits::fl_gfx::IMEEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEx> ctr(new (mh) IMEEx(vm, AS3_fl_gfx_IMEExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::IMEEx> itr(static_cast<InstanceTraits::fl_gfx::IMEEx*>(itrMemory ? fl_events_EventDispatcher_ctor_2(itrMemory, vm, AS3_fl_gfx_IMEExCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::IMEEx> cl(new (mh) Classes::fl_gfx::IMEEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240a8f0

// @f4 0x14240a9d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14240a9e0 {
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
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance GamePadAnalogEvent;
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
extern void (Instances::fl_gfx::GamePadAnalogEvent::*AS3_ThunkFunc1_Method_9)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_gfx::GamePadAnalogEvent* object = static_cast<Instances::fl_gfx::GamePadAnalogEvent*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_9)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_14240a9e0

// @f4 0x14240ac00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,0,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14240ac10 {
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
extern int DAT_1465937d8;
extern void (*AS3_ThunkFunc1_Method_10)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_8(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_10(data + DAT_1465937d8, text, flag);
}
}   // namespace f4m_14240ac10

// @f4 0x14240ac60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,4,double>::Func   as3_marshalling.h:2626
namespace f4m_14240ac70 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_16;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_14240ac70(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_16)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_14240ac70

// @f4 0x14240acd0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,1,bool>::Func   as3_marshalling.h:2626
namespace f4m_14240ace0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_14240ace0
{
    virtual ~NativeBaseA_14240ace0();
};

struct NativeBaseB_14240ace0
{
    virtual ~NativeBaseB_14240ace0();
};

struct NativeTarget_14240ace0 : NativeBaseA_14240ace0, NativeBaseB_14240ace0
{
};

extern void (NativeTarget_14240ace0::*AS3_ThunkFunc0_Method_17)(bool& result);

struct CallState_14240ace0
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

struct CallArgs_14240ace0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_14240ace0* target;  // 0x10
};

struct ResultValue_14240ace0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_14240ace0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_14240ace0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_14240ace0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_14240ace0* state;
    ResultSlot_14240ace0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_16(void* self, CallState_14240ace0* state, CallArgs_14240ace0* args, ResultSlot_14240ace0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_17)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_14240ace0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_14240ace0(flag);
    }
}
}   // namespace f4m_14240ace0

// @f4 0x14240afd0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14240afe0 {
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
extern int DAT_146593b08;
extern void (*AS3_ThunkFunc1_Method_11)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_11(DAT_146593b08 + base, request.target, request.amount);
    }
}
}   // namespace f4m_14240afe0

// @f4 0x14240b060
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,3,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_14240b070 {
extern void (*AS3_ThunkFunc0_Method_18)(void* target, void* slot);
extern int32_t DAT_146593b88;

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

void AS3_ThunkFunc0_Func_17(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_18(anchor + DAT_146593b88, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_14240b070

// @f4 0x14240b0d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14240b0e0 {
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
extern int DAT_1465937f8;
extern void (*AS3_ThunkFunc1_Method_12)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_12(data + DAT_1465937f8, text, flag);
}
}   // namespace f4m_14240b0e0

// @f4 0x14240b130
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,6,double>::Func   as3_marshalling.h:2626
namespace f4m_14240b140 {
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
void CallNumberMethodThunk_14240b140(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_14240b140

// @f4 0x14240b1a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_14240b1b0 {
extern void (*AS3_ThunkFunc0_Method_20)(void* target, void* slot);
extern int32_t DAT_146593b98;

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

void AS3_ThunkFunc0_Func_18(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_20(anchor + DAT_146593b98, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_14240b1b0

// @f4 0x14240b210
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_14240b220 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_14240b220
{
    virtual ~NativeBaseA_14240b220();
};

struct NativeBaseB_14240b220
{
    virtual ~NativeBaseB_14240b220();
};

struct NativeTarget_14240b220 : NativeBaseA_14240b220, NativeBaseB_14240b220
{
};

extern void (NativeTarget_14240b220::*AS3_ThunkFunc0_Method_21)(bool& result);

struct CallState_14240b220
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

struct CallArgs_14240b220
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_14240b220* target;  // 0x10
};

struct ResultValue_14240b220
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_14240b220(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_14240b220
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_14240b220 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_14240b220* state;
    ResultSlot_14240b220* out;
    bool result;
};

void AS3_ThunkFunc0_Func_19(void* self, CallState_14240b220* state, CallArgs_14240b220* args, ResultSlot_14240b220* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_21)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_14240b220* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_14240b220(flag);
    }
}
}   // namespace f4m_14240b220

// @f4 0x14240b280
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14240b290 {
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
extern int DAT_146593b28;
extern void (*AS3_ThunkFunc1_Method_13)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_13(DAT_146593b28 + base, request.target, request.amount);
    }
}
}   // namespace f4m_14240b290

// @f4 0x14240b310
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::MakeClassTraits   as3_obj_gfx_interactiveobjectex.cpp:131
namespace f4m_14240b320 {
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
extern const ClassInfo AS3_fl_gfx_InteractiveObjectExCI;
extern const void* const DAT_142f175e0[];
extern const void* const DAT_142f17640[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f175e0;
    }
    static Pickable<InteractiveObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class InteractiveObjectEx;
}}

namespace Classes { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(ClassTraits::fl_gfx::InteractiveObjectEx& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f17640;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f161f0 (TypeInfo "InteractiveObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::InteractiveObjectEx> ClassTraits::fl_gfx::InteractiveObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InteractiveObjectEx> ctr(new (mh) InteractiveObjectEx(vm, AS3_fl_gfx_InteractiveObjectExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::InteractiveObjectEx> itr(static_cast<InstanceTraits::fl_gfx::InteractiveObjectEx*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_gfx_InteractiveObjectExCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::InteractiveObjectEx> cl(new (mh) Classes::fl_gfx::InteractiveObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240b320

// @f4 0x14240b5a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Func   as3_marshalling.h:2626
namespace f4m_14240b5b0 {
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
extern int32_t DAT_146593b38;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_20(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_22(holder->unk10 + DAT_146593b38, &l.obj);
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
}   // namespace f4m_14240b5b0

// @f4 0x14240b650
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx>   as3_value.h:712
namespace f4m_14240b660 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b660

// @f4 0x14240b670
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>   as3_value.h:712
namespace f4m_14240b680 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b680

// @f4 0x14240b690
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>   as3_value.h:712
namespace f4m_14240b6a0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6a0

// @f4 0x14240b6b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>   as3_value.h:712
namespace f4m_14240b6c0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6c0

// @f4 0x14240b6d0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx>   as3_value.h:712
namespace f4m_14240b6e0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_5(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6e0

// @f4 0x14240b6f0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent>   as3_value.h:712
namespace f4m_14240b700 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_6(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b700

// @f4 0x14240b710
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>   as3_value.h:712
namespace f4m_14240b720 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_7(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b720

// @f4 0x14240b730
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx>   as3_value.h:712
namespace f4m_14240b740 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_8(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b740

// @f4 0x14240b770
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14240b780 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char AS3_fl_display_DisplayObjectContainerTI[];

void AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void AS3_Value_ReleaseWeakRef(void* a_value);
void AS3_Value_ReleaseInternal(void* a_value);

void GFx_AS3_Convert(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b780
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b780 value;
    value.type = 0;
    value.objectInterface = 0;
    AS3_Impl_CoerceInternal(a_owner, AS3_fl_display_DisplayObjectContainerTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace f4m_14240b780

// @f4 0x14240b7d0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14240b7e0 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char AS3_fl_gfx_IMECandidateListStyleTI[];

void AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void AS3_Value_ReleaseWeakRef(void* a_value);
void AS3_Value_ReleaseInternal(void* a_value);

void GFx_AS3_Convert_2(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b7e0
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b7e0 value;
    value.type = 0;
    value.objectInterface = 0;
    AS3_Impl_CoerceInternal(a_owner, AS3_fl_gfx_IMECandidateListStyleTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace f4m_14240b7e0

// @f4 0x14240b830
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14240b840 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char AS3_fl_text_TextFieldTI[];

void AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void AS3_Value_ReleaseWeakRef(void* a_value);
void AS3_Value_ReleaseInternal(void* a_value);

void GFx_AS3_Convert_3(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_14240b840
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_14240b840 value;
    value.type = 0;
    value.objectInterface = 0;
    AS3_Impl_CoerceInternal(a_owner, AS3_fl_text_TextFieldTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace f4m_14240b840

// @f4 0x14240b890
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> >   as3_marshalling.h:1201
namespace f4m_14240b8a0 {
extern "C" void AS3_Value_AssignUnsafe_2(void* self, void* obj);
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
    AS3_Value_AssignUnsafe_2(self, obj);
    if (obj != nullptr && (reinterpret_cast<uintptr_t>(obj) & 1) == 0) {
        uint32_t flags = obj->flags;
        if ((flags & 0x3fffff) != 0) {
            obj->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(obj);
        }
    }
}
}   // namespace f4m_14240b8a0

// @f4 0x14240b980
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:383
namespace f4m_14240b990 {
// src: PDB 1.10.155 0x14240b990

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;

class String
{
public:
    const char* ToCStr() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return reinterpret_cast<const char*>(base + 12);
    }

    UPInt GetSize() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return *reinterpret_cast<const UPInt*>(base) & 0x7FFFFFFFFFFFFFFFui64;
    }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseHashFunctor
    {
        static UPInt GetHash(const String& str)
        {
            return String::BernsteinHashFunctionCIS(str.ToCStr(), str.GetSize(), 5381);
        }
    };

private:
    const char* pData;
};

namespace Render
{
namespace Text
{
struct ImageDesc;
}
}

template<class T>
class Ptr
{
public:
    T* pObject;
};

template<class Value, class HashF>
struct StringLH_HashNode
{
    typedef String KeyType;
    typedef Value ValueType;

    struct NodeHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    struct NodeAltHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    String Key;
};

template<class T, int Alignment>
struct AllocatorLH
{
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashNode Node;
    UPInt Hash;
    UPInt Reserved0;
    UPInt Reserved1;
};

template<class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    Entry* Entries;

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

public:
    template<class K>
    SInt64 FindIndexCore(const K& key, UPInt hash) const
    {
        return findIndexCore(key, hash);
    }
};

typedef Render::Text::ImageDesc ImageDescType;
typedef Ptr<ImageDescType> ImageDescPtr;
typedef StringLH_HashNode<ImageDescPtr, String::NoCaseHashFunctor> AltNode;
typedef AllocatorLH<ImageDescPtr, 2> AltAllocator;
typedef HashsetCachedNodeEntry<AltNode, AltNode::NodeHashF> AltEntry;
typedef HashSetBase<AltNode, AltNode::NodeHashF, AltNode::NodeAltHashF, AltAllocator, AltEntry> AltHashSet;

}

void* Scaleform_HashSetBase_GetAlt(Scaleform::AltHashSet* self, const Scaleform::String& key)
{
    if (self->Entries)
    {
        Scaleform::UPInt hash = Scaleform::AltNode::NodeHashF::GetHash(key);
        Scaleform::AltEntry* entries = self->Entries;
        Scaleform::SInt64 index = self->FindIndexCore(key, hash & entries->Hash);

        if (index >= 0)
            return &entries[index + 1];
    }
    return 0;
}
}   // namespace f4m_14240b990

// @f4 0x14240be50
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,6,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14240be60 {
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
}   // namespace f4m_14240be60

// @f4 0x14240bfe0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,8,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14240bff0 {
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
}   // namespace f4m_14240bff0

// @f4 0x14240c1e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx>   as3_value.h:675
namespace f4m_14240c1f0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c1f0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c1f0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_14240c1f0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c1f0

// @f4 0x14240c1f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>   as3_value.h:675
namespace f4m_14240c200 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c200 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c200 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_14240c200 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c200

// @f4 0x14240c200
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>   as3_value.h:675
namespace f4m_14240c210 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c210 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c210 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_14240c210 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c210

// @f4 0x14240c210
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>   as3_value.h:675
namespace f4m_14240c220 {
// AS3_Value_Pick_5: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c220 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c220 a_pred);

void AS3_Value_Pick_5(void* a_first, void* a_last, Less_14240c220 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c220

// @f4 0x14240c220
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx>   as3_value.h:675
namespace f4m_14240c230 {
// AS3_Value_Pick_6: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c230 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c230 a_pred);

void AS3_Value_Pick_6(void* a_first, void* a_last, Less_14240c230 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c230

// @f4 0x14240c230
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent>   as3_value.h:675
namespace f4m_14240c240 {
// AS3_Value_Pick_7: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c240 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c240 a_pred);

void AS3_Value_Pick_7(void* a_first, void* a_last, Less_14240c240 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c240

// @f4 0x14240c240
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>   as3_value.h:675
namespace f4m_14240c250 {
// AS3_Value_Pick_8: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c250 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c250 a_pred);

void AS3_Value_Pick_8(void* a_first, void* a_last, Less_14240c250 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c250

// @f4 0x14240c250
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx>   as3_value.h:675
namespace f4m_14240c260 {
// AS3_Value_Pick_9: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c260 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c260 a_pred);

void AS3_Value_Pick_9(void* a_first, void* a_last, Less_14240c260 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c260

// @f4 0x14240c260
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer *>   as3_marshalling.h:2617
namespace f4m_14240c270 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_display_DisplayObjectContainerTI;

void GFx_AS3_ReadArg(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_display_DisplayObjectContainerTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace f4m_14240c270

// @f4 0x14240c2d0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *>   as3_marshalling.h:2617
namespace f4m_14240c2e0 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_gfx_IMECandidateListStyleTI;

void GFx_AS3_ReadArg_2(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_gfx_IMECandidateListStyleTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace f4m_14240c2e0

// @f4 0x14240c340
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_text::TextField *>   as3_marshalling.h:2617
namespace f4m_14240c350 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_text_TextFieldTI;

void GFx_AS3_ReadArg_3(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_text_TextFieldTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace f4m_14240c350

// @f4 0x14240c3b0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:690
namespace f4m_14240c3c0 {
struct StringData
{
    size_t sizeAndFlags;
    int32_t references;
    char text[1];

    size_t Size() const
    {
        return sizeAndFlags & (static_cast<size_t>(-1) >> 1);
    }
};

struct StringKey
{
    uintptr_t dataAndFlags;

    const StringData* Data() const
    {
        return reinterpret_cast<const StringData*>(dataAndFlags & ~uintptr_t(3));
    }
};

struct HashTableData
{
    size_t entryCount;
    size_t indexMask;
};

struct StringHashTable
{
    HashTableData* table;

    ptrdiff_t Scaleform_HashSetBase_findIndexAlt(const StringKey& key) const;
};

size_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, size_t seed);
ptrdiff_t Scaleform_HashSetBase_findIndexCore(const StringHashTable* table, const StringKey& key, size_t bucket);

ptrdiff_t StringHashTable::Scaleform_HashSetBase_findIndexAlt(const StringKey& key) const
{
    if (!table)
        return -1;

    const StringData* data = key.Data();
    const size_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->text, data->Size(), 5381);
    return Scaleform_HashSetBase_findIndexCore(this, key, table->indexMask & hash);
}
}   // namespace f4m_14240c3c0

// @f4 0x14240c420
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:700
namespace f4m_14240c430 {
namespace Scaleform
{

// A string holds a tagged pointer to its data block; characters start 0xc bytes in.
class String
{
public:
    const char* GetBuffer() const
    {
        return reinterpret_cast<const char*>((m_data & ~uintptr_t(3)) + 0xc);
    }

    bool operator==(const String& other) const { return strcmp(GetBuffer(), other.GetBuffer()) == 0; }

private:
    uintptr_t m_data;
};

class StringLH : public String
{
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    Node Second;
};

struct NoCaseHashFunctor
{
    size_t operator()(const String& key) const { return 0; }
};

template <class T, int N>
struct AllocatorLH
{
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef StringLH_HashNode<void*, NoCaseHashFunctor> ImageDescNode;
typedef HashsetCachedNodeEntry<ImageDescNode, ImageDescNode::NodeHashF> ImageDescEntry;
typedef HashSetBase<ImageDescNode, ImageDescNode::NodeHashF, ImageDescNode::NodeAltHashF,
                    AllocatorLH<void*, 2>, ImageDescEntry> ImageDescHashSet;

// src: PC_PDB_2019 0x14240c430
template <>
template <>
intptr_t ImageDescHashSet::findIndexCore<String>(const String& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ImageDescEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ImageDescEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ImageDescEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ImageDescEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_14240c430

// @f4 0x14240c540
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:999
namespace f4m_14240c550 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_14240c550;
void AS3_Value_ReleaseWeakRef(Variant_14240c550* v) throw();
void AS3_Value_ReleaseInternal(Variant_14240c550* v) throw();

struct Variant_14240c550
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_14240c550() : type(0), data(0) {}
    ~Variant_14240c550()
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

extern const char AS3_fl_display_DisplayObjectContainerTI[];
void AS3_Impl_CoerceInternal(void* source, const char* name, Variant_14240c550* out) throw();

void* Impl_Coerce_ctor(void* self, void* source, unsigned __int64* out)
{
    Variant_14240c550 value;
    AS3_Impl_CoerceInternal(source, AS3_fl_display_DisplayObjectContainerTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_14240c550

// @f4 0x14240c5c0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_gfx:   as3_marshalling.h:999
namespace f4m_14240c5d0 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_14240c5d0;
void AS3_Value_ReleaseWeakRef(Variant_14240c5d0* v) throw();
void AS3_Value_ReleaseInternal(Variant_14240c5d0* v) throw();

struct Variant_14240c5d0
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_14240c5d0() : type(0), data(0) {}
    ~Variant_14240c5d0()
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

extern const char AS3_fl_gfx_IMECandidateListStyleTI[];
void AS3_Impl_CoerceInternal(void* source, const char* name, Variant_14240c5d0* out) throw();

void* Impl_Coerce_ctor_2(void* self, void* source, unsigned __int64* out)
{
    Variant_14240c5d0 value;
    AS3_Impl_CoerceInternal(source, AS3_fl_gfx_IMECandidateListStyleTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_14240c5d0

// @f4 0x14240c640
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::TextField   as3_marshalling.h:999
namespace f4m_14240c650 {
extern const unsigned char AS3_fl_text_TextFieldTI[];

struct WeakProxy;
struct TextField;
struct As3Value;
struct CoerceTextField;

extern "C" void AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, As3Value* result, const As3Value* from);
extern "C" void AS3_Value_ReleaseInternal(As3Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(As3Value* value);

struct As3Value
{
    int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        struct
        {
            void* VStr;
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// Scaleform::GFx::AS3::Impl::Coerce<Value, TextField*>::Coerce  // src: PDB 1.10.155
CoerceTextField* Impl_Coerce_ctor_3(CoerceTextField* self, void* vm, TextField** to, const As3Value* from)
{
    As3Value r;
    r.Flags = 0;
    r.pWeakProxy = nullptr;
    AS3_Impl_CoerceInternal(vm, AS3_fl_text_TextFieldTI, &r, from);
    *to = (TextField*)r.value.VS.VStr;
    int flags = r.Flags;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            AS3_Value_ReleaseWeakRef(&r);
        else
            AS3_Value_ReleaseInternal(&r);
    }
    return self;
}
}   // namespace f4m_14240c650

// @f4 0x14240c6c0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<S   as3_marshalling.h:683
namespace f4m_14240c6d0 {
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<SPtr<Instances::fl_gfx::IMECandidateListStyle>, Value>:
// moves the object held by a smart pointer into an AS3 Value and drops the caller's reference.
// src: PDB 1.10.155

extern "C" void AS3_Value_AssignUnsafe_2(void* to, void* pObject); // Scaleform::GFx::AS3::Value::AssignUnsafe
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(struct AS3RefCountBaseGC* object); // Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal

// Scaleform::GFx::AS3::RefCountBaseGC<328>  // src: PDB 1.10.155
struct AS3RefCountBaseGC
{
    void* vftable;
    unsigned char pad08[0x18];
    unsigned int refCount;
};

// SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>  // src: PDB 1.10.155
struct IMECandidateListStyleSPtr
{
    AS3RefCountBaseGC* pObject;
};

void* Impl_ConvertUnsafe_ctor(void* self, void* to, IMECandidateListStyleSPtr& from)
{
    AS3_Value_AssignUnsafe_2(to, from.pObject);

    AS3RefCountBaseGC* object = from.pObject;
    if (object != nullptr)
    {
        if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
        {
            from.pObject = reinterpret_cast<AS3RefCountBaseGC*>(reinterpret_cast<uintptr_t>(object) - 1);
            return self;
        }

        unsigned int refCount = object->refCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            object->refCount = refCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
    return self;
}
}   // namespace f4m_14240c6d0

// @f4 0x14240c870
// Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::AS3::Value const &>::DefArgs2<Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::AS   as3_marshalling.h:1497
namespace f4m_14240c880 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    enum KindType { kUndefined = 0, kNamespace = 9 };
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;

public:
    uint32_t Flags;
    void* Bonus;
    struct V { void* p0; void* p1; } value;
};

namespace Instances { namespace fl_text { class TextField; } }

template <class T0, class T1> struct DefArgs2
{
    DefArgs2(T0 a0, T1 a1);
    T0 _0;
    Value _1;
};

// src: PC_PDB_2019 0x14240c880
template <class T0, class T1> DefArgs2<T0, T1>::DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1)
{
}

template DefArgs2<Instances::fl_text::TextField*, const Value&>::DefArgs2(Instances::fl_text::TextField*, const Value&);

}}}
}   // namespace f4m_14240c880

// @f4 0x14240cb20
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::In   as3_marshalling.h:2268
namespace f4m_14240cb30 {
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

extern char AS3_fl_gfx_IMECandidateListStyleTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_gfx_IMECandidateListStyleTI, &result, extra);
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
}   // namespace f4m_14240cb30

// @f4 0x14240cbb0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:2268
namespace f4m_14240cbc0 {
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

extern char AS3_fl_text_TextFieldTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_text_TextFieldTI, &result, extra);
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
}   // namespace f4m_14240cbc0

// @f4 0x14240cc40
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,unsigned long>::UnboxArgV1<unsigned long,unsigned long>   as3_marshalling.h:2268
namespace f4m_14240cc50 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.AS3_Value_Convert2UInt32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(0) {}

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
template UnboxArgV1<unsigned long, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240cc50

// @f4 0x14240cc90
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>   as3_marshalling.h:2268
namespace f4m_14240cca0 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char AS3_fl_display_DisplayObjectTI;
void AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void AS3_Value_ReleaseInternal(LookupRecord* record);
void AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* AS3_UnboxArgV1_ctor_3(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        AS3_Impl_CoerceInternal(key, &AS3_fl_display_DisplayObjectTI, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cca0

// @f4 0x14240cd20
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *   as3_marshalling.h:2268
namespace f4m_14240cd30 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char AS3_fl_display_InteractiveObjectTI;
void AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void AS3_Value_ReleaseInternal(LookupRecord* record);
void AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* AS3_UnboxArgV1_ctor_4(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        AS3_Impl_CoerceInternal(key, &AS3_fl_display_InteractiveObjectTI, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cd30

// @f4 0x14240cdb0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>   as3_marshalling.h:2268
namespace f4m_14240cdc0 {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char AS3_fl_text_TextFieldTI;
void AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void AS3_Value_ReleaseInternal(LookupRecord* record);
void AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* AS3_UnboxArgV1_ctor_5(Holder* object, void* key, void* other, int enabled, void* context, void** source) {
    object->field_00 = key;
    object->field_08 = other;
    object->field_10 = 0;
    object->field_18 = *source;
    if (enabled != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        AS3_Impl_CoerceInternal(key, &AS3_fl_text_TextFieldTI, &record, context);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace f4m_14240cdc0

// @f4 0x14240cef0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_di   as3_marshalling.h:2268
namespace f4m_14240cf00 {
struct Obj_14240cf00 {
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    int64_t value;      // 0x18
};

extern void AS3_Value_Convert2Number(void* ctx, uint32_t* count, int64_t* value);

Obj_14240cf00* AS3_UnboxArgV1_ctor_6(Obj_14240cf00* self, void* first, void* second, uint32_t count, void* ctx, const int64_t* value) {
    self->second = second;
    self->first = first;
    self->third = 0;
    self->value = *value;
    if (count != 0) {
        uint32_t result;    // out-param, unused here
        AS3_Value_Convert2Number(ctx, &result, &self->value);
    }
    return self;
}
}   // namespace f4m_14240cf00

// @f4 0x14240cf40
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,bool>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_disp   as3_marshalling.h:2268
namespace f4m_14240cf50 {
extern "C" uint8_t AS3_Value_Convert2Boolean(void* self);

struct Cls_14240cf50 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls_14240cf50* AS3_UnboxArgV1_ctor_7(Cls_14240cf50* self, void* a, void* b, uint32_t flag, void* p50, uint8_t* p58)
{
    self->unk00 = a;
    self->unk08 = b;
    self->unk10 = nullptr;
    self->unk18 = *p58;
    if (flag != 0) {
        self->unk18 = AS3_Value_Convert2Boolean(p50);
    }
    return self;
}
}   // namespace f4m_14240cf50

// @f4 0x14240cf80
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalefo   as3_marshalling.h:2268
namespace f4m_14240cf90 {
// src: reasoned name (attach/replace the referenced object of a data holder).

struct RefObject
{
    void* m_pVtable;       // 0x00
    void* m_pData;         // 0x08
    uint64_t m_uPad10;     // 0x10
    long m_lRefCount;      // 0x18
};

struct Entry
{
    uint32_t m_uType;   // 0x00
    uint32_t m_uPad04;  // 0x04
    uint64_t m_uPad08;  // 0x08
    void* m_pExtra;     // 0x10
};

struct Holder
{
    void* m_pA;          // 0x00
    void* m_pB;          // 0x08
    void* m_pC;          // 0x10
    RefObject* m_pObj;   // 0x18
};

extern "C" void GFx_ASStringNode_ReleaseNode(RefObject* obj);
extern "C" void AS3_Value_Convert2String(Entry* entry, bool* result, RefObject** slot);

Holder* AS3_UnboxArgV1_ctor_8(Holder* self, void* a, void* b, int32_t flag, Entry* entry,
                      RefObject** objPtr)
{
    self->m_pA = a;
    self->m_pB = b;
    self->m_pC = 0;

    RefObject*& slot = self->m_pObj;
    RefObject* obj = *objPtr;
    slot = obj;
    obj->m_lRefCount++;

    if (flag)
    {
        uint32_t type = entry->m_uType & 0x1f;
        if (((type - 0xc) <= 3 || type == 0xa) && entry->m_pExtra == 0)
        {
            RefObject* next = (RefObject*)((char*)slot->m_pData + 0x68);
            next->m_lRefCount++;

            RefObject* cur = slot;
            if (--cur->m_lRefCount == 0)
                GFx_ASStringNode_ReleaseNode(cur);
            slot = next;
        }
        else
        {
            bool result;
            AS3_Value_Convert2String(entry, &result, &self->m_pObj);
        }
    }
    return self;
}
}   // namespace f4m_14240cf90

// @f4 0x14240d030
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,unsigned long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Insta   as3_marshalling.h:2268
namespace f4m_14240d040 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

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
namespace fl_display {
class InteractiveObject;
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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.AS3_Value_Convert2UInt32(out);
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
template UnboxArgV1<SPtr<Instances::fl_display::InteractiveObject>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240d040

// @f4 0x14240d080
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,unsigned long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_di   as3_marshalling.h:2268
namespace f4m_14240d090 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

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
namespace fl_display {
class Sprite;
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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.AS3_Value_Convert2UInt32(out);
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
template UnboxArgV1<SPtr<Instances::fl_display::Sprite>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240d090

// @f4 0x14240d210
// Scaleform::GFx::AS3::UnboxArgV1<bool,unsigned long>::UnboxArgV1<bool,unsigned long>   as3_marshalling.h:2268
namespace f4m_14240d220 {
extern "C" void AS3_Value_Convert2UInt32(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* AS3_UnboxArgV1_ctor_9(Result* result, void* first, void* second, uint32_t flag, void* context, const uint32_t& source)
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
        AS3_Value_Convert2UInt32(context, &scratch, value);
    }
    return result;
}
}   // namespace f4m_14240d220

// @f4 0x14240d250
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>   as3_marshalling.h:2268
namespace f4m_14240d260 {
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

extern char AS3_fl_display_InteractiveObjectTI;
void AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void AS3_Value_ReleaseWeakRef(ScriptValue* value);
void AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* AS3_UnboxArgV1_ctor_10(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        AS3_Impl_CoerceInternal(owner, &AS3_fl_display_InteractiveObjectTI, &value, argument);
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
}   // namespace f4m_14240d260

// @f4 0x14240d2e0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>   as3_marshalling.h:2268
namespace f4m_14240d2f0 {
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

extern char AS3_fl_text_TextFieldTI;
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
        AS3_Impl_CoerceInternal(owner, &AS3_fl_text_TextFieldTI, &value, argument);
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
}   // namespace f4m_14240d2f0

// @f4 0x14240d370
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,unsigne   as3_marshalling.h:2342
namespace f4m_14240d380 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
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
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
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

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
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

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240d380
}   // namespace f4m_14240d380

// @f4 0x14240d450
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value c   as3_marshalling.h:2342
namespace f4m_14240d460 {
struct AS3Value_14240d460;
struct ASStringNode_14240d460;
struct ASString_14240d460;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240d460* v);
void AS3_Value_ReleaseInternal(AS3Value_14240d460* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240d460* outVal, const AS3Value_14240d460* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240d460* node);
struct CheckResult_14240d460 { bool ok; };
CheckResult_14240d460* AS3_Value_Convert2String(const AS3Value_14240d460* self, CheckResult_14240d460* out, ASString_14240d460& res);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct ASStringManager_14240d460 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d460 {
    uint8_t unk00[0x08];
    ASStringManager_14240d460* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240d460 {
    ASStringNode_14240d460* pNode;

    ASString_14240d460(ASStringNode_14240d460* n) : pNode(n) {}
    ASString_14240d460(const ASString_14240d460& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d460* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d460 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d460() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d460();
};

AS3Value_14240d460::~AS3Value_14240d460() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d460 {
    void* d1;
    ASString_14240d460 d2;
};

struct UnboxArgV2_14240d460 {
    VM_14240d460* vm;
    AS3Value_14240d460* result;
    void* v1;
    ASString_14240d460 v2;

    UnboxArgV2_14240d460() : v2(static_cast<ASStringNode_14240d460*>(0)) {}
};

// src: PC_PDB_2019 0x14240d460
UnboxArgV2_14240d460* AS3_UnboxArgV2_ctor_2(UnboxArgV2_14240d460* self, VM_14240d460& vm_, AS3Value_14240d460& r_, uint32_t argc, const AS3Value_14240d460* argv, const DefPair_14240d460& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d460 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d460* nn = reinterpret_cast<ASStringNode_14240d460*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d460 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d460

// @f4 0x14240d9a0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,S   as3_marshalling.h:2342
namespace f4m_14240d9b0 {
struct AS3Value_14240d9b0;
struct ASStringNode_14240d9b0;
struct ASString_14240d9b0;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240d9b0* v);
void AS3_Value_ReleaseInternal(AS3Value_14240d9b0* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240d9b0* outVal, const AS3Value_14240d9b0* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240d9b0* node);
struct CheckResult_14240d9b0 { bool ok; };
CheckResult_14240d9b0* AS3_Value_Convert2String(const AS3Value_14240d9b0* self, CheckResult_14240d9b0* out, ASString_14240d9b0& res);
extern uint8_t AS3_fl_display_SpriteTI;
}

struct ASStringManager_14240d9b0 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240d9b0 {
    uint8_t unk00[0x08];
    ASStringManager_14240d9b0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240d9b0 {
    ASStringNode_14240d9b0* pNode;

    ASString_14240d9b0(ASStringNode_14240d9b0* n) : pNode(n) {}
    ASString_14240d9b0(const ASString_14240d9b0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240d9b0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240d9b0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240d9b0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240d9b0();
};

AS3Value_14240d9b0::~AS3Value_14240d9b0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240d9b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240d9b0 {
    void* d1;
    ASString_14240d9b0 d2;
};

struct UnboxArgV2_14240d9b0 {
    VM_14240d9b0* vm;
    AS3Value_14240d9b0* result;
    void* v1;
    ASString_14240d9b0 v2;

    UnboxArgV2_14240d9b0() : v2(static_cast<ASStringNode_14240d9b0*>(0)) {}
};

// src: PC_PDB_2019 0x14240d9b0
UnboxArgV2_14240d9b0* AS3_UnboxArgV2_ctor_3(UnboxArgV2_14240d9b0* self, VM_14240d9b0& vm_, AS3Value_14240d9b0& r_, uint32_t argc, const AS3Value_14240d9b0* argv, const DefPair_14240d9b0& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240d9b0 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_SpriteTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240d9b0* nn = reinterpret_cast<ASStringNode_14240d9b0*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240d9b0 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240d9b0

// @f4 0x14240dac0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3:   as3_marshalling.h:2342
namespace f4m_14240dad0 {
// Result of a conversion: a one-byte status object.
class CheckResult {
public:
    CheckResult(bool r) : result(r) {}
    bool result;
};

// Scripting value: kind flags, a bonus pointer and the payload.
struct Value {
    uint32_t flags;   // 0x00
    uint32_t unk04;   // 0x04
    void* bonus;      // 0x08
    void* object;     // 0x10
    void* extra;      // 0x18

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void AS3_Value_ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();
    CheckResult AS3_Value_Convert2UInt32(uint32_t& out) const;
};

void AS3_Impl_CoerceInternal(void* vm, const void* traits, Value& result, const Value& source);

extern const char AS3_fl_display_SpriteTI[];

struct ScriptVM;
inline bool IsException(const ScriptVM& vm) { return *(reinterpret_cast<const uint8_t*>(&vm) + 0xa8) != 0; }

// Default values for the two unboxed arguments.
struct DefaultArgs {
    void* a0;      // 0x00
    uint32_t a1;   // 0x08
};

// Unboxed arguments of a two-argument native: an object and an unsigned int.
struct UnboxArgs {
    ScriptVM* vm;     // 0x00
    Value* result;    // 0x08
    void* a0;         // 0x10
    uint32_t a1;      // 0x18

    UnboxArgs* AS3_UnboxArgV2_ctor_4(ScriptVM& vm, Value& result, unsigned argc, const Value* argv, const DefaultArgs& defaults);
};

UnboxArgs* UnboxArgs::AS3_UnboxArgV2_ctor_4(ScriptVM& machine, Value& out, unsigned argc, const Value* argv, const DefaultArgs& defaults)
{
    vm = &machine;
    result = &out;
    a0 = defaults.a0;
    if (argc != 0) {
        Value converted;
        AS3_Impl_CoerceInternal(&machine, AS3_fl_display_SpriteTI, converted, argv[0]);
        a0 = converted.object;
        if (converted.GetKind() > 9) {
            if (converted.IsWeakRef())
                converted.AS3_Value_ReleaseWeakRef();
            else
                converted.AS3_Value_ReleaseInternal();
        }
    }
    a1 = defaults.a1;
    if (!IsException(machine) && argc > 1)
        argv[1].AS3_Value_Convert2UInt32(a1);
    return this;
}
}   // namespace f4m_14240dad0

// @f4 0x14240db90
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::AS3::Value const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const    as3_marshalling.h:2419
namespace f4m_14240dba0 {
extern char AS3_fl_text_TextFieldTI;

struct Variable_14240dba0
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Extra_14240dba0
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Settings_14240dba0
{
    void* value;                // 0x00
    char* option;               // 0x08
};

void AS3_Impl_CoerceInternal(void* owner, void* name, Variable_14240dba0* out, Extra_14240dba0* extra);
void AS3_Value_ReleaseWeakRef(Variable_14240dba0* variable);
void AS3_Value_ReleaseInternal(Variable_14240dba0* variable);

struct Binding_14240dba0
{
    void* owner;                // 0x00
    void* second;               // 0x08
    void* value;                // 0x10
    char* member;               // 0x18

    Binding_14240dba0* AS3_UnboxArgV2_ctor_5(void* ownerIn, void* secondIn, uint32_t count, Extra_14240dba0* extra, Settings_14240dba0* settings);
};

Binding_14240dba0* Binding_14240dba0::AS3_UnboxArgV2_ctor_5(void* ownerIn, void* secondIn, uint32_t count, Extra_14240dba0* extra, Settings_14240dba0* settings)
{
    Extra_14240dba0* e = extra;
    owner = ownerIn;
    second = secondIn;
    value = settings->value;
    if (count)
    {
        Variable_14240dba0 variable;
        variable.flags = 0;
        variable.data = 0;
        AS3_Impl_CoerceInternal(ownerIn, &AS3_fl_text_TextFieldTI, &variable, extra);
        value = variable.result;
        if ((int)(variable.flags & 0x1f) > 9)
        {
            if (variable.IsHeap())
                AS3_Value_ReleaseWeakRef(&variable);
            else
                AS3_Value_ReleaseInternal(&variable);
        }
    }
    member = count > 1 ? e->member : (char*)&settings->option;
    return this;
}
}   // namespace f4m_14240dba0

// @f4 0x14240dc50
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,S   as3_marshalling.h:2342
namespace f4m_14240dc60 {
struct AS3Value_14240dc60;
struct ASStringNode_14240dc60;
struct ASString_14240dc60;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14240dc60* v);
void AS3_Value_ReleaseInternal(AS3Value_14240dc60* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14240dc60* outVal, const AS3Value_14240dc60* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_14240dc60* node);
struct CheckResult_14240dc60 { bool ok; };
CheckResult_14240dc60* AS3_Value_Convert2String(const AS3Value_14240dc60* self, CheckResult_14240dc60* out, ASString_14240dc60& res);
extern uint8_t AS3_fl_text_TextFieldTI;
}

struct ASStringManager_14240dc60 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_14240dc60 {
    uint8_t unk00[0x08];
    ASStringManager_14240dc60* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_14240dc60 {
    ASStringNode_14240dc60* pNode;

    ASString_14240dc60(ASStringNode_14240dc60* n) : pNode(n) {}
    ASString_14240dc60(const ASString_14240dc60& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_14240dc60* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_14240dc60 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14240dc60() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_14240dc60();
};

AS3Value_14240dc60::~AS3Value_14240dc60() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_14240dc60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_14240dc60 {
    void* d1;
    ASString_14240dc60 d2;
};

struct UnboxArgV2_14240dc60 {
    VM_14240dc60* vm;
    AS3Value_14240dc60* result;
    void* v1;
    ASString_14240dc60 v2;

    UnboxArgV2_14240dc60() : v2(static_cast<ASStringNode_14240dc60*>(0)) {}
};

// src: PC_PDB_2019 0x14240dc60
UnboxArgV2_14240dc60* AS3_UnboxArgV2_ctor(UnboxArgV2_14240dc60* self, VM_14240dc60& vm_, AS3Value_14240dc60& r_, uint32_t argc, const AS3Value_14240dc60* argv, const DefPair_14240dc60& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_14240dc60 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_text_TextFieldTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_14240dc60* nn = reinterpret_cast<ASStringNode_14240dc60*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_14240dc60 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_14240dc60

// @f4 0x14240df20
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,bool,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,bool,unsigned long>   as3_marshalling.h:2342
namespace f4m_14240df30 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.AS3_Value_Convert2UInt32(out);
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
template UnboxArgV2<Value, bool, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<bool, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240df30

// @f4 0x14240dfa0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double,double>::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances   as3_marshalling.h:2342
namespace f4m_14240dfb0 {
struct Slot_14240dfb0 {
    uint8_t unk00[0x20];
};

struct Source_14240dfb0 {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result_14240dfb0 {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};

uint8_t* AS3_Value_Convert2Number(Slot_14240dfb0* slot, uint32_t* scratch, uint64_t* value);

Result_14240dfb0* AS3_UnboxArgV2_ctor_6(Result_14240dfb0* result, uint64_t a, uint64_t b, uint32_t count,
                                Slot_14240dfb0* slots, uint64_t* source)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = a;
    result->value10 = 0;
    result->value18 = source[0];
    if (count != 0)
        AS3_Value_Convert2Number(&slots[0], &scratch, &result->value18);
    result->value20 = source[1];
    if (*(uint8_t*)((uint8_t*)a + 0xa8) == 0 && count > 1)
        AS3_Value_Convert2Number(&slots[1], &scratch, &result->value20);
    return result;
}
}   // namespace f4m_14240dfb0

// @f4 0x14240e030
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,bool,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Inst   as3_marshalling.h:2342
namespace f4m_14240e040 {
// The outcome of a conversion, returned through memory.
struct CheckResult {
    CheckResult(bool succeeded);

    bool succeeded;
};

// A 32-byte script value.
struct Value {
    bool AS3_Value_Convert2Boolean() const;
    CheckResult AS3_Value_Convert2UInt32(uint32_t& result) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct VM {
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
    bool hasPendingError;
};

// The values the two optional arguments take when they are left out.
struct ArgumentDefaults {
    bool flag;
    uint32_t number;
};

struct CallState {
    CallState* AS3_UnboxArgV2_ctor_7(VM* vm, void* owner, uint32_t argCount, const Value* args,
                             const ArgumentDefaults* defaults);

    VM* vm;
    void* owner;
    void* unk10;
    bool flag;
    uint32_t unk1C;
    uint32_t number;
};

// Sets the state up from a script call: the first argument, when given, is read as a flag and the second as an
// unsigned number, unless the VM already has an error pending; missing arguments take the defaults.
CallState* CallState::AS3_UnboxArgV2_ctor_7(VM* vm, void* owner, uint32_t argCount, const Value* args,
                                    const ArgumentDefaults* defaults)
{
    this->vm = vm;
    this->owner = owner;
    unk10 = 0;
    flag = defaults->flag;
    if (argCount != 0) {
        flag = args[0].AS3_Value_Convert2Boolean();
    }
    number = defaults->number;
    if (!vm->hasPendingError && argCount > 1) {
        args[1].AS3_Value_Convert2UInt32(number);
    }
    return this;
}
}   // namespace f4m_14240e040

// @f4 0x14240e0c0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Di   as3_marshalling.h:2342
namespace f4m_14240e0d0 {
extern const unsigned char AS3_fl_display_DisplayObjectContainerTI[];

struct DisplayObjectContainer;
struct StringManager;

// src: PDB 1.10.155
struct As3Vm
{
    char pad_00[0xa8];
    bool HandleException;  // 0xa8
};

// src: PDB 1.10.155
struct StringNode
{
    char pad_00[8];
    StringManager* pManager;  // 0x8
    char pad_10[8];
    int RefCount;  // 0x18
};

// src: PDB 1.10.155
struct StringManager
{
    char pad_00[0x68];
    StringNode NullStringNode;  // 0x68
};

// src: PDB 1.10.155
struct As3String
{
    StringNode* pNode;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;         // 0x0
    int pad_04;
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs2
struct DefArgsGfx
{
    As3String _0;                // 0x0
    DisplayObjectContainer* _1;  // 0x18
};

struct UnboxArgInteractiveObject
{
    As3Vm* Vm;                   // 0x0
    Value* Result;               // 0x8
    void* r;                     // 0x10
    As3String a0;                // 0x18
    DisplayObjectContainer* a1;  // 0x20
};

extern "C" void AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, Value* result, const Value* from);
extern "C" void AS3_Value_Convert2String(const Value* from, bool* ok, As3String* dst);
extern "C" void AS3_Value_ReleaseInternal(Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Value* value);
extern "C" void GFx_ASStringNode_ReleaseNode(StringNode* node);

// Scaleform::GFx::AS3::UnboxArgV2<SPtr<InteractiveObject>, ASString const&, DisplayObjectContainer*>::UnboxArgV2  // src: PDB 1.10.155
UnboxArgInteractiveObject* AS3_UnboxArgV2_ctor_8(UnboxArgInteractiveObject* self, As3Vm* vm, Value* result,
                                        unsigned int argc, const Value* argv, const DefArgsGfx* da)
{
    const Value* arg = argv;

    self->Vm = vm;
    self->Result = result;
    self->r = nullptr;

    const DefArgsGfx* args = da;
    StringNode* node = args->_0.pNode;
    self->a0.pNode = node;
    ++node->RefCount;

    if (argc != 0)
    {
        int type = arg->Flags & 0x1f;
        if (((unsigned int)(type - 12) <= 3 || type == 10) && arg->value.VS.VStr == nullptr)
        {
            StringNode* nullNode = &self->a0.pNode->pManager->NullStringNode;
            ++nullNode->RefCount;
            StringNode* old = self->a0.pNode;
            if (--old->RefCount == 0)
                GFx_ASStringNode_ReleaseNode(old);
            self->a0.pNode = nullNode;
        }
        else
        {
            int ok;
            AS3_Value_Convert2String(arg, (bool*)&ok, &self->a0);
        }
    }

    self->a1 = args->_1;

    if (!vm->HandleException && argc > 1)
    {
        Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        AS3_Impl_CoerceInternal(vm, AS3_fl_display_DisplayObjectContainerTI, &to, arg + 1);
        self->a1 = (DisplayObjectContainer*)to.value.VS.VStr;
        int flags = to.Flags;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                AS3_Value_ReleaseWeakRef(&to);
            else
                AS3_Value_ReleaseInternal(&to);
        }
    }

    return self;
}
}   // namespace f4m_14240e0d0

// @f4 0x14240e200
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::In   as3_marshalling.h:2342
namespace f4m_14240e210 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char AS3_fl_display_InteractiveObjectTI;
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
class InteractiveObject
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

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_InteractiveObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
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
            UnboxValue(argv[0], a0);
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
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e210
}   // namespace f4m_14240e210

// @f4 0x14240e340
// Scaleform::GFx::AS3::UnboxArgV2<bool,unsigned long,unsigned long>::UnboxArgV2<bool,unsigned long,unsigned long>   as3_marshalling.h:2342
namespace f4m_14240e350 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.AS3_Value_Convert2UInt32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(false) {}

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
template UnboxArgV2<bool, unsigned long, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<unsigned long, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240e350

// @f4 0x14240e3d0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::UnboxArgV3<Sc   as3_marshalling.h:2442
namespace f4m_14240e3e0 {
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

// A context of the kind that carries a second counted object at +0x10, the one this build takes.
struct OuterBuildContext : BuildContext
{
	CountedObject* m_outerCounted;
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
struct BuiltObject_14240e3e0
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void AS3_UnboxArgV2_ctor_3(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject_14240e3e0* AS3_UnboxArgV3_ctor(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject_14240e3e0* BuiltObject_14240e3e0::AS3_UnboxArgV3_ctor(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	AS3_UnboxArgV2_ctor_3(a_settings, a_extra, a_level, a_source, context);
	m_counted = static_cast<OuterBuildContext*>(context)->m_outerCounted;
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
}   // namespace f4m_14240e3e0

// @f4 0x14240e490
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Bitm   as3_marshalling.h:2442
namespace f4m_14240e4a0 {
// src: reasoned name
struct Result_14240e4a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_14240e4a0 {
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
struct Source_14240e4a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_14240e4a0 {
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
struct Variant_14240e4a0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_14240e4a0* AS3_UnboxArgV2_ctor(Result_14240e4a0* self, Context_14240e4a0* context, void* arg3, uint32_t count, Frame_14240e4a0* frame, Source_14240e4a0* source);
void AS3_Impl_CoerceInternal(Context_14240e4a0* context, const void* name, Variant_14240e4a0* out, uint64_t* slot);
void AS3_Value_ReleaseWeakRef(Variant_14240e4a0* variant);
void AS3_Value_ReleaseInternal(Variant_14240e4a0* variant);
extern char AS3_fl_display_BitmapDataTI;

inline void Variant_14240e4a0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

Result_14240e4a0* AS3_UnboxArgV3_ctor_2(Result_14240e4a0* self, Context_14240e4a0* context, void* arg3, uint32_t count, Frame_14240e4a0* frame, Source_14240e4a0* source)
{
    AS3_UnboxArgV2_ctor(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_14240e4a0 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_display_BitmapDataTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_14240e4a0

// @f4 0x14240e560
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,bool,unsigned long,Scaleform::GFx::ASString const &>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,bool,unsigned long,Scaleform::GFx::   as3_marshalling.h:2442
namespace f4m_14240e570 {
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
struct BuiltObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void AS3_UnboxArgV2_ctor_9(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject* AS3_UnboxArgV3_ctor_3(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject* BuiltObject::AS3_UnboxArgV3_ctor_3(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	AS3_UnboxArgV2_ctor_9(a_settings, a_extra, a_level, a_source, context);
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
}   // namespace f4m_14240e570

// @f4 0x14240e620
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double,double,bool>::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Inst   as3_marshalling.h:2442
namespace f4m_14240e630 {
struct A_14240e630 { char pad[0xa8]; uint8_t flag; };
struct B_14240e630 { char pad[0x10]; uint8_t value; };
struct C_14240e630 { char pad[0x40]; char sub[8]; };

struct Obj_14240e630
{
    char pad00[0x28];
    uint8_t result;             // 0x28
};

void AS3_UnboxArgV2_ctor_6(Obj_14240e630* self, A_14240e630* a, void* b, uint32_t c, C_14240e630* d, B_14240e630* e);
uint8_t AS3_Value_Convert2Boolean(void* sub);

Obj_14240e630* AS3_UnboxArgV3_ctor_4(Obj_14240e630* self, A_14240e630* a, void* b, uint32_t c, C_14240e630* d, B_14240e630* e)
{
    AS3_UnboxArgV2_ctor_6(self, a, b, c, d, e);
    self->result = e->value;
    if (!a->flag && c > 2)
        self->result = AS3_Value_Convert2Boolean(d->sub);
    return self;
}
}   // namespace f4m_14240e630

// @f4 0x14240e6a0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Di   as3_marshalling.h:2442
namespace f4m_14240e6b0 {
extern "C" void AS3_UnboxArgV2_ctor_8(void* self, void* a2, void* a3, uint32_t a4, void* a5, void* a6);
extern "C" uint8_t AS3_Value_Convert2Boolean(void* self);

struct Obj_14240e6b0 {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Arg6_14240e6b0 {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

struct Arg2_14240e6b0 {
    uint8_t unk00[0xa8];
    uint8_t unkA8;
};

extern "C" Obj_14240e6b0* AS3_UnboxArgV3_ctor_5(Obj_14240e6b0* self, Arg2_14240e6b0* a2, void* a3, uint32_t a4, uint8_t* a5, Arg6_14240e6b0* a6)
{
    AS3_UnboxArgV2_ctor_8(self, a2, a3, a4, a5, a6);
    self->unk28 = a6->unk10;
    if (a2->unkA8 == 0 && a4 > 2) {
        self->unk28 = AS3_Value_Convert2Boolean(a5 + 0x40);
    }
    return self;
}
}   // namespace f4m_14240e6b0

// @f4 0x14240e720
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::In   as3_marshalling.h:2442
namespace f4m_14240e730 {
// Base setup shared by the object's constructor.  src: reasoned name
void AS3_UnboxArgV2_ctor_10(void* self, void* arg2, void* arg3, uint32_t mode, void* arg5, void* arg6);

// Recomputes the byte at +0x40.  src: reasoned name
uint8_t AS3_Value_Convert2Boolean(void* object);

// Object configured here.  src: reasoned name
struct Configured {
    char pad000[0x28];
    uint8_t state28;    // +0x28
};

// Copies the source flags into the object and optionally re-evaluates them.  src: reasoned name
Configured* AS3_UnboxArgV3_ctor_6(Configured* self, void* arg2, void* arg3, uint32_t mode,
                          void* arg5, void* arg6)
{
    AS3_UnboxArgV2_ctor_10(self, arg2, arg3, mode, arg5, arg6);

    self->state28 = *(uint8_t*)((char*)arg6 + 0x10);
    if (*(uint8_t*)((char*)arg2 + 0xa8) == 0 && mode > 2)
        self->state28 = AS3_Value_Convert2Boolean((char*)arg5 + 0x40);
    return self;
}
}   // namespace f4m_14240e730

// @f4 0x14240e7a0
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Di   as3_marshalling.h:2517
namespace f4m_14240e7b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_display_InteractiveObjectTI;
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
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
        bool bValue;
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
class InteractiveObject
{
};
class DisplayObjectContainer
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

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_InteractiveObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::DisplayObjectContainer*, bool,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e7b0
}   // namespace f4m_14240e7b0

// @f4 0x14240e890
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::In   as3_marshalling.h:2517
namespace f4m_14240e8a0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);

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
        bool bValue;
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
class InteractiveObject
{
};
class DisplayObjectContainer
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

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*, bool, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240e8a0
}   // namespace f4m_14240e8a0

// @f4 0x14240e940
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Di   as3_marshalling.h:2548
namespace f4m_14240e950 {
struct Result_14240e950 {
    uint8_t unk00[0x38];
    uint8_t flag;                 
};

struct Arg2_14240e950 {
    uint8_t unk00[0xa8];
    uint8_t blocked;              
};

struct Arg6_14240e950 {
    uint8_t unk00[0x20];
    uint8_t flag;                 
};

struct Arg5_14240e950 {
    uint8_t unk00[0x80];
    uint8_t inner;                
};

void AS3_UnboxArgV4_ctor(Result_14240e950* result, Arg2_14240e950* arg2, void* arg3, uint32_t arg4, Arg5_14240e950* arg5, Arg6_14240e950* arg6);
uint8_t AS3_Value_Convert2Boolean(void* inner);

Result_14240e950* AS3_UnboxArgV5_ctor(Result_14240e950* result, Arg2_14240e950* arg2, void* arg3, uint32_t arg4, Arg5_14240e950* arg5, Arg6_14240e950* arg6)
{
    AS3_UnboxArgV4_ctor(result, arg2, arg3, arg4, arg5, arg6);
    result->flag = arg6->flag;
    if (arg2->blocked == 0 && arg4 > 4)
        result->flag = AS3_Value_Convert2Boolean(&arg5->inner);
    return result;
}
}   // namespace f4m_14240e950

// @f4 0x14240e9c0
// Scaleform::GFx::AS3::UnboxArgV6<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Instances::fl_display::Di   as3_marshalling.h:2579
namespace f4m_14240e9d0 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2UInt32(unsigned long& v) const;
};

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display { class InteractiveObject; class DisplayObjectContainer; }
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
    char pad[0x40];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x14240e9d0
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        argv[5].Convert2UInt32(a5);
}

template class UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>;

}}}
}   // namespace f4m_14240e9d0

// @f4 0x14240ea50
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::DisplayObjectEx   as3_obj_gfx_displayobjectex.cpp:152
namespace f4m_14240ea60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f174b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_DisplayObjectEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_DisplayObjectEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f174b0;
    return this;
}
}   // namespace f4m_14240ea60

// @f4 0x14240ea80
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::DisplayObjectEx   as3_obj_gfx_displayobjectex.cpp:35
namespace f4m_14240ea90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_DisplayObjectEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_DisplayObjectEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f17510;
    return this;
}
}   // namespace f4m_14240ea90

// @f4 0x14240eab0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::Extensions   as3_obj_gfx_extensions.cpp:321
namespace f4m_14240eac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17110[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_Extensions_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_Extensions_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17110;
    return this;
}
}   // namespace f4m_14240eac0

// @f4 0x14240eae0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::Extensions   as3_obj_gfx_extensions.cpp:41
namespace f4m_14240eaf0 {
extern "C" void AS3_Class_ctor(void* self);
extern "C" void* DAT_142f17170;

struct Cls_14240eaf0 {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" Cls_14240eaf0* fl_gfx_Extensions_ctor_2(Cls_14240eaf0* self)
{
    AS3_Class_ctor(self);
    self->vtable = &DAT_142f17170;
    self->unk50 = 0;
    self->unk54 = 1;
    self->unk58 = 2;
    self->unk5c = 3;
    return self;
}
}   // namespace f4m_14240eaf0

// @f4 0x14240eb20
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:96
namespace f4m_14240eb30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f181d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusEventEx_ctor();
};
// Base class constructor.
void fl_events_FocusEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusEventEx_ctor()
{
    fl_events_FocusEvent_ctor(this);
    vftable = DAT_142f181d0;
    return this;
}
}   // namespace f4m_14240eb30

// @f4 0x14240eb50
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:74
namespace f4m_14240eb60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18150[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusEventEx_ctor_2();
};
// Base class constructor.
void fl_events_FocusEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusEventEx_ctor_2()
{
    fl_events_FocusEvent_ctor_2(this);
    vftable = DAT_142f18150;
    return this;
}
}   // namespace f4m_14240eb60

// @f4 0x14240eb80
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::FocusEventEx   as3_obj_gfx_focuseventex.cpp:39
namespace f4m_14240eb90 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned int uiValue;
};
extern void* DAT_142f18090[];
void fl_events_FocusEvent_ctor_3(Object* apThis);

Object* fl_gfx_FocusEventEx_ctor_3(Object* apThis)
{
	fl_events_FocusEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f18090;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240eb90

// @f4 0x14240ebb0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::FocusManager   as3_obj_gfx_focusmanager.cpp:540
namespace f4m_14240ebc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16f90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusManager_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusManager_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f16f90;
    return this;
}
}   // namespace f4m_14240ebc0

// @f4 0x14240ebe0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::FocusManager   as3_obj_gfx_focusmanager.cpp:36
namespace f4m_14240ebf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16ff0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_FocusManager_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_FocusManager_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f16ff0;
    return this;
}
}   // namespace f4m_14240ebf0

// @f4 0x14240ec10
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::GamePad   as3_obj_gfx_gamepad.cpp:134
namespace f4m_14240ec20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17cf0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePad_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePad_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17cf0;
    return this;
}
}   // namespace f4m_14240ec20

// @f4 0x14240ec40
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::GamePad   as3_obj_gfx_gamepad.cpp:35
namespace f4m_14240ec50 {
struct ScriptValue;
void AS3_Value_ReleaseWeakRef(ScriptValue*);
void AS3_Value_ReleaseInternal(ScriptValue*);
union ValuePayload {
    unsigned integer;
    double number;
    void* closure[2];
    ValuePayload() {}
    explicit ValuePayload(unsigned value) : integer(value) {}
};
struct ScriptValue {
    unsigned flags;
    void* weakReference;
    ValuePayload data;
    void Initialize() { flags = 0; weakReference = 0; }
    void SetUnsigned(unsigned value) {
        unsigned state = flags;
        if (static_cast<int>(state & 31) > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
        flags = (flags & ~31u) | 3;
        data = ValuePayload(value);
    }
};
struct KeyConstants {
    void** dispatch;
    ScriptValue& Key(unsigned index) {
        return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(this) + 0x50 + index * sizeof(ScriptValue));
    }
};
extern void* DAT_142f17d50[];
void AS3_Class_ctor(KeyConstants*, void*);
KeyConstants* fl_gfx_GamePad_ctor(KeyConstants* object, void* traits)
{
    AS3_Class_ctor(object, traits);
    object->dispatch = DAT_142f17d50;
    object->Key(0).Initialize();
    object->Key(1).Initialize();
    object->Key(2).Initialize();
    object->Key(3).Initialize();
    object->Key(4).Initialize();
    object->Key(5).Initialize();
    object->Key(6).Initialize();
    object->Key(7).Initialize();
    object->Key(8).Initialize();
    object->Key(9).Initialize();
    object->Key(10).Initialize();
    object->Key(11).Initialize();
    object->Key(12).Initialize();
    object->Key(13).Initialize();
    object->Key(14).Initialize();
    object->Key(15).Initialize();
    object->Key(16).Initialize();
    object->Key(17).Initialize();
    object->Key(18).Initialize();
    object->Key(19).Initialize();
    object->Key(20).Initialize();
    object->Key(21).Initialize();
    object->Key(22).Initialize();
    object->Key(23).Initialize();
    object->Key(24).Initialize();
    object->Key(25).Initialize();
    object->Key(26).Initialize();
    object->Key(27).Initialize();
    object->Key(28).Initialize();
    object->Key(0).SetUnsigned(0);
    object->Key(1).SetUnsigned(0xff00);
    object->Key(3).SetUnsigned(0xff02);
    object->Key(4).SetUnsigned(0xff03);
    object->Key(5).SetUnsigned(0xff04);
    object->Key(6).SetUnsigned(0xff05);
    object->Key(7).SetUnsigned(0xff06);
    object->Key(8).SetUnsigned(0xff07);
    object->Key(9).SetUnsigned(0xff08);
    object->Key(10).SetUnsigned(0xff09);
    object->Key(11).SetUnsigned(0xff0a);
    object->Key(12).SetUnsigned(0xff0b);
    object->Key(13).SetUnsigned(0xff0c);
    object->Key(14).SetUnsigned(0xff0d);
    object->Key(15).SetUnsigned(0xff0e);
    object->Key(16).SetUnsigned(0xff0f);
    object->Key(17).SetUnsigned(0xff10);
    object->Key(18).SetUnsigned(0xff11);
    object->Key(19).SetUnsigned(0xff12);
    object->Key(20).SetUnsigned(0xff13);
    object->Key(21).SetUnsigned(0xff14);
    object->Key(22).SetUnsigned(0xff15);
    object->Key(23).SetUnsigned(0xff16);
    object->Key(24).SetUnsigned(0xff17);
    object->Key(25).SetUnsigned(0xff18);
    object->Key(26).SetUnsigned(0xff19);
    object->Key(27).SetUnsigned(0xff1a);
    object->Key(28).SetUnsigned(0xff1b);
    return object;
}
}   // namespace f4m_14240ec50

// @f4 0x14240f590
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:296
namespace f4m_14240f5a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17f60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f17f60;
    return this;
}
}   // namespace f4m_14240f5a0

// @f4 0x14240f5c0
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:277
namespace f4m_14240f5d0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f17fc0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eaf208[];

Object* fl_gfx_GamePadAnalogEvent_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f17fc0;
	apThis->pVtable50 = DAT_142eaf208;
	return apThis;
}
}   // namespace f4m_14240f5d0

// @f4 0x14240f5f0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:256
namespace f4m_14240f600 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17ee0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor_3();
};
// Base class constructor.
void fl_events_Event_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor_3()
{
    fl_events_Event_ctor_2(this);
    vftable = DAT_142f17ee0;
    return this;
}
}   // namespace f4m_14240f600

// @f4 0x14240f620
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::GamePadAnalogEvent   as3_obj_gfx_gamepadanalogevent.cpp:59
namespace f4m_14240f630 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17e20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_GamePadAnalogEvent_ctor_4();
};
// Base class constructor.
void fl_events_Event_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_GamePadAnalogEvent_ctor_4()
{
    fl_events_Event_ctor_3(this);
    vftable = DAT_142f17e20;
    return this;
}
}   // namespace f4m_14240f630

// @f4 0x14240f650
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:98
namespace f4m_14240f660 {
extern char DAT_142f188e0;      // the games vtable for this class
extern void fl_Object_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14240f660 {
public:
    void* vtbl;                 // +0x00

    Cls14240f660* fl_gfx_IMECandidateListStyle_ctor();
};

Cls14240f660* Cls14240f660::fl_gfx_IMECandidateListStyle_ctor()
{
    fl_Object_ctor(this);
    vtbl = &DAT_142f188e0;
    return this;
}
}   // namespace f4m_14240f660

// @f4 0x14240f680
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:76
namespace f4m_14240f690 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18860[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMECandidateListStyle_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMECandidateListStyle_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f18860;
    return this;
}
}   // namespace f4m_14240f690

// @f4 0x14240f6b0
// Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle::IMECandidateListStyle   as3_obj_gfx_imecandidateliststyle.cpp:47
namespace f4m_14240f6c0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};
extern void* DAT_142f187c0[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_gfx_IMECandidateListStyle_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f187c0;
	apThis->u40 = 0xffffffffffffffff;
	apThis->u48 = 0xffffffffffffffff;
	apThis->u50 = 0xffffffffffffffff;
	apThis->u58 = 0xffffffffffffffff;
	apThis->u60 = 0xffffffffffffffff;
	return apThis;
}
}   // namespace f4m_14240f6c0

// @f4 0x14240f700
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:112
namespace f4m_14240f710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f185e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEventEx_ctor_2();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEventEx_ctor_2()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f185e0;
    return this;
}
}   // namespace f4m_14240f710

// @f4 0x14240f730
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:86
namespace f4m_14240f740 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
	void** pVtable70;
	void** pVtable78;
	void** pVtable80;
	void** pVtable88;
};
extern void* DAT_142f18640[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f18708[];
extern void* DAT_142f18720[];
extern void* DAT_142f18738[];
extern void* DAT_142f18750[];
extern void* DAT_142f18760[];
extern void* DAT_142f18778[];
extern void* DAT_142f18790[];
extern void* DAT_142f187a8[];

Object* fl_gfx_IMEEventEx_ctor(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f18640;
	apThis->pVtable50 = DAT_142f18708;
	apThis->pVtable58 = DAT_142f18720;
	apThis->pVtable60 = DAT_142f18738;
	apThis->pVtable68 = DAT_142f18750;
	apThis->pVtable70 = DAT_142f18760;
	apThis->pVtable78 = DAT_142f18778;
	apThis->pVtable80 = DAT_142f18790;
	apThis->pVtable88 = DAT_142f187a8;
	return apThis;
}
}   // namespace f4m_14240f740

// @f4 0x14240f7b0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:58
namespace f4m_14240f7c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEventEx_ctor_3();
};
// Base class constructor.
void fl_events_Event_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEventEx_ctor_3()
{
    fl_events_Event_ctor_2(this);
    vftable = DAT_142f18560;
    return this;
}
}   // namespace f4m_14240f7c0

// @f4 0x14240f7e0
// Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx::IMEEventEx   as3_obj_gfx_imeeventex.cpp:38
namespace f4m_14240f7f0 {
extern "C" void fl_events_Event_ctor_3(void* self);
extern "C" void* DAT_142f184a0;

struct Obj_14240f7f0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

extern "C" void* fl_gfx_IMEEventEx_ctor_4(Obj_14240f7f0* self)
{
    fl_events_Event_ctor_3(self);
    self->vtable = &DAT_142f184a0;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    uint8_t* r = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x208)) + 0x40;
    self->unk60 = r;
    ++*reinterpret_cast<uint32_t*>(r + 0x18);
    return self;
}
}   // namespace f4m_14240f7f0

// @f4 0x14240f830
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::IMEEx   as3_obj_gfx_imeex.cpp:287
namespace f4m_14240f840 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18940[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEx_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEx_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f18940;
    return this;
}
}   // namespace f4m_14240f840

// @f4 0x14240f860
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::IMEEx   as3_obj_gfx_imeex.cpp:38
namespace f4m_14240f870 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f189a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_IMEEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_IMEEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f189a0;
    return this;
}
}   // namespace f4m_14240f870

// @f4 0x14240f890
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::InteractiveObjectEx   as3_obj_gfx_interactiveobjectex.cpp:124
namespace f4m_14240f8a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f175e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_InteractiveObjectEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_InteractiveObjectEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f175e0;
    return this;
}
}   // namespace f4m_14240f8a0

// @f4 0x14240f8c0
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::InteractiveObjectEx   as3_obj_gfx_interactiveobjectex.cpp:36
namespace f4m_14240f8d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17640[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_InteractiveObjectEx_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_InteractiveObjectEx_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f17640;
    return this;
}
}   // namespace f4m_14240f8d0

// @f4 0x14240f8f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:95
namespace f4m_14240f900 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_KeyboardEventEx_ctor();
};
// Base class constructor.
void fl_events_KeyboardEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_KeyboardEventEx_ctor()
{
    fl_events_KeyboardEvent_ctor(this);
    vftable = DAT_142f17c90;
    return this;
}
}   // namespace f4m_14240f900

// @f4 0x14240f920
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:73
namespace f4m_14240f930 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17c10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_KeyboardEventEx_ctor_2();
};
// Base class constructor.
void fl_events_KeyboardEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_KeyboardEventEx_ctor_2()
{
    fl_events_KeyboardEvent_ctor_2(this);
    vftable = DAT_142f17c10;
    return this;
}
}   // namespace f4m_14240f930

// @f4 0x14240f950
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::KeyboardEventEx   as3_obj_gfx_keyboardeventex.cpp:39
namespace f4m_14240f960 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned int uiValue;
};
extern void* DAT_142f17b50[];
void fl_events_KeyboardEvent_ctor_3(Object* apThis);

Object* fl_gfx_KeyboardEventEx_ctor_3(Object* apThis)
{
	fl_events_KeyboardEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f17b50;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240f960

// @f4 0x14240f980
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:102
namespace f4m_14240f990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17380[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseCursorEvent_ctor();
};
// Base class constructor.
void fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseCursorEvent_ctor()
{
    fl_events_Event_ctor(this);
    vftable = DAT_142f17380;
    return this;
}
}   // namespace f4m_14240f990

// @f4 0x14240f9b0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:83
namespace f4m_14240f9c0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* DAT_142f173e0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eaf158[];

Object* fl_gfx_MouseCursorEvent_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f173e0;
	apThis->pVtable50 = DAT_142eaf158;
	return apThis;
}
}   // namespace f4m_14240f9c0

// @f4 0x14240f9e0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:62
namespace f4m_14240f9f0 {
// Base-object initialiser for this record.
void fl_events_Event_ctor_2(void* self);

// Static description object this record points at.
extern uint8_t DAT_142f17300;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* fl_gfx_MouseCursorEvent_ctor_3(DescribedObject* self)
{
    fl_events_Event_ctor_2(self);
    self->unk00 = &DAT_142f17300;
    return self;
}
}   // namespace f4m_14240f9f0

// @f4 0x14240fa10
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent::MouseCursorEvent   as3_obj_gfx_mousecursorevent.cpp:39
namespace f4m_14240fa20 {
extern "C" void fl_events_Event_ctor_3(void* self);
extern "C" void* DAT_142f17240;

struct Cls_14240fa20 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    uint8_t unk30[0x2c];
    uint8_t flags5c;
    uint8_t unk5d[3];
    void* ptr60;
    uint32_t unk68;
};

extern "C" Cls_14240fa20* fl_gfx_MouseCursorEvent_ctor_4(Cls_14240fa20* self)
{
    fl_events_Event_ctor_3(self);
    self->vtable = &DAT_142f17240;
    void* p = self->ptr28;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    uint8_t* s = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x208)) + 0x40;
    self->ptr60 = s;
    ++*reinterpret_cast<uint32_t*>(s + 0x18);
    self->flags5c = (self->flags5c & 0xFE) | 2;
    self->unk68 = 0;
    return self;
}
}   // namespace f4m_14240fa20

// @f4 0x14240fa70
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:127
namespace f4m_14240fa80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseEventEx_ctor();
};
// Base class constructor.
void fl_events_MouseEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseEventEx_ctor()
{
    fl_events_MouseEvent_ctor(this);
    vftable = DAT_142f17a20;
    return this;
}
}   // namespace f4m_14240fa80

// @f4 0x14240faa0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:106
namespace f4m_14240fab0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};
extern void* DAT_142f17a80[];
void AS3_Class_ctor(Object* apThis);

Object* fl_gfx_MouseEventEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f17a80;
	apThis->u50 = 0;
	apThis->u54 = 1;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace f4m_14240fab0

// @f4 0x14240fae0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:83
namespace f4m_14240faf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f179a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_MouseEventEx_ctor_3();
};
// Base class constructor.
void fl_events_MouseEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_MouseEventEx_ctor_3()
{
    fl_events_MouseEvent_ctor_2(this);
    vftable = DAT_142f179a0;
    return this;
}
}   // namespace f4m_14240faf0

// @f4 0x14240fb10
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::MouseEventEx   as3_obj_gfx_mouseeventex.cpp:41
namespace f4m_14240fb20 {
struct Object
{
	void** pVtable;
	char pad08[0x80];
	unsigned __int64 u88;
	unsigned int u90;
};
extern void* DAT_142f178e0[];
void fl_events_MouseEvent_ctor_3(Object* apThis);

Object* fl_gfx_MouseEventEx_ctor_4(Object* apThis)
{
	fl_events_MouseEvent_ctor_3(apThis);
	apThis->pVtable = DAT_142f178e0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_14240fb20

// @f4 0x14240fb40
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::SystemEx   as3_obj_gfx_systemex.cpp:188
namespace f4m_14240fb50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16e60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_SystemEx_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_SystemEx_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f16e60;
    return this;
}
}   // namespace f4m_14240fb50

// @f4 0x14240fb70
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::SystemEx   as3_obj_gfx_systemex.cpp:41
namespace f4m_14240fb80 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};
extern void* DAT_142f16ec0[];
void AS3_Class_ctor(Object* apThis);

Object* fl_gfx_SystemEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f16ec0;
	apThis->u50 = 1;
	apThis->u54 = 2;
	apThis->u58 = 4;
	apThis->u5c = 8;
	return apThis;
}
}   // namespace f4m_14240fb80

// @f4 0x14240fbb0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:117
namespace f4m_14240fbc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18370[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextEventEx_ctor();
};
// Base class constructor.
void fl_events_TextEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextEventEx_ctor()
{
    fl_events_TextEvent_ctor(this);
    vftable = DAT_142f18370;
    return this;
}
}   // namespace f4m_14240fbc0

// @f4 0x14240fbe0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:97
namespace f4m_14240fbf0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f183d0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eb3558[];
extern void* DAT_142eb3568[];

Object* fl_gfx_TextEventEx_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f183d0;
	apThis->pVtable50 = DAT_142eb3558;
	apThis->pVtable58 = DAT_142eb3568;
	return apThis;
}
}   // namespace f4m_14240fbf0

// @f4 0x14240fc20
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:75
namespace f4m_14240fc30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f182f0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextEventEx_ctor_3();
};
// Base class constructor.
void fl_events_TextEvent_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextEventEx_ctor_3()
{
    fl_events_TextEvent_ctor_2(this);
    vftable = DAT_142f182f0;
    return this;
}
}   // namespace f4m_14240fc30

// @f4 0x14240fc50
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::TextEventEx   as3_obj_gfx_texteventex.cpp:40
namespace f4m_14240fc60 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};
extern "C" void* DAT_142f18230;
void fl_events_TextEvent_ctor_3(void* entry);
struct EntryObject {
    void* vtable;
    unsigned char reserved[0x60];
    PairOfUInt32 lock;
};
EntryObject* fl_gfx_TextEventEx_ctor_4(EntryObject* self) {
    fl_events_TextEvent_ctor_3(self);
    self->vtable = &DAT_142f18230;
    self->lock.first = 0;
    self->lock.second = 0;
    return self;
}
}   // namespace f4m_14240fc60

// @f4 0x14240fc80
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::TextFieldEx   as3_obj_gfx_textfieldex.cpp:697
namespace f4m_14240fc90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_gfx_TextFieldEx_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_gfx_TextFieldEx_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f17710;
    return this;
}
}   // namespace f4m_14240fc90

// @f4 0x14240fcb0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::TextFieldEx   as3_obj_gfx_textfieldex.cpp:50
namespace f4m_14240fcc0 {
struct LabelStyleBase {
    void* vtable;
    char pad[0x48];
};

struct LabelStyle : LabelStyleBase {
    const char* vAlign0;
    const char* unitA0;
    const char* hAlign0;
    const char* vAlign1;
    const char* autoSize0;
    const char* fitMode;
    void* handler;
    const char* autoSize1;
    const char* unitA1;
    const char* hAlign1;
    const char* vAlign2;
};

extern void AS3_Class_ctor(LabelStyle* self);
extern char DAT_142f17770[];
extern char DAT_142f17840[];
extern char DAT_142d19ca4[];

LabelStyle* fl_gfx_TextFieldEx_ctor(LabelStyle* self)
{
    AS3_Class_ctor(self);
    self->vtable = DAT_142f17770;
    self->vAlign0 = "none";
    self->unitA0 = DAT_142d19ca4;
    self->hAlign0 = "center";
    self->vAlign1 = "bottom";
    self->autoSize0 = "none";
    self->fitMode = "shrink";
    self->handler = DAT_142f17840;
    self->autoSize1 = "none";
    self->unitA1 = DAT_142d19ca4;
    self->hAlign1 = "center";
    self->vAlign2 = "bottom";
    return self;
}
}   // namespace f4m_14240fcc0

// @f4 0x14240fd70
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>,Scaleform::AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>,2>,Scaleform::ArrayDefaultPolicy>::~   sf_array.h:94
namespace f4m_14240fd80 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_14240fd80 {
    void** data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataBase_dtor(Cls_14240fd80* self)
{
    uint64_t rdi = self->count;
    void** rbx = self->data + (rdi - 1);
    if (rdi != 0) {
        do {
            void* rcx = *rbx;
            if (rcx != nullptr) {
                if (reinterpret_cast<uintptr_t>(rcx) & 1) {
                    *rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rcx) - 1);
                } else {
                    uint32_t eax = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
                    if ((eax & 0x3fffff) != 0) {
                        eax -= 1;
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20) = eax;
                        AS3_RefCountBaseGC_ReleaseInternal(rcx);
                    }
                }
            }
            rbx -= 1;
            --rdi;
        } while (rdi != 0);
    }
    void* rdx = self->data;
    if (rdx != nullptr) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** rax = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(rax[0xc])(rcx, rdx);
    }
}
}   // namespace f4m_14240fd80

// @f4 0x14240fea0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~DefArgs3<Scaleform::GFx::AS3::Instances::fl_disp
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void GFx_ASStringNode_ReleaseNode(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void AS3_DefArgs3_dtor();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to GFx_ASStringNode_ReleaseNode.
void CountedPair_14240feb0::AS3_DefArgs3_dtor()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace f4m_14240feb0

// @f4 0x14240ff60
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx   as3_marshalling.h:2156
namespace f4m_14240ff70 {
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
}   // namespace f4m_14240ff70

// @f4 0x142410020
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,unsigned long>::~UnboxArgV1<unsigned long,unsigned long>
namespace f4m_142410030 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
        value.SetUInt32(r);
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
UnboxArgV1<unsigned long, unsigned long>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410030

// @f4 0x142410060
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410070 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_display {
class DisplayObject;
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
        value.SetUInt32(r);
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
UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410070

// @f4 0x1424100a0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject
namespace f4m_1424100b0 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_display {
class InteractiveObject;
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
        value.SetUInt32(r);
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
UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100b0

// @f4 0x1424100e0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424100f0 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_text {
class TextField;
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
        value.SetUInt32(r);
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
UnboxArgV1<unsigned long, Instances::fl_text::TextField*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100f0

// @f4 0x142410120
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410130 {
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
namespace fl_display {
class DisplayObject;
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
UnboxArgV1<double, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410130

// @f4 0x142410160
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_d
namespace f4m_142410170 {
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
}   // namespace f4m_142410170

// @f4 0x142410200
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,bool>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_dis
namespace f4m_142410210 {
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
}   // namespace f4m_142410210

// @f4 0x1424102a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef
namespace f4m_1424102b0 {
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
void AS3_Value_AssignUnsafe_2(uint64_t arg1, RefCounted* refObject);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* refObject);

void AS3_UnboxArgV1_dtor_3(TargetObject* target) {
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
        AS3_Value_AssignUnsafe_2(arg1, refObject);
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
}   // namespace f4m_1424102b0

// @f4 0x142410350
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,unsigned long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Inst
namespace f4m_142410360 {
struct Resource_142410360
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void AS3_RefCountBaseGC_ReleaseInternal(Resource_142410360* resource) throw(); // notifies a released reference

// A counted reference held for the duration of a call.
struct ResourceRef_142410360
{
    ResourceRef_142410360(Resource_142410360* resource) : resource(resource)
    {
        if (resource)
        {
            resource->refCount = (resource->refCount + 1) & 0x8FBFFFFF;
        }
    }
    ~ResourceRef_142410360()
    {
        if (resource && !(reinterpret_cast<uintptr_t>(resource) & 1))
        {
            uint32_t count = resource->refCount;
            if (count & 0x3FFFFF)
            {
                resource->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(resource);
            }
        }
    }

    Resource_142410360* resource;
};

struct Target_142410360;

void AS3_Value_AssignUnsafe_2(Target_142410360* target, Resource_142410360* resource) throw(); // hands the resource over

struct Settings_142410360
{
    uint8_t unk00[0xA8];
    bool    disabled; // 0xA8
};

struct Binding_142410360
{
    void AS3_UnboxArgV1_dtor_4();

    Settings_142410360* settings; // 0x00
    Target_142410360*   target;   // 0x08
    // 0x10: a resource pointer, or a tagged value when the low bit is set
    Resource_142410360* resource;
};

// Hands the resource to the target unless disabled, then lets go of it.
void Binding_142410360::AS3_UnboxArgV1_dtor_4()
{
    if (!settings->disabled)
    {
        Target_142410360* t = target;
        ResourceRef_142410360 held(resource);
        AS3_Value_AssignUnsafe_2(t, held.resource);
    }
    Resource_142410360* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_142410360*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(r);
            }
        }
    }
}
}   // namespace f4m_142410360

// @f4 0x1424103f0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,unsigned long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_d
namespace f4m_142410400 {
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
}   // namespace f4m_142410400

// @f4 0x142410490
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_display::
namespace f4m_1424104a0 {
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
}   // namespace f4m_1424104a0

// @f4 0x1424104d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_text::TextField
namespace f4m_1424104e0 {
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

void AS3_UnboxArgV1_dtor_7(Object* object)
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
}   // namespace f4m_1424104e0

// @f4 0x142410510
// Scaleform::GFx::AS3::UnboxArgV1<bool,unsigned long>::~UnboxArgV1<bool,unsigned long>
namespace f4m_142410520 {
struct Payload_142410520
{
    explicit Payload_142410520(uint8_t v) { value = v; }
    uint8_t value;
    uint8_t rest[15];
};

struct Target_142410520
{
    uint32_t flags;             // 0x00
    char pad04[0x0c];
    Payload_142410520 payload;  // 0x10
};

struct Owner_142410520
{
    char pad00[0xa8];
    bool disabled;              // 0xa8
};

struct Functor_142410520
{
    void AS3_UnboxArgV1_dtor_8() const;

    Owner_142410520* owner;     // 0x00
    Target_142410520* target;   // 0x08
    uint8_t value;              // 0x10
};

void Functor_142410520::AS3_UnboxArgV1_dtor_8() const
{
    if (!owner->disabled)
    {
        Target_142410520* t = target;
        uint8_t v = value;
        uint32_t f = t->flags;
        t->flags = (f & ~0x1eu) | 1;
        Payload_142410520 data(v);
        t->payload = data;
    }
}
}   // namespace f4m_142410520

// @f4 0x142410550
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>
namespace f4m_142410560 {
struct MovieState
{
    uint8_t state[0xa8];
    bool callbackSuppressed;
};

union ValuePayload
{
    bool boolean;
    uint64_t words[2];

    explicit ValuePayload(bool value) : boolean(value) {}
};

struct MovieValue
{
    uint32_t type;
    void* objectInterface;
    ValuePayload payload;

};

inline void SetBoolean(bool value, MovieValue* result)
{
    result->type = (result->type & ~0x1fu) | 1u;
    result->payload = ValuePayload(value);
}

struct CallbackContext
{
    const MovieState* movie;
    MovieValue* result;
    bool value;
};

void AS3_UnboxArgV1_dtor_9(const CallbackContext* context)
{
    if (!context->movie->callbackSuppressed)
    {
        SetBoolean(context->value, context->result);
    }
}
}   // namespace f4m_142410560

// @f4 0x142410590
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424105a0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1424105a0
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
    ValuePayload_1424105a0 payload;
};

struct SetBoolContext_1424105a0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1424105a0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_10(SetBoolContext_1424105a0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1424105a0

// @f4 0x1424106f0
// Scaleform::GFx::AS3::UnboxArgV2<bool,unsigned long,unsigned long>::~UnboxArgV2<bool,unsigned long,unsigned long>
namespace f4m_142410700 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_142410700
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
    ValuePayload_142410700 payload;
};

struct SetBoolContext_142410700
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_142410700 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor(SetBoolContext_142410700* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_142410700

// @f4 0x142410730
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV3<S
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void GFx_ASStringNode_ReleaseNode(Counted_142410740* obj);

void AS3_UnboxArgV3_dtor(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace f4m_142410740

// @f4 0x1424107f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::~DisplayObjectEx
namespace f4m_142410800 {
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
void fl_gfx_DisplayObjectEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410800

// @f4 0x142410860
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::~Extensions
namespace f4m_142410870 {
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
void fl_gfx_Extensions_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410870

// @f4 0x1424108d0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::~FocusEventEx
namespace f4m_1424108e0 {
// Shared node whose low 22 bits of flags count references.
struct SharedNode
{
    uint8_t headerData[0x20];
    uint32_t flags;  // 0x20
};

// Owner of a tagged reference: an odd value is an inline count, an even one points at a SharedNode.
struct TaggedOwner
{
    uint8_t headerData[0xc8];
    uintptr_t reference;  // 0xc8
};

void AS3_RefCountBaseGC_ReleaseInternal(SharedNode* node);
void AS3_Traits_dtor(TaggedOwner* owner);

// Drops one reference (inline count or shared node), then finishes the release of the owner.
void fl_gfx_FocusEventEx_dtor(TaggedOwner* owner)
{
    uintptr_t reference = owner->reference;
    if (reference)
    {
        if (reference & 1)
        {
            owner->reference = reference - 1;
        }
        else
        {
            SharedNode* node = reinterpret_cast<SharedNode*>(reference);
            if (node->flags & 0x3fffff)
            {
                --node->flags;
                AS3_RefCountBaseGC_ReleaseInternal(node);
            }
        }
    }
    AS3_Traits_dtor(owner);
}
}   // namespace f4m_1424108e0

// @f4 0x142410940
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::~FocusEventEx
namespace f4m_142410950 {
uint64_t fl_events_Event_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_FocusEventEx_dtor_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value1 - 0x1;
            return fl_events_Event_dtor(arg1);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            return fl_events_Event_dtor(arg1);
        }
        return fl_events_Event_dtor(arg1);
    }
    return fl_events_Event_dtor(arg1);
}
}   // namespace f4m_142410950

// @f4 0x142410990
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::~FocusManager
namespace f4m_1424109a0 {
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
void fl_gfx_FocusManager_dtor(HandleOwner* object) {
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
}   // namespace f4m_1424109a0

// @f4 0x142410a00
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::~GamePad
namespace f4m_142410a10 {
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
void fl_gfx_GamePad_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410a10

// @f4 0x142410a60
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::~GamePad
namespace f4m_142410a70 {
struct ScriptValue {
    uint32_t flags;
    void* weakReference;
    uint64_t payload;
    uint64_t extra;
};

struct ScriptObject;
extern void AS3_Class_dtor(ScriptObject*);
extern void AS3_Value_ReleaseWeakRef(ScriptValue*);
extern void AS3_Value_ReleaseInternal(ScriptValue*);

inline void ReleaseValue(ScriptValue& value)
{
    const uint32_t flags = value.flags;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if ((static_cast<uint8_t>(flags >> 9) & 1) ? true : false)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }
}

static inline ScriptValue& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(object) + 0x50 + index * sizeof(ScriptValue));
}
void fl_gfx_GamePad_dtor_2(ScriptObject* object)
{

    ReleaseValue(Property(object, 28));
    ReleaseValue(Property(object, 27));
    ReleaseValue(Property(object, 26));
    ReleaseValue(Property(object, 25));
    ReleaseValue(Property(object, 24));
    ReleaseValue(Property(object, 23));
    ReleaseValue(Property(object, 22));
    ReleaseValue(Property(object, 21));
    ReleaseValue(Property(object, 20));
    ReleaseValue(Property(object, 19));
    ReleaseValue(Property(object, 18));
    ReleaseValue(Property(object, 17));
    ReleaseValue(Property(object, 16));
    ReleaseValue(Property(object, 15));
    ReleaseValue(Property(object, 14));
    ReleaseValue(Property(object, 13));
    ReleaseValue(Property(object, 12));
    ReleaseValue(Property(object, 11));
    ReleaseValue(Property(object, 10));
    ReleaseValue(Property(object, 9));
    ReleaseValue(Property(object, 8));
    ReleaseValue(Property(object, 7));
    ReleaseValue(Property(object, 6));
    ReleaseValue(Property(object, 5));
    ReleaseValue(Property(object, 4));
    ReleaseValue(Property(object, 3));
    ReleaseValue(Property(object, 2));
    ReleaseValue(Property(object, 1));
    ReleaseValue(Property(object, 0));
    AS3_Class_dtor(object);
}
}   // namespace f4m_142410a70

// @f4 0x142410ed0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::~GamePadAnalogEvent
namespace f4m_142410ee0 {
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
void fl_gfx_GamePadAnalogEvent_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410ee0

// @f4 0x142410f60
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::~IMECandidateListStyle
namespace f4m_142410f70 {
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
void fl_gfx_IMECandidateListStyle_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410f70

// @f4 0x142410fe0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::~IMEEventEx
namespace f4m_142410ff0 {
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
void fl_gfx_IMEEventEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_142410ff0

// @f4 0x142411060
// Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx::~IMEEventEx
namespace f4m_142411070 {
struct Shared18_142411070 { char pad[0x18]; int refCount; };
struct Holder60_142411070 { char pad[0x60]; Shared18_142411070* shared; };
void GFx_ASStringNode_ReleaseNode(Shared18_142411070* p); void fl_events_Event_dtor(Holder60_142411070* h);
void ReleaseSharedAndDestroy_142411070(Holder60_142411070* h) { Shared18_142411070* s = h->shared; if (--s->refCount == 0) GFx_ASStringNode_ReleaseNode(s); fl_events_Event_dtor(h); }
}   // namespace f4m_142411070

// @f4 0x142411090
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::~IMEEx
namespace f4m_1424110a0 {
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
void fl_gfx_IMEEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_1424110a0

// @f4 0x142411100
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::~InteractiveObjectEx
namespace f4m_142411110 {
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
void fl_gfx_InteractiveObjectEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_142411110

// @f4 0x142411170
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::~KeyboardEventEx
namespace f4m_142411180 {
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
void fl_gfx_KeyboardEventEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_142411180

// @f4 0x1424111f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::~MouseCursorEvent
namespace f4m_142411200 {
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
void fl_gfx_MouseCursorEvent_dtor(HandleOwner* object) {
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
}   // namespace f4m_142411200

// @f4 0x142411270
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent::~MouseCursorEvent
namespace f4m_142411280 {
struct Shared18_142411280 { char pad[0x18]; int refCount; };
struct Holder60_142411280 { char pad[0x60]; Shared18_142411280* shared; };
void GFx_ASStringNode_ReleaseNode(Shared18_142411280* p); void fl_events_Event_dtor(Holder60_142411280* h);
void ReleaseSharedAndDestroy_142411280(Holder60_142411280* h) { Shared18_142411280* s = h->shared; if (--s->refCount == 0) GFx_ASStringNode_ReleaseNode(s); fl_events_Event_dtor(h); }
}   // namespace f4m_142411280

// @f4 0x1424112a0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::~MouseEventEx
namespace f4m_1424112b0 {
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
void fl_gfx_MouseEventEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_1424112b0

// @f4 0x142411320
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::~MouseEventEx
namespace f4m_142411330 {
uint64_t fl_events_Event_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_MouseEventEx_dtor_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value1 - 0x1;
            return fl_events_Event_dtor(arg1);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            return fl_events_Event_dtor(arg1);
        }
        return fl_events_Event_dtor(arg1);
    }
    return fl_events_Event_dtor(arg1);
}
}   // namespace f4m_142411330

// @f4 0x142411370
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::~SystemEx
namespace f4m_142411380 {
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
void fl_gfx_SystemEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_142411380

// @f4 0x1424113e0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::~TextEventEx
namespace f4m_1424113f0 {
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
void fl_gfx_TextEventEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_1424113f0

// @f4 0x142411460
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::~TextEventEx
namespace f4m_142411470 {
struct Shared18_142411470 { char pad[0x18]; int refCount; };
struct Holder60_142411470 { char pad[0x60]; Shared18_142411470* shared; };
void GFx_ASStringNode_ReleaseNode(Shared18_142411470* p); void fl_events_Event_dtor(Holder60_142411470* h);
void ReleaseSharedAndDestroy_142411470(Holder60_142411470* h) { Shared18_142411470* s = h->shared; if (--s->refCount == 0) GFx_ASStringNode_ReleaseNode(s); fl_events_Event_dtor(h); }
}   // namespace f4m_142411470

// @f4 0x142411490
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::~TextFieldEx
namespace f4m_1424114a0 {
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
void fl_gfx_TextFieldEx_dtor(HandleOwner* object) {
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
}   // namespace f4m_1424114a0

// @f4 0x142411500
// Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::operator=   sf_refcount.h:704
namespace f4m_142411510 {
struct MemoryManagerVtbl_142411510;

struct MemoryManager_142411510
{
    MemoryManagerVtbl_142411510* vtbl;
};

struct MemoryManagerVtbl_142411510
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
    void (*unk60)(MemoryManager_142411510* self, void* block);
};

struct RefCountedBlock_142411510
{
    int32_t refCount;
};

extern MemoryManager_142411510* Scaleform_Memory_pGlobalHeap;

RefCountedBlock_142411510* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(RefCountedBlock_142411510* block);

void Scaleform_WeakPtr_op_assign(RefCountedBlock_142411510** target, RefCountedBlock_142411510** source)
{
    RefCountedBlock_142411510* incoming = *source;

    if (incoming != 0)
    {
        RefCountedBlock_142411510* result = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(incoming);

        RefCountedBlock_142411510* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = result;
    }
    else
    {
        RefCountedBlock_142411510* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = 0;
    }
}
}   // namespace f4m_142411510

// @f4 0x142411590
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx::`scalar deleting destructor'
namespace f4m_1424115a0 {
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
Object* fl_gfx_DisplayObjectEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424115a0

// @f4 0x142411600
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::`scalar deleting destructor'
namespace f4m_142411610 {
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

void* fl_gfx_DisplayObjectEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411610

// @f4 0x142411640
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions::`scalar deleting destructor'
namespace f4m_142411650 {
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
Object* fl_gfx_Extensions_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411650

// @f4 0x1424116b0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::`scalar deleting destructor'
namespace f4m_1424116c0 {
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

void* fl_gfx_Extensions_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424116c0

// @f4 0x1424116f0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_142411700 {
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
Object* fl_gfx_FocusEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411700

// @f4 0x142411760
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_142411770 {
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
void* Owner_Destroy_142411770(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411770

// @f4 0x1424117a0
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::`scalar deleting destructor'
namespace f4m_1424117b0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject1424117b0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject1424117b0* object);

// The allocator; slot 12 frees an object.
struct Allocator1424117b0 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator1424117b0* Scaleform_Memory_pGlobalHeap;

struct Object1424117b0 {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object1424117b0* fl_gfx_FocusEventEx_scalar_deleting_destructor_2(uint32_t flags);
};
// Base class destructor.
void fl_events_Event_dtor(Object1424117b0* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object1424117b0* Object1424117b0::fl_gfx_FocusEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject1424117b0* object = reinterpret_cast<GcObject1424117b0*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1424117b0

// @f4 0x142411810
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::FocusManager::`scalar deleting destructor'
namespace f4m_142411820 {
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
Object* fl_gfx_FocusManager_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411820

// @f4 0x142411880
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::`scalar deleting destructor'
namespace f4m_142411890 {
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

void* fl_gfx_FocusManager_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411890

// @f4 0x1424118c0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePad::`scalar deleting destructor'
namespace f4m_1424118d0 {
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
Object* fl_gfx_GamePad_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424118d0

// @f4 0x142411930
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::`scalar deleting destructor'
namespace f4m_142411940 {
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
void fl_gfx_GamePad_dtor_2(void* apThis);

void* fl_gfx_GamePad_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_gfx_GamePad_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411940

// @f4 0x142411970
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411980 {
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
Object* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411980

// @f4 0x1424119e0
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_1424119f0 {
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

void* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424119f0

// @f4 0x142411a20
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411a30 {
struct ManagedObject;

struct StorageAllocator
{
    typedef void (*ReleaseStorage)(StorageAllocator* allocator, void* storage);

    const void* const* operations;

    void Free(void* storage)
    {
        const size_t freeSlot = 12;
        reinterpret_cast<ReleaseStorage>(operations[freeSlot])(this, storage);
    }
};

extern StorageAllocator* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(ManagedObject* object);

ManagedObject* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_3(ManagedObject* object, uint32_t flags)
{
    InstanceTraits_CTraits_dtor(object);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace f4m_142411a30

// @f4 0x142411a60
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::`scalar deleting destructor'
namespace f4m_142411a70 {
struct FUN_142411a70_Heap {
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

struct FUN_142411a70_Object;

void fl_events_Event_dtor(FUN_142411a70_Object* object);

extern FUN_142411a70_Heap* Scaleform_Memory_pGlobalHeap;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
FUN_142411a70_Object* fl_gfx_GamePadAnalogEvent_scalar_deleting_destructor_4(FUN_142411a70_Object* object, uint32_t flags)
{
    fl_events_Event_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_142411a70

// @f4 0x142411aa0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMECandidateListStyle::`scalar deleting destructor'
namespace f4m_142411ab0 {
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
Object* fl_gfx_IMECandidateListStyle_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411ab0

// @f4 0x142411b10
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::`scalar deleting destructor'
namespace f4m_142411b20 {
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
void* Owner_Destroy_142411b20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411b20

// @f4 0x142411b50
// Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle::`scalar deleting destructor'
namespace f4m_142411b60 {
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

void* fl_gfx_IMECandidateListStyle_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411b60

// @f4 0x142411b90
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411ba0 {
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
Object* fl_gfx_IMEEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411ba0

// @f4 0x142411c00
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411c10 {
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

void* fl_gfx_IMEEventEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411c10

// @f4 0x142411c40
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411c50 {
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
void* Owner_Destroy_142411c50(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411c50

// @f4 0x142411c80
// Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx::`scalar deleting destructor'
namespace f4m_142411c90 {
// fl_gfx_IMEEventEx_scalar_deleting_destructor_3: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void fl_events_Event_dtor(StringHolder* object);

void* fl_gfx_IMEEventEx_scalar_deleting_destructor_3(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
    fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411c90

// @f4 0x142411cd0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::IMEEx::`scalar deleting destructor'
namespace f4m_142411ce0 {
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
Object* fl_gfx_IMEEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411ce0

// @f4 0x142411d40
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::`scalar deleting destructor'
namespace f4m_142411d50 {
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

void* fl_gfx_IMEEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411d50

// @f4 0x142411d80
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx::`scalar deleting destructor'
namespace f4m_142411d90 {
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
Object* fl_gfx_InteractiveObjectEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411d90

// @f4 0x142411df0
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::`scalar deleting destructor'
namespace f4m_142411e00 {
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

void* fl_gfx_InteractiveObjectEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411e00

// @f4 0x142411e30
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411e40 {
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
Object* fl_gfx_KeyboardEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411e40

// @f4 0x142411ea0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411eb0 {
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
void* Owner_Destroy_142411eb0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411eb0

// @f4 0x142411ee0
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::`scalar deleting destructor'
namespace f4m_142411ef0 {
// Memory allocator interface; only the free entry (slot 12) is used here.
struct MemoryAllocator
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Free(void* memory);
};

extern MemoryAllocator* Scaleform_Memory_pGlobalHeap;

struct AllocatedObject;

void fl_events_Event_dtor(AllocatedObject* object);

struct AllocatedObject
{
    AllocatedObject* fl_gfx_KeyboardEventEx_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: destroys the object and returns its memory to the allocator when asked to.
AllocatedObject* AllocatedObject::fl_gfx_KeyboardEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    fl_events_Event_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_142411ef0

// @f4 0x142411f20
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411f30 {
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
Object* fl_gfx_MouseCursorEvent_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142411f30

// @f4 0x142411f90
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411fa0 {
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

void* fl_gfx_MouseCursorEvent_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142411fa0

// @f4 0x142411fd0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142411fe0 {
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
void* Owner_Destroy_142411fe0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142411fe0

// @f4 0x142412010
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent::`scalar deleting destructor'
namespace f4m_142412020 {
// fl_gfx_MouseCursorEvent_scalar_deleting_destructor_3: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void fl_events_Event_dtor(StringHolder* object);

void* fl_gfx_MouseCursorEvent_scalar_deleting_destructor_3(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
    fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412020

// @f4 0x142412060
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412070 {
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
Object* fl_gfx_MouseEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142412070

// @f4 0x1424120d0
// Scaleform::GFx::AS3::Classes::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_1424120e0 {
// Heap interface with the release entry at slot 12.
struct Allocator
{
    virtual ~Allocator();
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
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

// Object kept on the shared allocator.
struct AllocatedObject
{
    AllocatedObject* fl_gfx_MouseEventEx_scalar_deleting_destructor_2(uint32_t flags);
};

void AS3_Class_dtor(AllocatedObject* object);

// Deleting destructor: runs the destructor and returns the memory to the allocator when asked to.
AllocatedObject* AllocatedObject::fl_gfx_MouseEventEx_scalar_deleting_destructor_2(uint32_t flags)
{
    AS3_Class_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1424120e0

// @f4 0x142412110
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412120 {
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
void* Owner_Destroy_142412120(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412120

// @f4 0x142412150
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::`scalar deleting destructor'
namespace f4m_142412160 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142412160 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject142412160* object);

// The allocator; slot 12 frees an object.
struct Allocator142412160 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator142412160* Scaleform_Memory_pGlobalHeap;

struct Object142412160 {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object142412160* fl_gfx_MouseEventEx_scalar_deleting_destructor_3(uint32_t flags);
};
// Base class destructor.
void fl_events_Event_dtor(Object142412160* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object142412160* Object142412160::fl_gfx_MouseEventEx_scalar_deleting_destructor_3(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject142412160* object = reinterpret_cast<GcObject142412160*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_142412160

// @f4 0x1424121c0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::SystemEx::`scalar deleting destructor'
namespace f4m_1424121d0 {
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
Object* fl_gfx_SystemEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424121d0

// @f4 0x142412230
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::`scalar deleting destructor'
namespace f4m_142412240 {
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

void* fl_gfx_SystemEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412240

// @f4 0x142412270
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412280 {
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
Object* fl_gfx_TextEventEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142412280

// @f4 0x1424122e0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_1424122f0 {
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

void* fl_gfx_TextEventEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424122f0

// @f4 0x142412320
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412330 {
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
void* Owner_Destroy_142412330(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412330

// @f4 0x142412360
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::`scalar deleting destructor'
namespace f4m_142412370 {
// fl_gfx_TextEventEx_scalar_deleting_destructor_3: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void fl_events_Event_dtor(StringHolder* object);

void* fl_gfx_TextEventEx_scalar_deleting_destructor_3(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
    fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142412370

// @f4 0x1424123b0
// Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx::`scalar deleting destructor'
namespace f4m_1424123c0 {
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
Object* fl_gfx_TextFieldEx_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424123c0

// @f4 0x142412420
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::`scalar deleting destructor'
namespace f4m_142412430 {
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

void* fl_gfx_TextFieldEx_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412430

// @f4 0x142412460
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::AS3Constructor   as3_obj_gfx_gamepadanalogevent.cpp:175
namespace f4m_142412470 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct GamePadAnalogEvent;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    unsigned char mc0; // +0xc0
};

struct GamePadAnalogEvent
{
    void AS3Constructor(int argc, Object* argv);
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    double m68; // +0x68
    double m70; // +0x70
};

void* AS3_Value_Convert2Number(void*, void*, void*);
void* AS3_Value_Convert2UInt32(void*, void*, void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);

// src: PC_PDB_2019 0x142412470
void GamePadAnalogEvent::AS3Constructor(int argc, Object* argv)
{
    int tmp;
    int tmp2;
    fl_events_Event_AS3Constructor(this, argc, argv);
    if ((unsigned int)argc >= 4)
    {
        AS3_Value_Convert2UInt32(&argv->m60, &tmp2, &tmp);
        this->m60 = tmp;
    }
    if ((unsigned int)argc >= 5)
    {
        AS3_Value_Convert2UInt32(&argv->m80, &tmp2, &tmp);
        this->m64 = tmp;
    }
    if ((unsigned int)argc >= 6)
    {
        AS3_Value_Convert2Number(&argv->ma0, &tmp2, &tmp);
        this->m68 = (*(double*)&tmp);
    }
    if ((unsigned int)argc >= 7)
    {
        AS3_Value_Convert2Number(&argv->mc0, &tmp2, &tmp);
        this->m70 = (*(double*)&tmp);
    }
}
}   // namespace f4m_142412470

// @f4 0x142412540
// Scaleform::GFx::TextField::AppendHtml   gfx_textfield.h:369
namespace f4m_142412550 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
};

unsigned __int64 Text_DocView_AppendHtml(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void GFx_TextField_AppendHtml(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = Text_DocView_AppendHtml(apThis->ue0, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = r0;
	apThis->ufc = apThis->ufc | 0x10000;
}
}   // namespace f4m_142412550

// @f4 0x142412570
// Scaleform::GFx::TextField::ClearImageSubstitutor   gfx_textfield.h:381
namespace f4m_142412580 {
uint64_t Scaleform_ArrayDataBase_dtor_2(uint64_t);
class DispatchInterface142412580_2f {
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

void GFx_TextField_ClearImageSubstitutor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
        return;
    }
    Scaleform_ArrayDataBase_dtor_2(value2);
    const uint64_t value4 = Scaleform_Memory_pGlobalHeap;
    reinterpret_cast<DispatchInterface142412580_2f*>(value4)->Invoke(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
    return;
}
}   // namespace f4m_142412580

// @f4 0x1424125c0
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::Clone   as3_obj_gfx_focuseventex.cpp:52
namespace f4m_1424125d0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);
void fl_events_Event_Clone(uint64_t, uint64_t);

int64_t * fl_gfx_FocusEventEx_Clone(int64_t arg1,int64_t *arg2)
{
  uint64_t *value1;
  uint64_t *value2;
  int64_t value3;
  uint64_t value4;
  
  fl_events_Event_Clone((uint64_t)(arg1), (uint64_t)(arg2));
  value3 = *arg2;
  value1 = (uint64_t *)(arg1 + 0x68);
  value2 = (uint64_t *)(value3 + 0x68);
  if (value1 != value2) {
    value4 = *value1;
    if (value4 != 0) {
      *(uint32_t *)(value4 + 0x20) = *(int *)(value4 + 0x20) + 1U & 0x8fbfffff;
    }
    value4 = *value2;
    if (value4 != 0) {
      if (value4 & 1) {
        *value2 = value4 - 1;
      }
      else {
        if ((*(uint32_t *)(value4 + 0x20) & 0x3fffff) != 0) {
          *(uint32_t *)(value4 + 0x20) = *(uint32_t *)(value4 + 0x20) - 1;
          AS3_RefCountBaseGC_ReleaseInternal();
        }
      }
    }
    *value2 = *value1;
  }
  *(uint8_t *)(value3 + 0x60) = *(uint8_t *)(arg1 + 0x60);
  *(uint32_t *)(value3 + 100) = *(uint32_t *)(arg1 + 100);
  *(uint32_t *)(value3 + 0x70) = *(uint32_t *)(arg1 + 0x70);
  return arg2;
}
}   // namespace f4m_1424125d0

// @f4 0x142412670
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::Clone   as3_obj_gfx_gamepadanalogevent.cpp:212
namespace f4m_142412680 {
uint64_t fl_events_Event_Clone();

uint64_t fl_gfx_GamePadAnalogEvent_Clone(uint64_t arg1, uint64_t arg2)
{
    fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(value3 + 0x68) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(value3 + 0x70) = value7;
    return arg2;
}
}   // namespace f4m_142412680

// @f4 0x1424126b0
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::Clone   as3_obj_gfx_keyboardeventex.cpp:52
namespace f4m_1424126c0 {
uint64_t fl_events_Event_Clone();

uint64_t fl_gfx_KeyboardEventEx_Clone(uint64_t arg1, uint64_t arg2)
{
    fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x60) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(value3 + 0x68) = value7;
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint8_t*>(value3 + 0x6c) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    *reinterpret_cast<uint8_t*>(value3 + 0x70) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg1 + 0x71);
    *reinterpret_cast<uint8_t*>(value3 + 0x71) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg1 + 0x72);
    *reinterpret_cast<uint8_t*>(value3 + 0x72) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg1 + 0x73);
    *reinterpret_cast<uint8_t*>(value3 + 0x73) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(value3 + 0x74) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(value3 + 0x78) = value21;
    return arg2;
}
}   // namespace f4m_1424126c0

// @f4 0x142412730
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::Clone   as3_obj_gfx_mouseeventex.cpp:54
namespace f4m_142412740 {
struct RefObject_142412740
{
    char pad00[0x20];
    uint32_t refBits;       // 0x20: low 22 bits count
};

void AS3_RefCountBaseGC_ReleaseInternal(RefObject_142412740* object);

struct Node_142412740;
void fl_events_Event_Clone(Node_142412740* self, Node_142412740** out);

struct Node_142412740
{
    char pad00[0x60];
    uint32_t field60;                   // 0x60
    char pad64[4];
    RefObject_142412740* ref;           // 0x68
    uint64_t field70;                   // 0x70
    uint64_t field78;                   // 0x78
    uint32_t field80;                   // 0x80
    uint8_t byte84;                     // 0x84
    uint8_t byte85;                     // 0x85
    uint8_t byte86;                     // 0x86
    char pad87;
    uint32_t field88;                   // 0x88

    Node_142412740** fl_gfx_MouseEventEx_Clone(Node_142412740** out);
};

Node_142412740** Node_142412740::fl_gfx_MouseEventEx_Clone(Node_142412740** out)
{
    fl_events_Event_Clone(this, out);
    Node_142412740* dst = *out;
    dst->byte84 = byte84;
    dst->byte85 = byte85;
    dst->byte86 = byte86;
    dst->field60 = field60;
    RefObject_142412740** srcRef = &ref;
    RefObject_142412740** dstRef = &dst->ref;
    if (srcRef != dstRef)
    {
        RefObject_142412740* n = *srcRef;
        if (n)
        {
            n->refBits++;
            n->refBits &= 0x8fbfffff;
        }
        RefObject_142412740* old = *dstRef;
        if (old)
        {
            if ((uintptr_t)old & 1)
                *dstRef = (RefObject_142412740*)((uintptr_t)old - 1);
            else
            {
                uint32_t bits = old->refBits;
                if (bits & 0x3fffff)
                {
                    old->refBits = bits - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        *dstRef = *srcRef;
    }
    dst->field70 = field70;
    dst->field78 = field78;
    dst->field80 = field80;
    dst->field88 = field88;
    return out;
}
}   // namespace f4m_142412740

// @f4 0x142412820
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::Clone   as3_obj_gfx_texteventex.cpp:53
namespace f4m_142412830 {
struct Shared_142412830 {
    char pad[0x18];
    int refs;
};

struct Dst_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

struct Src_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

void GFx_ASStringNode_ReleaseNode(Shared_142412830* s);
void fl_events_Event_Clone(Src_142412830* src, Dst_142412830** dst);

Dst_142412830** fl_gfx_TextEventEx_Clone(Src_142412830* src, Dst_142412830** out)
{
    fl_events_Event_Clone(src, out);
    Dst_142412830* dst = *out;
    Shared_142412830* s = src->shared;
    ++s->refs;
    Shared_142412830* old = dst->shared;
    if (--old->refs == 0)
        GFx_ASStringNode_ReleaseNode(old);
    dst->shared = s;
    dst->a = src->a;
    dst->b = src->b;
    return out;
}
}   // namespace f4m_142412830

// @f4 0x1424128b0
// Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scalef   sf_stringhash.h:261
namespace f4m_1424128c0 {
void* Scaleform_HashSetBase_GetAlt(void* first, void* second, void* third, void* fourth);

void* Scaleform_StringHashLH_Get(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace f4m_1424128c0

// @f4 0x1424129e0
// Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx::GetEventClass   as3_obj_gfx_focuseventex.cpp:47
namespace f4m_1424129f0 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x340];
	unsigned __int64 u340;
};



unsigned __int64 fl_gfx_FocusEventEx_GetEventClass(Object* apThis)
{

	return apThis->p28->p80->u340;
}
}   // namespace f4m_1424129f0

// @f4 0x142412a00
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::GetEventClass   as3_obj_gfx_gamepadanalogevent.cpp:203
namespace f4m_142412a10 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x330];
	unsigned __int64 u330;
};



unsigned __int64 fl_gfx_GamePadAnalogEvent_GetEventClass(Object* apThis)
{

	return apThis->p28->p80->u330;
}
}   // namespace f4m_142412a10

// @f4 0x142412a20
// Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx::GetEventClass   as3_obj_gfx_keyboardeventex.cpp:47
namespace f4m_142412a30 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x328];
	unsigned __int64 u328;
};



unsigned __int64 fl_gfx_KeyboardEventEx_GetEventClass(Object* apThis)
{

	return apThis->p28->p80->u328;
}
}   // namespace f4m_142412a30

// @f4 0x142412a40
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx::GetEventClass   as3_obj_gfx_mouseeventex.cpp:49
namespace f4m_142412a50 {
struct Inner_142412a50
{
    char pad[0x318];
    void* value;
};

struct Middle_142412a50
{
    char pad[0x80];
    Inner_142412a50* inner;
};

class Holder_142412a50
{
public:
    void* fl_gfx_MouseEventEx_GetEventClass() const;

    char pad[0x28];
    Middle_142412a50* middle;
};

void* Holder_142412a50::fl_gfx_MouseEventEx_GetEventClass() const
{
    return middle->inner->value;
}
}   // namespace f4m_142412a50

// @f4 0x142412a60
// Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx::GetEventClass   as3_obj_gfx_texteventex.cpp:48
namespace f4m_142412a70 {
void *fl_gfx_TextEventEx_GetEventClass(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *first = *reinterpret_cast<void *const *>(bytes + 0x28);
  void *second =
      *reinterpret_cast<void *const *>(static_cast<const char *>(first) + 0x80);
  return *reinterpret_cast<void *const *>(static_cast<const char *>(second) +
                                          0x350);
}
}   // namespace f4m_142412a70

// @f4 0x142412a80
// Scaleform::GFx::MovieImpl::GetFocusGroupCount   gfx_playerimpl.h:1134
namespace f4m_142412a90 {
uint32_t GFx_MovieImpl_GetFocusGroupCount(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2f50);
}
}   // namespace f4m_142412a90

// @f4 0x142412a90
// Scaleform::GFx::IMECandidateListStyle::GetFontSize   gfx_imemanager.h:124
namespace f4m_142412aa0 {
// src: PC_PDB_2019 0x142412aa0

namespace Scaleform
{

namespace GFx
{

class IMECandidateListStyle
{
public:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

    unsigned int GetFontSize() const;
};

}

}

unsigned int Scaleform::GFx::IMECandidateListStyle::GetFontSize() const
{
    unsigned char b = Flags >> 6;
    if (b & 1)
        return FontSize;
    return 0;
}
}   // namespace f4m_142412aa0

// @f4 0x142412ab0
// Scaleform::GFx::AS3::ASVM::GetHeap   as3_movieroot.h:1140
namespace f4m_142412ac0 {
struct Object;
struct Type1_2d0;
struct Type2_10;

struct Object
{
	char pad00[0x2d0];
	Type1_2d0* p2d0;
};

struct Type1_2d0
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x40];
	unsigned __int64 u40;
};



unsigned __int64 AS3_ASVM_GetHeap(Object* apThis)
{

	return apThis->p2d0->p10->u40;
}
}   // namespace f4m_142412ac0

// @f4 0x142412ac0
// Scaleform::GFx::TextField::GetImageDescAssoc   gfx_textfield.h:432
namespace f4m_142412ad0 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* GFx_TextField_GetImageDescAssoc(Obj* self) { return self->m_value; }
}   // namespace f4m_142412ad0

// @f4 0x142412ad0
// Scaleform::GFx::Text::EditorKit::GetInactiveSelectionBackgroundColor   text_editorkit.h:320
namespace f4m_142412ae0 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int Text_EditorKit_GetInactiveSelectionBackgroundColor(Obj* self) { return self->m_value; }
}   // namespace f4m_142412ae0

// @f4 0x142412ae0
// Scaleform::GFx::Text::EditorKit::GetInactiveSelectionTextColor   text_editorkit.h:319
namespace f4m_142412af0 {
struct Obj {
    char m_pad[0x9c];
    int m_value;
};

int Text_EditorKit_GetInactiveSelectionTextColor(Obj* self) { return self->m_value; }
}   // namespace f4m_142412af0

// @f4 0x142412af0
// Scaleform::GFx::IMECandidateListStyle::GetIndexBackgroundColor   gfx_imemanager.h:104
namespace f4m_142412b00 {
namespace Scaleform
{

// Empty override-hook base: it holds no data, so the derived class keeps
// its first member at offset zero.
template <int>
class NewOverrideBase
{
};

namespace GFx
{

// Style attributes of an IME candidate list window: the color of each
// state, the font sizes, and a small bitmap of per-window options.
class IMECandidateListStyle : public NewOverrideBase<327>
{
private:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

public:
    unsigned long GetIndexBackgroundColor() const;
};

} // namespace GFx

} // namespace Scaleform

// src: PC_PDB_2019 0x142412b00
unsigned long Scaleform::GFx::IMECandidateListStyle::GetIndexBackgroundColor() const
{
    // The window option bits live in the low byte of Flags; bit 2 selects
    // whether the index column uses its own background color.
    if ((unsigned char)((Flags >> 2) & 1))
        return IndexBackgroundColor;
    return 0;
}
}   // namespace f4m_142412b00

// @f4 0x142412b10
// Scaleform::GFx::AS3::ASVM::GetLog   as3_movieroot.h:1149
namespace f4m_142412b20 {
struct Object;
struct Local8;
struct Type2_2d0;
struct Type3_10;
struct Result0;

struct Object
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_2d0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Member10_Type3_10
{
	char data[0x8];
};

struct Type3_10
{
	char pad00[0x10];
	Member10_Type3_10 k10;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* GFx_StateBag_GetLog(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

unsigned __int64 AS3_ASVM_GetLog(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = GFx_StateBag_GetLog(&apThis->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	unsigned __int64 v1 = r0->u0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	return v1;
}
}   // namespace f4m_142412b20

// @f4 0x142412f40
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::MakeInstance   as3_obj_gfx_focuseventex.h:114
namespace f4m_142412f50 {
struct Obj {
    void* vtable;
    uint8_t unknown8[0x68];
    uint32_t f70;
};
extern void* DAT_142f18090;
void* AS3_Traits_Alloc(void* arg);
void fl_events_FocusEvent_ctor_3(Obj* obj, void* arg);
// Allocates and initializes an object, storing it through out (null on failure).
Obj** fl_gfx_FocusEventEx_MakeInstance(Obj** out, void* arg)
{
    Obj* obj = (Obj*)AS3_Traits_Alloc(arg);
    if (obj) {
        fl_events_FocusEvent_ctor_3(obj, arg);
        obj->f70 = 0;
        obj->vtable = &DAT_142f18090;
        *out = obj;
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_142412f50

// @f4 0x142412fc0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::MakeInstance   as3_obj_gfx_gamepadanalogevent.h:201
namespace f4m_142412fd0 {
extern unsigned char DAT_142f17e20[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_Event_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_gfx_GamePadAnalogEvent_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_events_Event_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f17e20;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_142412fd0

// @f4 0x142413030
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::MakeInstance   as3_obj_gfx_imecandidateliststyle.h:131
namespace f4m_142413040 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    char pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142f187c0[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object*, void*);

void* fl_gfx_IMECandidateListStyle_MakeInstance(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m40 = -1;
        result->m0 = DAT_142f187c0;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142413040

// @f4 0x1424130d0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::MakeInstance   as3_obj_gfx_imeeventex.h:116
namespace f4m_1424130e0 {
// Stand-in layouts: named fields at the offsets the engine object uses.
struct N {
    void* vtable;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    void* n28;      // 0x28
    void* n30;
    void* n38;
    void* n40;
    void* n48;
    void* n50;
    void* n58;
    void* n60;      // 0x60
};

struct T {
    void* t00; void* t08; void* t10; void* t18; void* t20;
    void* t28; void* t30; void* t38; void* t40; void* t48;
    void* t50; void* t58; void* t60; void* t68; void* t70;
    void* t78;
    void* t80;      // 0x80
};

struct A {
    void* a00;
    void* a08;
    void* a10;      // 0x10
};

struct B {
    void* b000; void* b008; void* b010; void* b018; void* b020;
    void* b028; void* b030; void* b038; void* b040; void* b048;
    void* b050; void* b058; void* b060; void* b068; void* b070;
    void* b078; void* b080; void* b088; void* b090; void* b098;
    void* b0a0; void* b0a8; void* b0b0; void* b0b8; void* b0c0;
    void* b0c8; void* b0d0; void* b0d8; void* b0e0; void* b0e8;
    void* b0f0; void* b0f8; void* b100; void* b108; void* b110;
    void* b118; void* b120; void* b128; void* b130; void* b138;
    void* b140; void* b148; void* b150; void* b158; void* b160;
    void* b168; void* b170; void* b178; void* b180; void* b188;
    void* b190; void* b198; void* b1a0; void* b1a8; void* b1b0;
    void* b1b8; void* b1c0; void* b1c8; void* b1d0; void* b1d8;
    void* b1e0; void* b1e8; void* b1f0; void* b1f8;
    void* b200;
    void* b208;      // 0x208
};

struct C {
    uint32_t c00; uint32_t c04; uint32_t c08; uint32_t c0c;
    uint32_t c10; uint32_t c14;
    uint32_t c18;    // 0x18
};

extern "C" char DAT_142f184a0;
extern "C" N* AS3_Traits_Alloc(void* input);
extern "C" void fl_events_Event_ctor_3(N* object, void* input);

// fl_gfx_IMEEventEx_MakeInstance: 139 bytes.
N** fl_gfx_IMEEventEx_MakeInstance(N** __restrict out, void* __restrict input)
{
    N* object = AS3_Traits_Alloc(input);
    if (object) {
        fl_events_Event_ctor_3(object, input);

        T* holder = (T*)object->n28;
        object->vtable = &DAT_142f184a0;
        A* a = (A*)holder->t80;
        *out = object;
        B* b = (B*)a->a10;
        void* raw = b->b208;
        void* slot = (char*)raw + 0x40;
        object->n60 = slot;
        ++((C*)slot)->c18;
    } else {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_1424130e0

// @f4 0x142413160
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::MakeInstance   as3_obj_gfx_keyboardeventex.h:114
namespace f4m_142413170 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_events_KeyboardEvent_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f17b50[];

uint64_t fl_gfx_KeyboardEventEx_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_events_KeyboardEvent_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x78) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f17b50);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142413170

// @f4 0x1424131e0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::MakeInstance   as3_obj_gfx_mousecursorevent.h:114
namespace f4m_1424131f0 {
extern "C" const void* const DAT_142f17240[];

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

    ASStringNodeHolder& operator=(ASStringNode* node)
    {
        pNode = node;
        ASStringNode* n = pNode;
        ++n->RefCount;
        return *this;
    }
};

class ASStringManager
{
public:
    char mgrState[0x40];
    ASStringNode Builtin;
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_gfx { class MouseCursorEvent; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl_events
{
class Event : public Traits {};
}
namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    static Pickable<Instances::fl_gfx::MouseCursorEvent> MakeInstance(MouseCursorEvent& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class Event
{
protected:
    __declspec(nothrow) Event(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x2c];
    unsigned char field5c;
    char field5dPad[3];
};
}

namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    __forceinline __declspec(nothrow) explicit MouseCursorEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142f17240;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field60 = &mgr->Builtin;
        field5c &= 0xfe;
        field5c |= 2;
        field68 = 0;
    }

private:
    ASStringNodeHolder field60;
    int field68;
};
}
}

namespace InstanceTraits
{
namespace fl_gfx
{
// src: PC_PDB_2019 0x1424131f0
Pickable<Instances::fl_gfx::MouseCursorEvent> MouseCursorEvent::MakeInstance(MouseCursorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_gfx::MouseCursorEvent>(
        storage ? new (storage) Instances::fl_gfx::MouseCursorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1424131f0

// @f4 0x142413300
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::MakeInstance   as3_obj_gfx_texteventex.h:116
namespace f4m_142413310 {
// src: PC_PDB_2019 0x142413310 (declaration types; members are read and written at byte offsets)

extern const void* const DAT_142f18230[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void fl_events_TextEvent_ctor_3(void*, uint8_t*) throw();

struct Base142413310 {
    const void* vt;
    uint8_t pad08[0x60];
    Base142413310(uint8_t* t) { fl_events_TextEvent_ctor_3(this, t); }
};
struct Obj142413310 : Base142413310 {
    uint32_t m68;
    uint32_t m6c;
    Obj142413310(uint8_t* t) : Base142413310(t) {
        vt = DAT_142f18230;
        m68 = 0;
        m6c = 0;
    }
};

struct Pickable142413310 {
    Obj142413310* pV;
    explicit Pickable142413310(Obj142413310* p) : pV(p) {}
};

Pickable142413310 fl_gfx_TextEventEx_MakeInstance(uint8_t* a1)
{
    return Pickable142413310(new (AS3_Traits_Alloc(a1)) Obj142413310(a1));
}
}   // namespace f4m_142413310

// @f4 0x142413370
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::FocusEventEx::MakeObject   as3_obj_gfx_focuseventex.cpp:81
namespace f4m_142413380 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x68];
	unsigned int u70;
};

extern char DAT_142f18090[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_events_FocusEvent_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_gfx_FocusEventEx_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_events_FocusEvent_ctor_3(r0, auiArg2);
	r0->u70 = 0;
	r0->p0 = DAT_142f18090;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_142413380

// @f4 0x1424133d0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::GamePadAnalogEvent::MakeObject   as3_obj_gfx_gamepadanalogevent.cpp:263
namespace f4m_1424133e0 {
extern unsigned char DAT_142f17e20[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_Event_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_gfx_GamePadAnalogEvent_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_Event_ctor_3(created, source);
        created->unknown000 = DAT_142f17e20;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1424133e0

// @f4 0x142413430
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMECandidateListStyle::MakeObject   as3_obj_gfx_imecandidateliststyle.cpp:83
namespace f4m_142413440 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};

extern char DAT_142f187c0[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_gfx_IMECandidateListStyle_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->u40 = 0xffffffffffffffff;
	r0->p0 = DAT_142f187c0;
	r0->u48 = 0xffffffffffffffff;
	r0->u50 = 0xffffffffffffffff;
	r0->u58 = 0xffffffffffffffff;
	r0->u60 = 0xffffffffffffffff;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_142413440

// @f4 0x1424134b0
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::IMEEventEx::MakeObject   as3_obj_gfx_imeeventex.cpp:65
namespace f4m_1424134c0 {
extern "C" void* AS3_Traits_Alloc(void* t);
extern "C" void fl_events_Event_ctor_3(void* obj, void* t);
extern "C" void AS3_Value_Pick(void* result, void* obj);

extern const uint8_t DAT_142f184a0[];

// src: PC_PDB_2019 0x1424134c0
void fl_gfx_IMEEventEx_MakeObject(void* self, void* result, void* t)
{
    void* rdi = t;
    void* rsi = result;
    void* storage = AS3_Traits_Alloc(t);
    void* rbx = storage;
    if (storage) {
        fl_events_Event_ctor_3(storage, rdi);
        *(const void**)storage = DAT_142f184a0;
        void* rax = *(void**)((uint8_t*)storage + 0x28);
        void* rcx = *(void**)((uint8_t*)rax + 0x80);
        rax = *(void**)((uint8_t*)rcx + 0x10);
        rcx = *(void**)((uint8_t*)rax + 0x208);
        rcx = (uint8_t*)rcx + 0x40;
        *(void**)((uint8_t*)storage + 0x60) = rcx;
        ++*(uint32_t*)((uint8_t*)rcx + 0x18);
    } else {
        rbx = nullptr;
    }
    AS3_Value_Pick(rsi, rbx);
}
}   // namespace f4m_1424134c0

// @f4 0x142413530
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::KeyboardEventEx::MakeObject   as3_obj_gfx_keyboardeventex.cpp:80
namespace f4m_142413540 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x70];
	unsigned int u78;
};

extern char DAT_142f17b50[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_events_KeyboardEvent_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_gfx_KeyboardEventEx_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_events_KeyboardEvent_ctor_3(r0, auiArg2);
	r0->u78 = 0;
	r0->p0 = DAT_142f17b50;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_142413540

// @f4 0x142413590
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseCursorEvent::MakeObject   as3_obj_gfx_mousecursorevent.cpp:69
namespace f4m_1424135a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x2c];
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142f17240[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_events_Event_ctor_3(Object*, void*);

void fl_gfx_MouseCursorEvent_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value6;
    if (result != 0)
    {
        fl_events_Event_ctor_3(result, apArg3);
        result->m0 = DAT_142f17240;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        result->m60 = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m5c &= -2;
        result->m5c |= 2;
        result->m68 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    AS3_Value_Pick(apArg2, value6);
}
}   // namespace f4m_1424135a0

// @f4 0x142413620
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MakeObject   as3_obj_gfx_mouseeventex.cpp:90
namespace f4m_142413630 {
// src: PC_PDB_2019 0x142413630 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142f178e0[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_events_MouseEvent_ctor_3(uint8_t*, uint8_t*);

void fl_gfx_MouseEventEx_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_events_MouseEvent_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142f178e0;
        *(uint32_t*)((uint8_t*)(r0 + 0x88) + 4) = (uint32_t)0x0; *(uint32_t*)(r0 + 0x88) = (uint32_t)0x0;
        *(uint32_t*)(r0 + 0x90) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_142413630

// @f4 0x142413690
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::TextEventEx::MakeObject   as3_obj_gfx_texteventex.cpp:82
namespace f4m_1424136a0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x60];
	unsigned __int64 u68;
};

extern char DAT_142f18230[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_events_TextEvent_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_gfx_TextEventEx_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_events_TextEvent_ctor_3(r0, auiArg2);
	r0->u68 = 0;
	r0->p0 = DAT_142f18230;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_1424136a0

// @f4 0x142413720
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::SendLangBarMessage   as3_obj_gfx_imeex.cpp:185
namespace f4m_142413730 {
namespace Scaleform {
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();       // RefCountVImpl::Release
    int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    operator C*() const { return pObject; }
    C* pObject;
};
}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class ASString;

class Item : public RefCountVImpl {
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void SendMessage(void* target, const void* command, const void* message);   // slot 20
};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

namespace Instances { namespace fl_display {
class Sprite {
public:
    char pad00[0x60];
    void* pTarget;            // 0x60
};
}}

namespace Classes { namespace fl_gfx {

class IMEEx : public Class {
public:
    void SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message);
};

// src: PC_PDB_2019 0x142413730
void IMEEx::SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message)
{
    Holder* holder = pVM->pOwner->pRegistry->pHolder;
    if (!holder)
        return;
    Item* item = Ptr<Item>(holder->provider.GetItem(0x1b));
    if (item)
        item->SendMessage(mc->pTarget, &command, &message);
}

}}
}}}
}   // namespace f4m_142413730

// @f4 0x1424139c0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::actionVerboseGet   as3_obj_gfx_systemex.cpp:57
namespace f4m_1424139d0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Flag_VerboseAction = 0x04 };
    bool IsVerboseAction() const { return (flags & Flag_VerboseAction) != 0; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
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

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void actionVerboseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "actionVerbose" (property getter of the ActionScript class SystemEx)
void SystemEx::actionVerboseGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->IsVerboseAction();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424139d0

// @f4 0x1424139f0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::actionVerboseSet   as3_obj_gfx_systemex.cpp:46
namespace f4m_142413a00 {
struct E
{
    uint8_t unknown000[0xc];
    uint8_t unknown00c;
};

struct D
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220(uint8_t value);
};

struct C
{
    uint8_t unknown000[0x10];
    D* unknown010;
};

struct B
{
    uint8_t unknown000[0x20];
    E* unknown020;
    uint8_t unknown028[0x2a8];
    C* unknown2d0;
};

struct A
{
    uint8_t unknown000[0x80];
    B* unknown080;
};

struct Object
{
    uint8_t unknown000[0x28];
    A* unknown028;
};

void fl_gfx_SystemEx_actionVerboseSet(Object* object, uint32_t index, uint8_t value)
{
    object->unknown028->unknown080->unknown2d0->unknown010->unknown220(value);
    object->unknown028->unknown080->unknown020->unknown00c = value;
}
}   // namespace f4m_142413a00

// @f4 0x142413a50
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysGet   as3_obj_gfx_focusmanager.cpp:52
namespace f4m_142413a60 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_AlwaysEnableArrowKeys = 24, Mask_AlwaysEnableArrowKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetAlwaysEnableArrowKeys() const
    {
        unsigned state = (flags >> Shift_AlwaysEnableArrowKeys) & Mask_AlwaysEnableArrowKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetAlwaysEnableArrowKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys)) | ((state & Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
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
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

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
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void alwaysEnableArrowKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "alwaysEnableArrowKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::alwaysEnableArrowKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetAlwaysEnableArrowKeys() != 0)
            result = movie->GetAlwaysEnableArrowKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413a60

// @f4 0x142413ab0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::alwaysEnableArrowKeysSet   as3_obj_gfx_focusmanager.cpp:41
namespace f4m_142413ac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142413ac0;
struct Object2_142413ac0;
struct Object3_142413ac0;
struct Object4_142413ac0;
struct Object5_142413ac0;

struct Object_142413ac0
{
    uint8_t pad0[0x28];
    Object2_142413ac0* m28; // +0x28
};

struct Object2_142413ac0
{
    uint8_t pad0[0x80];
    Object3_142413ac0* m80; // +0x80
};

struct Object3_142413ac0
{
    uint8_t pad0[0x2d0];
    Object4_142413ac0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142413ac0
{
    uint8_t pad0[0x10];
    Object5_142413ac0* m10; // +0x10
};

struct Object5_142413ac0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void fl_gfx_FocusManager_alwaysEnableArrowKeysSet(Object_142413ac0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        Object5_142413ac0* value = apArg1->m28->m80->m2d0->m10;
        apArg1->m28->m80->m2d0->m10->m2f80 &= -0x3000001;
        value->m2f80 |= (apArg3 & 3) * 0x1000000;
    }
}
}   // namespace f4m_142413ac0

// @f4 0x142413af0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::appendHtml   as3_obj_gfx_textfieldex.cpp:55
namespace f4m_142413b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object9* m60;
};

struct Object6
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
    virtual void* vf12(void*);
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
};

struct Object9
{
    uint8_t pad0[0xe0];
    void* me0;
    uint8_t pade8[0x14];
    int mfc;
};

struct StackObj30
{
    void* m0;
    Object3* m8;
    void* m10;
    void* m18;
};

extern "C" Object6* Scaleform_Memory_pGlobalHeap;
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void* AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);
extern "C" void Text_DocView_AppendHtml(void*, void*, __int64, int, void*);
extern "C" void Scaleform_ConstructorMov_DestructArray(void*, unsigned __int64);
extern "C" unsigned char GFx_TextField_HasStyleSheet(void*);
extern "C" void GFx_TextField_ProcessImageTags(void*, void*);
extern "C" void GFx_TextField_SetDirtyFlag(void*);

void fl_gfx_TextFieldEx_appendHtml(Object* apArg1, void* apArg2, Object5* apArg3, Object7* apArg4)
{
    StackObj30 tmp;
    if (apArg3 == 0)
    {
        void* value = apArg1->m28->m80;
        void* result = VM_Error_ctor(&tmp, 0x5e3, apArg1->m28->m80);
        AS3_VM_ThrowArgumentError(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 != 0)
    {
        Object9* value5 = apArg3->m60;
        unsigned char result4 = GFx_TextField_HasStyleSheet(value5);
        if (result4 == 0)
        {
            void* result5 = Scaleform_Memory_pGlobalHeap->vf15(value5);
            Object8* value8 = apArg4->m0;
            void* zero = 0;
            tmp.m0 = zero;
            tmp.m18 = result5;
            tmp.m8 = (Object3 *)(zero);
            tmp.m10 = zero;
            Text_DocView_AppendHtml(value5->me0, value8->m0, -1, 0, &tmp);
            value5->mfc |= 0x10000;
            if (tmp.m8 > 0)
            {
                GFx_TextField_ProcessImageTags(value5, &tmp);
            }
            GFx_TextField_SetDirtyFlag(value5);
            Scaleform_ConstructorMov_DestructArray(tmp.m0, (unsigned __int64)(tmp.m8));
            Scaleform_Memory_pGlobalHeap->vf12(tmp.m0);
        }
    }
}
}   // namespace f4m_142413b00

// @f4 0x142413c10
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::clone   as3_obj_gfx_gamepadanalogevent.cpp:168
namespace f4m_142413c20 {
class DispatchInterface142413c20_18 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t AS3_SPtr_SetPtr(uint64_t, uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_GamePadAnalogEvent_clone(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142413c20_18*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1);
    AS3_SPtr_SetPtr(arg2, value4);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg2;
    }
    if ((static_cast<uint8_t>(value6) & 1) != 0) {
        return arg2;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x20);
    if ((value7 & 0x3fffff) == 0) {
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(value6 + 0x20) = (value7 - 1);
    AS3_RefCountBaseGC_ReleaseInternal(value6);
    return arg2;
}
}   // namespace f4m_142413c20

// @f4 0x142413c70
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::clone   as3_obj_gfx_gamepadanalogevent.cpp:133
namespace f4m_142413c80 {
class DispatchInterface142413c80_11 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t AS3_SPtr_SetPtr(uint64_t, uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

uint64_t fl_gfx_GamePadAnalogEvent_clone_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142413c80_11*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1);
    const uint64_t callResult2 = AS3_SPtr_SetPtr(arg2, value3);
    const uint64_t value5 = outputValue1;
    if (value5 == 0) {
        return callResult2;
    }
    if ((static_cast<uint8_t>(value5) & 1) != 0) {
        return callResult2;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    if ((value6 & 0x3fffff) == 0) {
        return static_cast<uint64_t>(value6);
    }
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = (value6 - 1);
    const uint64_t callResult3 = AS3_RefCountBaseGC_ReleaseInternal(value5);
    return callResult3;
}
}   // namespace f4m_142413c80

// @f4 0x142413cc0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::codeGet   as3_obj_gfx_gamepadanalogevent.cpp:65
namespace f4m_142413cd0 {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result);
};

void Vector_uint::fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142413cd0

// @f4 0x142413cd0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::codeSet   as3_obj_gfx_gamepadanalogevent.cpp:73
namespace f4m_142413ce0 {
struct Record_142413ce0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_codeSet(Record_142413ce0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413ce0

// @f4 0x142413ce0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::controllerIdxGet   as3_obj_gfx_gamepadanalogevent.cpp:82
namespace f4m_142413cf0 {
struct Record_142413cf0
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_controllerIdxGet(const Record_142413cf0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142413cf0

// @f4 0x142413cf0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::controllerIdxSet   as3_obj_gfx_gamepadanalogevent.cpp:90
namespace f4m_142413d00 {
struct Record_142413d00
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_gfx_GamePadAnalogEvent_controllerIdxSet(Record_142413d00* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142413d00

// @f4 0x142413d00
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::describeType   as3_obj_gfx_systemex.cpp:110
namespace f4m_142413d10 {
// A reference-counted object whose count sits at +0x18.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    uint32_t refCount;  // +0x18
};

// The table the object is looked up in.  src: reasoned name
struct ObjectTable {
    char pad00[0x80];
    void* head;         // +0x80
};

// The owner of the table.  src: reasoned name
struct ObjectOwner {
    char pad00[0x28];
    ObjectTable* table;  // +0x28
};

RefObject** AS3_VM_describeTypeEx(void* table, RefObject** out);
void GFx_ASStringNode_ReleaseNode(RefObject* object);

// Drops one reference and frees the object on the last one.  src: reasoned name
static inline void Release(RefObject* object)
{
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(object);
}

// Points the destination at the first object of the owner's table.  src: reasoned name
void fl_gfx_SystemEx_describeType(ObjectOwner* self, RefObject** dest)
{
    RefObject* temp;
    void* head = self->table->head;
    RefObject** slot = AS3_VM_describeTypeEx(head, &temp);
    RefObject* value = *slot;
    ++value->refCount;

    Release(*dest);
    *dest = value;
    Release(temp);
}
}   // namespace f4m_142413d10

// @f4 0x142413d60
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::disableBatching   as3_obj_gfx_displayobjectex.cpp:40
namespace f4m_142413d70 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void DisableBatching(bool disable);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "disableBatching" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable)
{
    if (object)
        object->pDispObj->DisableBatching(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d70

// @f4 0x142413d80
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::disableFocusKeysGet   as3_obj_gfx_focusmanager.cpp:77
namespace f4m_142413d90 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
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
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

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
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetDisableFocusKeys() != 0)
            result = movie->GetDisableFocusKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413d90

// @f4 0x142413de0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::disableFocusKeysSet   as3_obj_gfx_focusmanager.cpp:66
namespace f4m_142413df0 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class Value;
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
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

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
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property setter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysSet(const Value& result, bool enable)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        vm.GetMovieRoot().GetMovieImpl()->SetDisableFocusKeys(enable);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413df0

// @f4 0x142413e20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::enabledGet   as3_obj_gfx_extensions.cpp:56
namespace f4m_142413e30 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property getter of the ActionScript class Extensions)
void Extensions::enabledGet(bool& result)
{
    result = traits->GetVM().extensionsEnabled;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e30

// @f4 0x142413e40
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::enabledSet   as3_obj_gfx_extensions.cpp:46
namespace f4m_142413e50 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Value;
class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property setter of the ActionScript class Extensions)
void Extensions::enabledSet(const Value& result, bool enable)
{
    traits->GetVM().extensionsEnabled = enable;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142413e50

// @f4 0x142414560
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getBidirectionalTextEnabled   as3_obj_gfx_textfieldex.cpp:415
namespace f4m_142414570 {
struct StringNode;
void GFx_ASStringNode_ReleaseNode(StringNode* node) throw();

// A reference-counted string node of the script VM.
struct StringNode {
    void Release()
    {
        if (--refCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct VM;

// A script error: its id and message.  src: reasoned name (built from an error id and the VM, then thrown)
struct Error {
    ~Error() { message->Release(); }

    int32_t id;
    StringNode* message;
};

Error* VM_Error_ctor(Error* error, int32_t id, VM* vm) throw();
void AS3_VM_ThrowArgumentError(VM* vm, const Error& error) throw();

struct Traits {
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
    VM* vm;
};

struct RenderState {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flags;
};

struct DisplayData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RenderState* state;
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t flags;
};

struct DisplayNode {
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    DisplayData* data;
};

struct DisplayInstance {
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
    DisplayNode* node;
};

struct ScriptObject {
    void fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, DisplayInstance* instance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* traits;
};

// Script method: reports whether the given display object has both of its state bits set; a null argument throws
// error 1507 (null argument).
void ScriptObject::fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, DisplayInstance* instance)
{
    if (!instance) {
        VM* vm = traits->vm;
        Error error;
        AS3_VM_ThrowArgumentError(vm, *VM_Error_ctor(&error, 1507, vm));
        return;
    }

    DisplayData* data = instance->node->data;
    result = (data->flags & 4) && data->state && (data->state->flags & 0x10);
}
}   // namespace f4m_142414570

// @f4 0x1424145f0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::getCodeFileName   as3_obj_gfx_systemex.cpp:82
namespace f4m_142414600 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetCodeFileName(ASString& fileName) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getCodeFileName(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getCodeFileName" (method of the ActionScript class SystemEx)
void SystemEx::getCodeFileName(ASString& result)
{
    traits->GetVM().GetCodeFileName(result);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414600

// @f4 0x142414820
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getControllerFocusGroup   as3_obj_gfx_focusmanager.cpp:386
namespace f4m_142414830 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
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
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual unsigned int V57(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};



void fl_gfx_FocusManager_getControllerFocusGroup(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V57((unsigned int)auiArg2);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142414830

// @f4 0x142414870
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getControllerMaskByFocusGroup   as3_obj_gfx_focusmanager.cpp:401
namespace f4m_142414880 {
uint64_t GFx_MovieImpl_GetControllerMaskByFocusGroup(uint64_t, uint32_t);

uint64_t fl_gfx_FocusManager_getControllerMaskByFocusGroup(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x3c0);
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
        const uint64_t callResult1 = GFx_MovieImpl_GetControllerMaskByFocusGroup(value5, static_cast<uint32_t>(arg3));
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return value2;
}
}   // namespace f4m_142414880

// @f4 0x1424148c0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getEdgeAAMode   as3_obj_gfx_extensions.cpp:169
namespace f4m_1424148d0 {
// src: PC_PDB_2019 0x1424148d0
namespace Scaleform {
namespace Render {

enum EdgeAAMode { EdgeAA_Inherit = 0, EdgeAA_On = 4, EdgeAA_Off = 8, EdgeAA_Disable = 0xc, EdgeAA_Mask = 0xc };

struct NodeData
{
    char pad00[0xa];
    unsigned short Flags; // +0x0a
    EdgeAAMode GetEdgeAAMode() const { return (EdgeAAMode)(Flags & EdgeAA_Mask); }
};

struct EntryTable
{
    char pad00[0x28];
    NodeData* pData[1]; // +0x28
};

struct EntryPage
{
    char pad00[0x20];
    EntryTable* pTable; // +0x20
    char pad28[0x10];
    // entries start at +0x38
};

class TreeNode
{
public:
    char data[0x38];
    const NodeData* GetReadOnlyData() const
    {
        EntryPage* pPage = (EntryPage*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int uiIndex = (unsigned int)(((const char*)this - ((const char*)pPage + 0x38)) / (__int64)sizeof(TreeNode));
        return pPage->pTable->pData[uiIndex];
    }
};

}

namespace GFx {
class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};
class DisplayObject : public DisplayObjectBase {};

namespace AS3 {
namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj; // +0x60
};
} }

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    void getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj);
    char pad00[0x50];
    const unsigned long EDGEAA_INHERIT;  // +0x50
    const unsigned long EDGEAA_ON;       // +0x54
    const unsigned long EDGEAA_OFF;      // +0x58
    const unsigned long EDGEAA_DISABLE;  // +0x5c
};

void Extensions::getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj)
{
    switch (dispObj->pDispObj->GetRenderNode()->GetReadOnlyData()->GetEdgeAAMode())
    {
    case Render::EdgeAA_On:
        result = EDGEAA_ON;
        break;
    case Render::EdgeAA_Off:
        result = EDGEAA_OFF;
        break;
    case Render::EdgeAA_Disable:
        result = EDGEAA_DISABLE;
        break;
    default:
        result = EDGEAA_INHERIT;
        break;
    }
}

} }
} } }
}   // namespace f4m_1424148d0

// @f4 0x142414b10
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getFocusGroupMask   as3_obj_gfx_focusmanager.cpp:359
namespace f4m_142414b20 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x3c0];
	unsigned char u3c0;
};

struct Arg2
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned int u0;
};

unsigned short GFx_InteractiveObject_GetFocusGroupMask(unsigned __int64);

void fl_gfx_FocusManager_getFocusGroupMask(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (apThis->p28->p80->u3c0)
	{
	Type1_28* v0 = apThis->p28;
	unsigned short r0 = GFx_InteractiveObject_GetFocusGroupMask(apArg2->u60);
	unsigned int v1 = (unsigned short)r0;
	apArg1->u0 = v1;
	}
}
}   // namespace f4m_142414b20

// @f4 0x142414b50
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::getHitTestDisable   as3_obj_gfx_interactiveobjectex.cpp:51
namespace f4m_142414b60 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = static_cast<GFx::InteractiveObject*>(object->pDispObj)->IsHitTestDisabled();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414b60

// @f4 0x142414b80
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::getIMECandidateListStyle   as3_obj_gfx_imeex.cpp:43
namespace f4m_142414b90 {
// Scaleform IME candidate list style (layout from the Scaleform GFx SDK).
class IMECandidateListStyle {
public:
    IMECandidateListStyle() : flags(0) {}
    bool HasTextColor() const { return (flags >> 0) & 1; }
    bool HasBackgroundColor() const { return (flags >> 1) & 1; }
    bool HasIndexBackgroundColor() const { return (flags >> 2) & 1; }
    bool HasSelectedTextColor() const { return (flags >> 3) & 1; }
    bool HasSelectedTextBackgroundColor() const { return (flags >> 4) & 1; }
    bool HasSelectedIndexBackgroundColor() const { return (flags >> 5) & 1; }
    bool HasFontSize() const { return (flags >> 6) & 1; }
    bool HasReadingWindowTextColor() const { return (flags >> 7) & 1; }
    bool HasReadingWindowBackgroundColor() const { return (flags >> 8) & 1; }
    bool HasReadingWindowFontSize() const { return (flags >> 9) & 1; }

    uint32_t textColor;
    uint32_t backgroundColor;
    uint32_t indexBackgroundColor;
    uint32_t selectedTextColor;
    uint32_t selectedTextBackgroundColor;
    uint32_t selectedIndexBackgroundColor;
    uint32_t readingWindowTextColor;
    uint32_t readingWindowBackgroundColor;
    uint32_t fontSize;
    uint32_t readingWindowFontSize;
    uint16_t flags;
};

struct StringDataPtr {
    StringDataPtr(const char* str, size_t size) : pStr(str), size(size) {}
    const char* pStr;
    size_t size;
};

// AS3 instance of scaleform.gfx.IMECandidateListStyle
struct IMECandidateListStyleObject {
    char pad00[0x40];
    uint32_t textColor;                     // 0x40
    uint32_t selectedTextColor;             // 0x44
    uint32_t fontSize;                      // 0x48
    uint32_t backgroundColor;               // 0x4c
    uint32_t selectedTextBackgroundColor;   // 0x50
    uint32_t indexBackgroundColor;          // 0x54
    uint32_t selectedIndexBackgroundColor;  // 0x58
    uint32_t readingWindowTextColor;        // 0x5c
    uint32_t readingWindowBackgroundColor;  // 0x60
    uint32_t readingWindowFontSize;         // 0x64
};

struct MovieImpl;
struct ClassTraits;
struct Value;

struct MovieRoot {
    char pad00[0x10];
    MovieImpl* movieImpl;                   // 0x10
};

struct VM {
    char pad000[0x1a0];
    void* appDomain;                        // 0x1a0
    char pad1a8[0x2d0 - 0x1a8];
    MovieRoot* movieRoot;                   // 0x2d0
};

struct Traits {
    char pad00[0x80];
    VM* vm;                                 // 0x80
};

void GFx_MovieImpl_GetIMECandidateListStyle(MovieImpl* movie, IMECandidateListStyle* style);
ClassTraits* AS3_VM_GetClass(VM* vm, const StringDataPtr* name, void* appDomain);
bool AS3_ASVM_constructInstance(VM* vm, IMECandidateListStyleObject** result, ClassTraits* traits, uint32_t argc, const Value* argv);

class IMEEx_142414b90 {
public:
    void fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result);

    char pad00[0x28];
    Traits* traits;                         // 0x28
};

void IMEEx_142414b90::fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result) {
    IMECandidateListStyle st;
    VM* vm = traits->vm;
    MovieImpl* movie = vm->movieRoot->movieImpl;
    if (!movie)
        return;
    GFx_MovieImpl_GetIMECandidateListStyle(movie, &st);
    StringDataPtr name("scaleform.gfx.IMECandidateListStyle", 0x23);
    ClassTraits* ctraits = AS3_VM_GetClass(traits->vm, &name, traits->vm->appDomain);
    if (!AS3_ASVM_constructInstance(vm, result, ctraits, 0, 0))
        return;
    if (st.HasTextColor())
        (*result)->textColor = st.textColor & 0xffffff;
    if (st.HasBackgroundColor())
        (*result)->backgroundColor = st.backgroundColor & 0xffffff;
    if (st.HasIndexBackgroundColor())
        (*result)->indexBackgroundColor = st.indexBackgroundColor & 0xffffff;
    if (st.HasSelectedTextColor())
        (*result)->selectedTextColor = st.selectedTextColor & 0xffffff;
    if (st.HasSelectedTextBackgroundColor())
        (*result)->selectedTextBackgroundColor = st.selectedTextBackgroundColor & 0xffffff;
    if (st.HasSelectedIndexBackgroundColor())
        (*result)->selectedIndexBackgroundColor = st.selectedIndexBackgroundColor & 0xffffff;
    if (st.HasFontSize())
        (*result)->fontSize = st.fontSize;
    if (st.HasReadingWindowTextColor())
        (*result)->readingWindowTextColor = st.readingWindowTextColor;
    if (st.HasReadingWindowBackgroundColor())
        (*result)->readingWindowBackgroundColor = st.readingWindowBackgroundColor;
    if (st.HasReadingWindowFontSize())
        (*result)->readingWindowFontSize = st.readingWindowFontSize;
}
}   // namespace f4m_142414b90

// @f4 0x142414d40
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getInactiveSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:559
namespace f4m_142414d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x98];
    int m98;
};

struct Object9
{
    unsigned int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void fl_gfx_TextFieldEx_getInactiveSelectionBkgColor(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == 0)
    {
        Object4* vm = apArg1->m28->m80;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&tmp, 0x5e3, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m98;
    }
}
}   // namespace f4m_142414d50

// @f4 0x142414e60
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip   as3_obj_gfx_focusmanager.cpp:417
namespace f4m_142414e70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class Sprite
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
    uint8_t pad24[0x48];
    unsigned int Type;
};
}
}

template <class T>
class SPtr
{
public:
    void SetPtr(T* p);
    T* pObject;
};

namespace Classes {
namespace fl_gfx {

class FocusManager
{
public:
    void getModalClip(SPtr<Instances::fl_display::Sprite>& result, unsigned long controllerIdx);
    uint8_t pad0[0x28];
    void* pMovieView;
};

}
}
}

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);
extern "C" void* GFx_MovieImpl_GetModalClip(void*, unsigned long);
extern "C" void AS3_SPtr_SetPtr_2(void*, void*);

// src: PC_PDB_2019 0x142414e70
struct MovieRoot_142414e70 { uint8_t pad0[0x10]; void* pMovieImpl; void* GetMovieImpl() const { return pMovieImpl; } };
struct VM_142414e70 { uint8_t pad0[0x2d0]; MovieRoot_142414e70* pMovieRoot; uint8_t pad2d8[0x3c0 - 0x2d8]; bool ExtensionsEnabled;
    MovieRoot_142414e70* GetMovieRoot() const { return pMovieRoot; } void* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); } };
struct Traits_142414e70 { uint8_t pad0[0x80]; VM_142414e70* pVM; VM_142414e70& GetVM() const { return *pVM; } };
static inline Traits_142414e70& GetTraits_142414e70(void* p) { return *(Traits_142414e70*)p; }
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>& result, unsigned long controllerIdx)
{
    VM_142414e70& vm = GetTraits_142414e70(pMovieView).GetVM();
    if (!vm.ExtensionsEnabled)
        return;
    Instances::fl_display::Sprite* modal = (Instances::fl_display::Sprite*)GFx_MovieImpl_GetModalClip(vm.GetMovieImpl(), controllerIdx);
    if (modal == 0)
        return;

    uintptr_t index = *(uint8_t*)((uint8_t*)modal + 0x6d);
    uintptr_t sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 0x10);
    if (sprite == 0)
        sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 8);
    if ((sprite & 1) != 0)
        --sprite;

    if (sprite != 0)
    {
        void* desc = *(void**)((uint8_t*)sprite + 0x28);
        unsigned int type = *(unsigned int*)((uint8_t*)desc + 0x78);
        if (type == 25 || type == 26)
        {
            AS3_SPtr_SetPtr_2(&result, (void*)sprite);
            return;
        }
    }

    Instances::fl_display::Sprite* old = result.pObject;
    if (old != 0)
    {
        if (((uintptr_t)old & 1) != 0)
        {
            result.pObject = (Instances::fl_display::Sprite*)((uintptr_t)old - 1);
        }
        else
        {
            unsigned int refCount = old->RefCount;
            if ((refCount & 0x3fffff) != 0)
            {
                old->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        result.pObject = 0;
    }
}

}
}
}   // namespace f4m_142414e70

// @f4 0x142414f20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseCursorType   as3_obj_gfx_extensions.cpp:161
namespace f4m_142414f30 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class MovieRoot
{
public:
    void GetMouseCursorType(ASString& cursorType, unsigned long mouseIndex);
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

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void getMouseCursorType(ASString& result, unsigned long mouseIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getMouseCursorType" (method of the ActionScript class Extensions)
void Extensions::getMouseCursorType(ASString& result, unsigned long mouseIndex)
{
    traits->GetVM().GetMovieRoot().GetMouseCursorType(result, mouseIndex);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142414f30

// @f4 0x142414f40
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity   as3_obj_gfx_extensions.cpp:129
namespace f4m_142414f50 {
// src: PC_PDB_2019 0x142414f50
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity

namespace Scaleform
{
namespace Render
{
struct PointF
{
    float x;
    float y;

    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF(const PointF& p) : x(p.x), y(p.y) {}
};
}

namespace GFx
{
class InteractiveObject;

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
    uint8_t objectData[0x20];
    uint32_t RefCount; // +0x20, low 22 bits are the count

    void AS3_RefCountBaseGC_ReleaseInternal() const; // RefCountBaseGC<328>::ReleaseInternal

    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        AS3_RefCountBaseGC_ReleaseInternal();
    }
};
}
}

typedef Instances::fl_display::DisplayObject DisplayObject;

class SPtrDisplayObject
{
public:
    DisplayObject* pObject;

    SPtrDisplayObject& AS3_SPtr_SetPtr_3(DisplayObject* p); // SPtr::SetPtr

    // A set low bit marks a pointer that holds no reference.
    void SetNull()
    {
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
};

class AvmDisplayObj
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void CreateASInstance(bool execute); // +0x70

    DisplayObject* AS3RawPtr;      // +0x08
    DisplayObject* AS3Obj;         // +0x10, tagged like SPtr
    uint8_t avmData[0x20];
    // +0x38: the AvmDisplayObjBase interface

    DisplayObject* GetAS3Obj() const
    {
        DisplayObject* object = AS3Obj ? AS3Obj : AS3RawPtr;
        if (reinterpret_cast<uintptr_t>(object) & 1)
            object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        return object;
    }
};

class AvmInteractiveObjBase
{
public:
    virtual void v0();
    virtual void* ToAvmDisplayObjBase(); // +0x08, returns the interface 0x38 into an AvmDisplayObj
};

inline AvmDisplayObj* ToAvmDisplayObj(void* interfacePointer)
{
    return interfacePointer ? reinterpret_cast<AvmDisplayObj*>(static_cast<char*>(interfacePointer) - 0x38) : 0;
}
}

class InteractiveObject
{
public:
    uint8_t objectData[0x6d];
    uint8_t AvmObjOffset; // +0x6d, in 4-byte units

    AS3::AvmInteractiveObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AS3::AvmInteractiveObjBase*>(reinterpret_cast<char*>(this) +
                                                             (static_cast<size_t>(AvmObjOffset) << 2));
    }
};

class MouseState
{
public:
    uint8_t stateData[0x38];
    Render::PointF LastPosition; // +0x38
    uint8_t buttonData[0x10];

    Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }
};

class MovieImpl
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual unsigned GetMouseCursorCount() const; // +0x160

    uint8_t movieData[0x21c8];
    MouseState mMouseState[1]; // +0x21d0

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

    InteractiveObject* GFx_MovieImpl_GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx, bool testAll,
                                     const InteractiveObject* ignoreMC); // GetTopMostEntity
};

struct MovieRoot
{
    void* vtable;
    void* refCount;
    MovieImpl* pMovieImpl; // +0x10
};

namespace AS3
{
struct ASVM
{
    uint8_t vmData[0x2d0];
    MovieRoot* pMovieRoot; // +0x2d0
};

struct Traits
{
    uint8_t traitsData[0x80];
    ASVM* pVM; // +0x80
};

class Extensions
{
public:
    uint8_t classData[0x28];
    Traits* pTraits; // +0x28

    void fl_gfx_Extensions_getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex);
};

void Extensions::fl_gfx_Extensions_getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex)
{
    MovieImpl* proot = pTraits->pVM->pMovieRoot->pMovieImpl;
    if (mouseIndex >= proot->GetMouseCursorCount())
        return;
    const MouseState* ms = proot->GetMouseState(mouseIndex);
    Render::PointF mousePos = ms->GetLastPosition();
    InteractiveObject* ptopMost = proot->GFx_MovieImpl_GetTopMostEntity(mousePos, mouseIndex, testAll, 0);
    if (ptopMost)
    {
        AvmDisplayObj* avm = ToAvmDisplayObj(ptopMost->GetAvmObjImpl()->ToAvmDisplayObjBase());
        avm->CreateASInstance(true);
        result.AS3_SPtr_SetPtr_3(avm->GetAS3Obj());
    }
    else
        result.SetNull();
}
}
}
}
}   // namespace f4m_142414f50

// @f4 0x142415060
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getNoTranslate   as3_obj_gfx_textfieldex.cpp:387
namespace f4m_142415070 {
struct Shared_142415070 {
    char pad[0x18];
    int refCount;
};

// Temporary holding a shared block (released after use).
struct Temp_142415070 {
    void* pad0;
    Shared_142415070* shared;
};

struct Info_142415070 {
    char pad[0xfc];
    uint32_t flags;
};

struct Source_142415070 {
    char pad[0x60];
    Info_142415070* info;
};

struct Services_142415070 {
    char pad[0x80];
    void* settings;
};

struct Owner_142415070 {
    char pad[0x28];
    Services_142415070* services;
};

Temp_142415070* VM_Error_ctor(Temp_142415070* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_142415070* text);
void GFx_ASStringNode_ReleaseNode(Shared_142415070* shared);

void fl_gfx_TextFieldEx_getNoTranslate(Owner_142415070* self, uint8_t* out, Source_142415070* source)
{
    if (!source) {
        void* settings = self->services->settings;
        Temp_142415070 temp;
        AS3_VM_ThrowArgumentError(settings, VM_Error_ctor(&temp, 0x5e3, settings));
        Shared_142415070* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    *out = (source->info->flags >> 3) & 1;
}
}   // namespace f4m_142415070

// @f4 0x1424150d0
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::getRendererFloat   as3_obj_gfx_displayobjectex.cpp:99
namespace f4m_1424150e0 {
// The object holding the value source.  src: reasoned name
struct Object
{
    uint8_t pad000[0x60];
    void*   field60;   // +0x60
};

// Returns the value as a float.  src: reasoned name
extern "C" float GFx_DisplayObjectBase_GetRendererFloat(void* p);

// Reads the value and stores it as a double.  src: reasoned name
void fl_gfx_DisplayObjectEx_getRendererFloat(void* unused, double* out, Object* obj)
{
    if (obj == NULL)
        return;
    *out = (double)GFx_DisplayObjectBase_GetRendererFloat(obj->field60);
}
}   // namespace f4m_1424150e0

// @f4 0x142415100
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::getRendererString   as3_obj_gfx_displayobjectex.cpp:73
namespace f4m_142415110 {
// One reference-counted string-pool entry; the count sits at +0x18.
// src: reasoned name
struct StringEntry
{
    unsigned char unknown00[0x18];
    long refCount;  // +0x18
};

extern "C" void GFx_ASStringNode_ReleaseNode(StringEntry* apEntry);

// An 8-byte handle to a string-pool entry.  src: reasoned name
struct StringHandle
{
    StringEntry* m_pEntry;  // +0x00

    StringHandle(StringEntry* apEntry)
        : m_pEntry(apEntry)
    {
        ++m_pEntry->refCount;
    }

    StringHandle(const StringHandle& aOther)
        : m_pEntry(aOther.m_pEntry)
    {
        ++m_pEntry->refCount;
    }

    ~StringHandle()
    {
        StringEntry* pEntry = m_pEntry;
        if (--pEntry->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pEntry);
    }

    StringHandle& operator=(const StringHandle& aOther)
    {
        ++aOther.m_pEntry->refCount;
        StringEntry* pOld = m_pEntry;
        if (--pOld->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pOld);
        m_pEntry = aOther.m_pEntry;
        return *this;
    }
};

// The block that carries the shared empty-string entry at +0x40.
// src: reasoned name
struct StringBlock
{
    unsigned char unknown00[0x40];
    StringEntry entry;  // +0x40
};

// The manager chain that reaches the block.  src: reasoned name
struct StringBlockTable
{
    unsigned char unknown00[0x208];
    StringBlock* m_pBlock;  // +0x208
};

struct StringManager10
{
    unsigned char unknown00[0x10];
    StringBlockTable* m_pTable;  // +0x10
};

struct StringManager80
{
    unsigned char unknown00[0x80];
    StringManager10* m_pManager;  // +0x80
};

// The object the string is taken from.  src: reasoned name
struct StringSource
{
    unsigned char unknown00[0x60];
    void* m_pField60;  // +0x60
};

// The object owning the manager.  src: reasoned name
struct StringOwner
{
    unsigned char unknown00[0x28];
    StringManager80* m_pManager;  // +0x28
};

extern "C" void* GFx_DisplayObjectBase_GetRendererString(void* apField);
extern "C" void* GFx_ASString_op_assign(StringHandle* apDest, const char* apFound);

// Assigns the source object's string, or the shared empty string when the
// source has none.  src: reasoned name
void StringOwner_Assign(StringOwner* self, StringHandle* apDest, StringSource* apSource)
{
    if (!apSource)
        return;

    const char* found = (const char*)GFx_DisplayObjectBase_GetRendererString(apSource->m_pField60);
    if (found)
    {
        GFx_ASString_op_assign(apDest, found);
        return;
    }

    StringEntry* pEntry = (StringEntry*)((char*)self->m_pManager->m_pManager->m_pTable->m_pBlock + 0x40);
    StringHandle temp(pEntry);
    *apDest = temp;
}
}   // namespace f4m_142415110

// @f4 0x142415180
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:485
namespace f4m_142415190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    void fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, Object5* apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x90];
    int m90;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int32_t, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void Object::fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (!apArg3)
    {
        auto t1 = (&this->m28->m80)[0];
        void* value = this->m28->m80;
        void* result = VM_Error_ctor(&tmp, 0x5e3, t1);
        AS3_VM_ThrowArgumentError(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (this->m28->m80->m3c0 != 0 && apArg3->m60->me0->md8)
    {
        (&apArg2->m0)[0] = apArg3->m60->me0->md8->m90;
    }
}
}   // namespace f4m_142415190

// @f4 0x142415210
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getSelectionTextColor   as3_obj_gfx_textfieldex.cpp:448
namespace f4m_142415220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    bool pad0[0x3c0];
    uint8_t m3c0;
};

struct Object5
{
    bool pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x94];
    uint32_t m94;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void* AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_gfx_TextFieldEx_getSelectionTextColor(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        Object4* t2 = apArg1->m28->m80;
        AS3_VM_ThrowArgumentError(t2, VM_Error_ctor(&tmp, 0x5e3, t2));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m94;
    }
}
}   // namespace f4m_142415220

// @f4 0x1424152a0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::getStackTrace   as3_obj_gfx_systemex.cpp:74
namespace f4m_1424152b0 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetStackTraceASString(ASString& stackTrace, const char* linePrefix) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getStackTrace(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getStackTrace" (method of the ActionScript class SystemEx)
void SystemEx::getStackTrace(ASString& result)
{
    traits->GetVM().GetStackTraceASString(result, "\t");
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424152b0

// @f4 0x142415540
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::getTopmostLevel   as3_obj_gfx_interactiveobjectex.cpp:78
namespace f4m_142415550 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = object->pDispObj->IsTopmostLevelFlagSet();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415550

// @f4 0x142415570
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getVerticalAlign   as3_obj_gfx_textfieldex.cpp:114
namespace f4m_142415580 {
struct StringNode_142415580
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void GFx_ASStringNode_ReleaseNode(StringNode_142415580* node);

struct StringHolder_142415580
{
    void* unknown00;
    StringNode_142415580* node;     // 0x08

};

struct Format_142415580
{
    char pad00[0x149];
    uint8_t flags;                  // 0x149
};

struct Style_142415580
{
    char pad00[0xe0];
    Format_142415580* format;       // 0xe0
};

struct Source_142415580
{
    char pad00[0x60];
    Style_142415580* style;         // 0x60
};

struct Vm_142415580
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415580
{
    char pad00[0x28];
    Vm_142415580* vm;               // 0x28
};

StringHolder_142415580* VM_Error_ctor(StringHolder_142415580* out, uint32_t code, void* handler);
void AS3_VM_ThrowArgumentError(void* handler, StringHolder_142415580* message);
void GFx_ASStringNode_ReleaseNode(StringNode_142415580* node);
void GFx_ASString_op_assign(void* result, const char* name);

extern const char DAT_142d19ca4[];
extern const char DAT_142c9c200[];
extern const char DAT_142d149a8[];
extern const char DAT_142dda3cc[];

void fl_gfx_TextFieldEx_getVerticalAlign(Env_142415580* env, void* result, Source_142415580* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415580 text;
        StringHolder_142415580* t = VM_Error_ctor(&text, 0x5e3, handler);
        AS3_VM_ThrowArgumentError(handler, t);
        StringNode_142415580* node = text.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    switch ((source->style->format->flags >> 2) & 3)
    {
    case 1:
        GFx_ASString_op_assign(result, DAT_142d19ca4);
        break;
    case 2:
        GFx_ASString_op_assign(result, DAT_142dda3cc);
        break;
    case 3:
        GFx_ASString_op_assign(result, DAT_142d149a8);
        break;
    default:
        GFx_ASString_op_assign(result, DAT_142c9c200);
        break;
    }
}
}   // namespace f4m_142415580

// @f4 0x142415640
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getVerticalAutoSize   as3_obj_gfx_textfieldex.cpp:168
namespace f4m_142415650 {
struct StringNode_142415650
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void GFx_ASStringNode_ReleaseNode(StringNode_142415650* node);

struct StringHolder_142415650
{
    void* unknown00;
    StringNode_142415650* node;     // 0x08

};

struct Format_142415650
{
    char pad00[0x148];
    uint8_t flags148;               // 0x148
    uint8_t flags;                  // 0x149
};

struct Style_142415650
{
    char pad00[0xe0];
    Format_142415650* format;       // 0xe0
};

struct Source_142415650
{
    char pad00[0x60];
    Style_142415650* style;         // 0x60
};

struct Vm_142415650
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415650
{
    char pad00[0x28];
    Vm_142415650* vm;               // 0x28
};

StringHolder_142415650* VM_Error_ctor(StringHolder_142415650* out, uint32_t code, void* handler);
void AS3_VM_ThrowArgumentError(void* handler, StringHolder_142415650* message);
void GFx_ASStringNode_ReleaseNode(StringNode_142415650* node);
void GFx_ASString_op_assign(void* result, const char* name);

extern const char DAT_142d19ca4[];

void fl_gfx_TextFieldEx_getVerticalAutoSize(Env_142415650* env, void* result, Source_142415650* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415650 text;
        StringHolder_142415650* t = VM_Error_ctor(&text, 0x5e3, handler);
        AS3_VM_ThrowArgumentError(handler, t);
        StringNode_142415650* node = text.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    Format_142415650* format = source->style->format;
    if (!(format->flags148 & 2))
    {
        GFx_ASString_op_assign(result, "none");
        return;
    }
    switch ((format->flags >> 2) & 3)
    {
    case 1:
        GFx_ASString_op_assign(result, DAT_142d19ca4);
        break;
    case 2:
        GFx_ASString_op_assign(result, "bottom");
        break;
    case 3:
        GFx_ASString_op_assign(result, "center");
        break;
    default:
        GFx_ASString_op_assign(result, "none");
        break;
    }
}
}   // namespace f4m_142415650

// @f4 0x142415730
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::isBatchingDisabled   as3_obj_gfx_displayobjectex.cpp:51
namespace f4m_142415740 {
// The object reached through the extra field.
struct Holder
{
    unsigned char pad60[0x60];
    void* value;              // 0x60
};

extern "C" uint8_t GFx_DisplayObjectBase_IsBatchingDisabled(void* value);

// Writes the holder's value byte into the output slot when a holder is present.
extern "C" void fl_gfx_DisplayObjectEx_isBatchingDisabled(void* unused, uint8_t* out, Holder* holder)
{
    if (holder != 0)
        *out = GFx_DisplayObjectBase_IsBatchingDisabled(holder->value);
}
}   // namespace f4m_142415740

// @f4 0x142415750
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::isScaleformGet   as3_obj_gfx_extensions.cpp:234
namespace f4m_142415760 {
void fl_gfx_Extensions_isScaleformGet(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace f4m_142415760

// @f4 0x142415ab0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::noInvisibleAdvanceGet   as3_obj_gfx_extensions.cpp:79
namespace f4m_142415ac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415ac0;
struct Object2_142415ac0;
struct Object3_142415ac0;
struct Object4_142415ac0;
struct Object5_142415ac0;
struct Object6_142415ac0;

struct Object_142415ac0
{
    uint8_t pad0[0x28];
    Object2_142415ac0* m28; // +0x28
};

struct Object2_142415ac0
{
    uint8_t pad0[0x80];
    Object3_142415ac0* m80; // +0x80
};

struct Object3_142415ac0
{
    uint8_t pad0[0x2d0];
    Object4_142415ac0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142415ac0
{
    uint8_t pad0[0x10];
    Object5_142415ac0* m10; // +0x10
};

struct Object5_142415ac0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};

struct Object6_142415ac0
{
    unsigned char m0; // +0x0
};


void fl_gfx_Extensions_noInvisibleAdvanceGet(Object_142415ac0* apArg1, Object6_142415ac0* apArg2)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        apArg2->m0 = ((unsigned int)apArg1->m28->m80->m2d0->m10->m2f80 >> 0xb) & 1;
    }
}
}   // namespace f4m_142415ac0

// @f4 0x142415ae0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::noInvisibleAdvanceSet   as3_obj_gfx_extensions.cpp:65
namespace f4m_142415af0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415af0;
struct Object2_142415af0;
struct Object3_142415af0;
struct Object4_142415af0;
struct Object5_142415af0;

struct Object_142415af0
{
    uint8_t pad0[0x28];
    Object2_142415af0* m28; // +0x28
};

struct Object2_142415af0
{
    uint8_t pad0[0x80];
    Object3_142415af0* m80; // +0x80
};

struct Object3_142415af0
{
    uint8_t pad0[0x2d0];
    Object4_142415af0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142415af0
{
    uint8_t pad0[0x10];
    Object5_142415af0* m10; // +0x10
};

struct Object5_142415af0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void fl_gfx_Extensions_noInvisibleAdvanceSet(Object_142415af0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m28->m80->m2d0->m10->m2f80 |= 0x800;
            return;
        }
        apArg1->m28->m80->m2d0->m10->m2f80 &= -0x801;
    }
}
}   // namespace f4m_142415af0

// @f4 0x142415b20
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::numControllersGet   as3_obj_gfx_extensions.cpp:204
namespace f4m_142415b30 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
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
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual unsigned int V46();
};

struct Arg1
{
	unsigned int u0;
};



void fl_gfx_Extensions_numControllersGet(Object* apThis, Arg1* apArg1)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V46();
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	}
}
}   // namespace f4m_142415b30

// @f4 0x142415b60
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::numFocusGroupsGet   as3_obj_gfx_focusmanager.cpp:335
namespace f4m_142415b70 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned GetFocusGroupCount() const { return focusGroupCount; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48;
    unsigned focusGroupCount;   // +0x2F50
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

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void numFocusGroupsGet(unsigned long& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "numFocusGroups" (property getter of the ActionScript class FocusManager)
void FocusManager::numFocusGroupsGet(unsigned long& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetFocusGroupCount();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415b70

// @f4 0x142415b80
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::printObjectsReport   as3_obj_gfx_systemex.cpp:116
namespace f4m_142415b90 {
class Target_142415b90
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void Call188(uint32_t mode);
    virtual void v50();
    virtual void v51();
    virtual void Call1a0(uint32_t a, uint32_t b, void* c, void* d, void* e);
};

struct Level3_142415b90 { char pad[0x10]; Target_142415b90* target; };
struct Level2_142415b90 { char pad[0x2d0]; Level3_142415b90* next; };
struct Level1_142415b90 { char pad[0x80]; Level2_142415b90* next; };

struct Owner_142415b90
{
    char pad[0x28];
    Level1_142415b90* level;
};

void fl_gfx_SystemEx_printObjectsReport(Owner_142415b90* self, uint32_t unused, bool flag, uint32_t value, void*** ptr)
{
    Target_142415b90* target = self->level->next->next->target;
    if (flag)
        target->Call188(2);
    target->Call1a0(value, 0, **ptr, 0, 0);
}
}   // namespace f4m_142415b90

// @f4 0x142415bf0
// Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx::setBackgroundAlpha   as3_obj_gfx_systemex.cpp:65
namespace f4m_142415c00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415c00;
struct Object2_142415c00;
struct Object3_142415c00;
struct Object4_142415c00;
struct Object5_142415c00;

struct Object_142415c00
{
    uint8_t pad0[0x28];
    Object2_142415c00* m28; // +0x28
};

struct Object2_142415c00
{
    uint8_t pad0[0x80];
    Object3_142415c00* m80; // +0x80
};

struct Object3_142415c00
{
    uint8_t pad0[0x2d0];
    Object4_142415c00* m2d0; // +0x2d0
};

struct Object4_142415c00
{
    uint8_t pad0[0x10];
    Object5_142415c00* m10; // +0x10
};

struct Object5_142415c00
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33(float);
};


void fl_gfx_SystemEx_setBackgroundAlpha(Object_142415c00* apArg1, void* apArg2, double apArg3)
{
    apArg1->m28->m80->m2d0->m10->vf33((float)apArg3);
}
}   // namespace f4m_142415c00

// @f4 0x142415c20
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setBidirectionalTextEnabled   as3_obj_gfx_textfieldex.cpp:401
namespace f4m_142415c30 {
struct RefCounted_142415c30 {
    uint8_t pad00[0x18];
    int32_t refCount; // 0x18
};

struct ErrorOut_142415c30 {
    int32_t code;                 // 0x00
    uint32_t pad04;               // 0x04
    RefCounted_142415c30* object; // 0x08
};

struct Inner_142415c30 {
    uint8_t pad00[0x80];
    void* field80; // 0x80
};

struct Outer_142415c30 {
    uint8_t pad00[0x28];
    Inner_142415c30* field28; // 0x28
};

struct FlagsTarget_142415c30 {
    uint8_t pad00[0x14a];
    uint8_t flags14a; // 0x14a
};

struct Middle_142415c30 {
    uint8_t pad00[0xe0];
    FlagsTarget_142415c30* fieldE0; // 0xe0
};

struct Arg3_142415c30 {
    uint8_t pad00[0x60];
    Middle_142415c30* field60; // 0x60
};

extern "C" ErrorOut_142415c30* VM_Error_ctor(ErrorOut_142415c30* out, uint32_t code, void* owner);
extern "C" void AS3_VM_ThrowArgumentError(void* owner, ErrorOut_142415c30* err);
extern "C" void GFx_ASStringNode_ReleaseNode(RefCounted_142415c30* object);

void fl_gfx_TextFieldEx_setBidirectionalTextEnabled(Outer_142415c30* arg1, void* arg2, Arg3_142415c30* arg3, uint8_t arg4)
{
    if (arg3 == 0) {
        void* owner = arg1->field28->field80;
        ErrorOut_142415c30 err;
        AS3_VM_ThrowArgumentError(owner, VM_Error_ctor(&err, 0x5e3, owner));
        RefCounted_142415c30* object = err.object;
        if (--object->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(object);
        }
        return;
    }

    Middle_142415c30* mid = arg3->field60;
    if (arg4) {
        mid->fieldE0->flags14a |= 4;
    } else {
        mid->fieldE0->flags14a &= 0xfb;
    }
}
}   // namespace f4m_142415c30

// @f4 0x142415ca0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setControllerFocusGroup   as3_obj_gfx_focusmanager.cpp:371
namespace f4m_142415cb0 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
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
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual unsigned char V56(unsigned int, unsigned int);
};

struct Arg1
{
	unsigned char u0;
};



void fl_gfx_FocusManager_setControllerFocusGroup(Object* apThis, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned char r0 = v0->p2d0->p10->V56((unsigned int)auiArg2, (unsigned int)auiArg3);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142415cb0

// @f4 0x142415cf0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::setEdgeAAMode   as3_obj_gfx_extensions.cpp:185
namespace f4m_142415d00 {
struct Source_142415d00 {
    char pad[0x60];
    void* handle;
};

struct Slots_142415d00 {
    char pad[0x54];
    int idFirst;
    int idSecond;
    int idThird;
};

void* GFx_DisplayObjectBase_GetRenderNode(void* handle);
void Render_TreeNode_SetEdgeAAMode(void* object, int offset);

void fl_gfx_Extensions_setEdgeAAMode(Slots_142415d00* self, void* unused, Source_142415d00* src, int id)
{
    int offset = 0;
    if (id == self->idThird)
        offset = 12;
    else if (id == self->idFirst)
        offset = 4;
    else if (id == self->idSecond)
        offset = 8;
    Render_TreeNode_SetEdgeAAMode(GFx_DisplayObjectBase_GetRenderNode(src->handle), offset);
}
}   // namespace f4m_142415d00

// @f4 0x142415e40
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setFocusGroupMask   as3_obj_gfx_focusmanager.cpp:345
namespace f4m_142415e50 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual void unk04(); virtual void unk05(); virtual void unk06(); virtual void unk07();
    virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F();
    virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17();
    virtual void unk18(); virtual void unk19(); virtual void unk1A(); virtual void unk1B();
    virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23();
    virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B();
    virtual void unk2C(); virtual void unk2D(); virtual void unk2E(); virtual void unk2F();
    virtual void unk30(); virtual void unk31(); virtual void unk32(); virtual void unk33();
    virtual void unk34(); virtual void unk35(); virtual void unk36(); virtual void unk37();
    virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D(); virtual void unk3E(); virtual void unk3F();
    virtual void unk40(); virtual void unk41(); virtual void unk42(); virtual void unk43();
    virtual void unk44(); virtual void unk45(); virtual void unk46(); virtual void unk47();
    virtual void unk48(); virtual void unk49(); virtual void unk4A(); virtual void unk4B();
    virtual void unk4C(); virtual void unk4D(); virtual void unk4E(); virtual void unk4F();
    virtual void unk50(); virtual void unk51(); virtual void unk52(); virtual void unk53();
    virtual void unk54(); virtual void unk55(); virtual void unk56(); virtual void unk57();
    virtual void unk58(); virtual void unk59(); virtual void unk5A(); virtual void unk5B();
    virtual void unk5C(); virtual void unk5D(); virtual void unk5E(); virtual void unk5F();
    virtual void unk60(); virtual void unk61(); virtual void unk62(); virtual void unk63();
    virtual void unk64(); virtual void unk65(); virtual void unk66(); virtual void unk67();
    virtual void unk68(); virtual void unk69();
    virtual void SetFocusGroupMask(unsigned focusGroupMask);   // vtable +0x350
};

class MovieImpl;

namespace AS3 {

class Value;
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
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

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
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setFocusGroupMask" (method of the ActionScript class FocusManager)
void FocusManager::setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask)
{
    if (traits->GetVM().AreExtensionsEnabled() && object)
        object->pDispObj->SetFocusGroupMask(focusGroupMask);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e50

// @f4 0x142415e70
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::setHitTestDisable   as3_obj_gfx_interactiveobjectex.cpp:41
namespace f4m_142415e80 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        static_cast<GFx::InteractiveObject*>(object->pDispObj)->SetHitTestDisable(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e80

// @f4 0x142415eb0
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::setIMECandidateListStyle   as3_obj_gfx_imeex.cpp:121
namespace f4m_142415ec0 {
// src: PC_PDB_2019 0x142415ec0

namespace Scaleform {
namespace GFx {

class IMECandidateListStyle {
public:
    int32_t TextColor;
    int32_t BackgroundColor;
    int32_t IndexBackgroundColor;
    int32_t SelectedTextColor;
    int32_t SelectedBackgroundColor;
    int32_t SelectedIndexBackgroundColor;
    int32_t ReadingWindowTextColor;
    int32_t ReadingWindowBackgroundColor;
    int32_t FontSize;
    int32_t ReadingWindowFontSize;
    uint16_t Flags;

    IMECandidateListStyle() : Flags(0) {}
};

class MovieImpl {
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

namespace AS3 {

class Value {
public:
    uint64_t unk00[4];
};

namespace Instances {
namespace fl_gfx {

class IMECandidateListStyle {
public:
    uint64_t unk00[8];
    int32_t textColor;
    int32_t backgroundColor;
    int32_t indexBackgroundColor;
    int32_t selectedTextColor;
    int32_t selectedBackgroundColor;
    int32_t selectedIndexBackgroundColor;
    int32_t readingWindowTextColor;
    int32_t readingWindowBackgroundColor;
    int32_t fontSize;
    int32_t readingWindowFontSize;
};

} // namespace fl_gfx
} // namespace Instances

namespace Classes {
namespace fl_gfx {

struct IMEManagerHolder {
    uint64_t unk00[2];
    MovieImpl* pMovie;
};

struct AS3MovieRoot {
    uint64_t unk00[90];
    IMEManagerHolder* pIMEManager;
};

struct AS3VM {
    uint64_t unk00[16];
    AS3MovieRoot* pMovieRoot;
};

class IMEEx {
public:
    uint64_t unk00[5];
    AS3VM* pVM;

    void setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle);
};

void IMEEx::setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle) {
    IMECandidateListStyle style;
    MovieImpl* pmovie = pVM->pMovieRoot->pIMEManager->pMovie;
    if (!pmovie) {
        return;
    }
    if (pstyle->textColor != -1) {
        style.Flags |= 1;
        style.TextColor = pstyle->textColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->indexBackgroundColor != -1) {
        style.Flags |= 0x40;
        style.FontSize = pstyle->indexBackgroundColor;
    }
    if (pstyle->selectedTextColor != -1) {
        style.Flags |= 2;
        style.BackgroundColor = pstyle->selectedTextColor;
    }
    if (pstyle->selectedBackgroundColor != -1) {
        style.Flags |= 0x10;
        style.SelectedBackgroundColor = pstyle->selectedBackgroundColor;
    }
    if (pstyle->selectedIndexBackgroundColor != -1) {
        style.Flags |= 4;
        style.IndexBackgroundColor = pstyle->selectedIndexBackgroundColor;
    }
    if (pstyle->readingWindowTextColor != -1) {
        style.Flags |= 0x20;
        style.SelectedIndexBackgroundColor = pstyle->readingWindowTextColor;
    }
    if (pstyle->readingWindowBackgroundColor != -1) {
        style.Flags |= 0x80;
        style.ReadingWindowTextColor = pstyle->readingWindowBackgroundColor;
    }
    if (pstyle->fontSize != -1) {
        style.Flags |= 0x100;
        style.ReadingWindowBackgroundColor = pstyle->fontSize;
    }
    if (pstyle->readingWindowFontSize != -1) {
        style.Flags |= 0x200;
        style.ReadingWindowFontSize = pstyle->readingWindowFontSize;
    }
    pmovie->SetIMECandidateListStyle(style);
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142415ec0

// @f4 0x142415fe0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled   as3_obj_gfx_textfieldex.cpp:241
namespace f4m_142415ff0 {
// src: PC_PDB_2019 0x142415ff0

struct ASStringNode
{
    char pad[0x18];
    int32_t refCount;
};

struct VMError
{
    int32_t id;
    ASStringNode* message;
};

struct VMHandle
{
    char pad[0x80];
    void* vm;
};

struct AS3Object
{
    char pad[0x28];
    VMHandle* handle;
};

VMError* VM_Error_ctor(VMError* error, int32_t id, void* vm);
void AS3_VM_ThrowArgumentError(void* vm, const VMError* error);
void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    uint32_t Flags;
    char pad1[4];
    char Bonus[8];
    char value[16];
};

class Class : public AS3Object
{
};

namespace Instances { namespace fl_text {

struct TextFieldImpl
{
    char pad[0xfc];
    uint32_t flags;
};

class TextField : public Class
{
public:
    char pad[0x30];
    TextFieldImpl* pImpl;  // 0x60
};

}}

namespace Classes { namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void setIMEEnabled(const AS3::Value& result, AS3::Instances::fl_text::TextField* textField, bool isEnabled);
};

}}

}}}

void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled(
    const Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    bool isEnabled)
{
    if (!textField)
    {
        void* vm = handle->vm;
        VMError error;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&error, 0x5e3, vm));
        ASStringNode* node = error.message;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    if (!isEnabled)
        textField->pImpl->flags |= 0x800;
    else
        textField->pImpl->flags &= ~0x800;
}
}   // namespace f4m_142415ff0

// @f4 0x142416280
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setInactiveSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:540
namespace f4m_142416290 {
struct Counted_142416290
{
	char pad[0x18];
	int refCount;
};

struct Handle_142416290
{
	char pad[8];
	Counted_142416290* obj;
};

struct Ctx_142416290
{
	char pad[0x3c0];
	char flag;
};

struct Inner_142416290
{
	char pad[0x80];
	Ctx_142416290* ctx;
};

struct Node_142416290
{
	char pad[0x28];
	Inner_142416290* inner;
};

struct Target_142416290
{
	char pad[0x98];
	int value;
};

struct Sub_142416290
{
	char pad[0xd8];
	Target_142416290* target;
};

struct Mid_142416290
{
	char pad[0xe0];
	Sub_142416290* sub;
};

struct Other_142416290
{
	char pad[0x60];
	Mid_142416290* mid;
};

Handle_142416290* VM_Error_ctor(Handle_142416290* out, int id, void* ctx);
void AS3_VM_ThrowArgumentError(void* ctx, Handle_142416290* h);
void GFx_ASStringNode_ReleaseNode(Counted_142416290* obj);
void Text_EditorKit_InvalidateSelectionColors(Target_142416290* t, void* a, Other_142416290* b, int value);

void fl_gfx_TextFieldEx_setInactiveSelectionBkgColor(Node_142416290* self, void* a, Other_142416290* other, int value)
{
	if (!other) {
		Ctx_142416290* ctx = self->inner->ctx;
		Handle_142416290 tmp;
		AS3_VM_ThrowArgumentError(ctx, VM_Error_ctor(&tmp, 0x5e3, ctx));
		Counted_142416290* c = tmp.obj;
		if (--c->refCount == 0)
			GFx_ASStringNode_ReleaseNode(c);
		return;
	}
	if (self->inner->ctx->flag) {
		Target_142416290* t = other->mid->sub->target;
		if (t) {
			t->value = value;
			Text_EditorKit_InvalidateSelectionColors(t, a, other, value);
		}
	}
}
}   // namespace f4m_142416290

// @f4 0x1424163a0
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setModalClip   as3_obj_gfx_focusmanager.cpp:439
namespace f4m_1424163b0 {
namespace Scaleform { namespace GFx {

class Sprite;

class MovieImpl
{
public:
    void GFx_MovieImpl_SetModalClip(Sprite* clip, unsigned controllerIdx);   // sets the modal clip of the focus group of a controller
};

namespace AS3 {

class Value;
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
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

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
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class Sprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    GFx::Sprite* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setModalClip(const Value& result, Instances::fl_display::Sprite* clip, unsigned long controllerIdx);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setModalClip" (method of the ActionScript class FocusManager)
void FocusManager::setModalClip(const Value& result, Instances::fl_display::Sprite* clip, unsigned long controllerIdx)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (clip)
            movie->GFx_MovieImpl_SetModalClip(clip->pDispObj, controllerIdx);
        else
            movie->GFx_MovieImpl_SetModalClip(NULL, controllerIdx);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424163b0

// @f4 0x1424163e0
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::setMouseCursorType   as3_obj_gfx_extensions.cpp:153
namespace f4m_1424163f0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1424163f0;
struct Object2_1424163f0;
struct Object3_1424163f0;

struct Object_1424163f0
{
    uint8_t pad0[0x28];
    Object2_1424163f0* m28; // +0x28
};

struct Object2_1424163f0
{
    uint8_t pad0[0x80];
    Object3_1424163f0* m80; // +0x80
};

struct Object3_1424163f0
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void AS3_MovieRoot_SetMouseCursorType(void*, void*, int);

void fl_gfx_Extensions_setMouseCursorType(Object_1424163f0* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    AS3_MovieRoot_SetMouseCursorType(apArg1->m28->m80->m2d0, apArg3, apArg4);
}
}   // namespace f4m_1424163f0

// @f4 0x142416400
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setNoTranslate   as3_obj_gfx_textfieldex.cpp:371
namespace f4m_142416410 {
struct Shared_142416410 {
    char pad[0x18];
    int refCount;
};

struct Temp_142416410 {
    void* pad0;
    Shared_142416410* shared;
};

struct Services_142416410 {
    char pad[0x80];
    void* settings;
};

struct Owner_142416410 {
    char pad[0x28];
    Services_142416410* services;
};

struct Flags_142416410 {
    char pad[0xfc];
    uint32_t flags;
};

struct Target_142416410 {
    char pad[0x60];
    Flags_142416410* state;
};

Temp_142416410* VM_Error_ctor(Temp_142416410* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_142416410* text);
void GFx_ASStringNode_ReleaseNode(Shared_142416410* shared);

void fl_gfx_TextFieldEx_setNoTranslate(Owner_142416410* self, void* unused, Target_142416410* target, bool set)
{
    if (!target) {
        void* settings = self->services->settings;
        Temp_142416410 temp;
        AS3_VM_ThrowArgumentError(settings, VM_Error_ctor(&temp, 0x5e3, settings));
        Shared_142416410* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    Flags_142416410* state = target->state;
    if (set)
        state->flags |= 8;
    else
        state->flags &= ~8u;
}
}   // namespace f4m_142416410

// @f4 0x142416470
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::setRendererFloat   as3_obj_gfx_displayobjectex.cpp:88
namespace f4m_142416480 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetRendererFloat(float number);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* object, double number);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setRendererFloat" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* object, double number)
{
    if (object)
        object->pDispObj->SetRendererFloat(static_cast<float>(number));
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142416480

// @f4 0x142416490
// Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx::setRendererString   as3_obj_gfx_displayobjectex.cpp:62
namespace f4m_1424164a0 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetRendererString(const char* text);
};

struct ASStringNode
{
    const char* data;
};

class ASString
{
public:
    const char* ToCStr() const { return node->data; }

    ASStringNode* node;
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void setRendererString(const Value& result, Instances::fl_display::DisplayObject* object, const ASString& text);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setRendererString" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::setRendererString(const Value& result, Instances::fl_display::DisplayObject* object, const ASString& text)
{
    if (object)
        object->pDispObj->SetRendererString(text.ToCStr());
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424164a0

// @f4 0x1424164b0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setSelectionBkgColor   as3_obj_gfx_textfieldex.cpp:466
namespace f4m_1424164c0 {
struct Shared_1424164c0 {
    char pad[0x18];
    int refCount;
};

struct Temp_1424164c0 {
    void* pad0;
    Shared_1424164c0* shared;
};

struct EditorKit_1424164c0 {
    char pad[0x90];
    uint32_t selectionBkgColor;
    void Text_EditorKit_InvalidateSelectionColors() throw();
};

struct Obj3_1424164c0 { char pad[0xd8]; EditorKit_1424164c0* kit; };
struct Obj2_1424164c0 { char pad[0xe0]; Obj3_1424164c0* inner; };
struct Source_1424164c0 { char pad[0x60]; Obj2_1424164c0* info; };

struct VM_1424164c0 {
    char pad[0x3c0];
    char isAvailable;
};

struct Services_1424164c0 {
    char pad[0x80];
    VM_1424164c0* vm;
};

struct Owner_1424164c0 {
    char pad[0x28];
    Services_1424164c0* services;
    void fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, Source_1424164c0* textField, uint32_t selColor);
};

Temp_1424164c0* VM_Error_ctor(Temp_1424164c0* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_1424164c0* text);
void GFx_ASStringNode_ReleaseNode(Shared_1424164c0* shared);

void Owner_1424164c0::fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, Source_1424164c0* textField, uint32_t selColor)
{
    if (!textField) {
        VM_1424164c0* vm = services->vm;
        Temp_1424164c0 temp;
        AS3_VM_ThrowArgumentError(vm, VM_Error_ctor(&temp, 0x5e3, vm));
        Shared_1424164c0* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    if (services->vm->isAvailable) {
        EditorKit_1424164c0* kit = textField->info->inner->kit;
        if (kit) {
            kit->selectionBkgColor = selColor;
            kit->Text_EditorKit_InvalidateSelectionColors();
        }
    }
}
}   // namespace f4m_1424164c0

// @f4 0x142416540
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setSelectionTextColor   as3_obj_gfx_textfieldex.cpp:429
namespace f4m_142416550 {
struct RefObj_142416550
{
    uint8_t unk00[0x18];               
    uint32_t refCount;                 
};

struct LocalHandle_142416550
{
    void* unk00;                       
    RefObj_142416550* refObj;          
};

struct Service_142416550
{
    uint8_t unk00[0x3c0];              
    uint8_t flag;                      
};

struct OuterObject_142416550
{
    uint8_t unk00[0x80];               
    Service_142416550* service;        
};

struct Context_142416550
{
    uint8_t unk00[0x28];               
    OuterObject_142416550* outer;      
};

struct Target_142416550
{
    uint8_t unk00[0x94];               
    uint32_t field94;                  
};

struct Holder_142416550
{
    uint8_t unk00[0xd8];               
    Target_142416550* target;          
};

struct MidObject_142416550
{
    uint8_t unk00[0xe0];               
    Holder_142416550* holder;          
};

struct Arg3Object_142416550
{
    uint8_t unk00[0x60];               
    MidObject_142416550* mid;          
};

void* VM_Error_ctor(LocalHandle_142416550* local, uint32_t id, Service_142416550* service);
void AS3_VM_ThrowArgumentError(Service_142416550* service, void* result);
void GFx_ASStringNode_ReleaseNode(RefObj_142416550* obj);
void Text_EditorKit_InvalidateSelectionColors(Target_142416550* target, void* arg2, Arg3Object_142416550* arg3, uint32_t value);

void fl_gfx_TextFieldEx_setSelectionTextColor(Context_142416550* context, void* arg2, Arg3Object_142416550* arg3, uint32_t value)
{
    if (arg3 == 0)
    {
        Service_142416550* service = context->outer->service;
        LocalHandle_142416550 local;
        void* result = VM_Error_ctor(&local, 0x5e3, service);
        AS3_VM_ThrowArgumentError(service, result);
        RefObj_142416550* refObj = local.refObj;
        if (--refObj->refCount == 0)
            GFx_ASStringNode_ReleaseNode(refObj);
    }
    else
    {
        if (context->outer->service->flag == 0)
            return;
        Target_142416550* target = arg3->mid->holder->target;
        if (target == 0)
            return;
        target->field94 = value;
        return Text_EditorKit_InvalidateSelectionColors(target, arg2, arg3, value);
    }
}
}   // namespace f4m_142416550

// @f4 0x142416730
// Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx::setTopmostLevel   as3_obj_gfx_interactiveobjectex.cpp:63
namespace f4m_142416740 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

class MovieImpl
{
public:
    void AddTopmostLevelCharacter(InteractiveObject* character);
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};

namespace AS3 {

class Value;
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

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* object, bool topmost);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* object, bool topmost)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject()) {
        GFx::InteractiveObject* character = static_cast<GFx::InteractiveObject*>(object->pDispObj);
        character->SetTopmostLevelFlag(topmost);
        if (character->IsTopmostLevelFlagSet())
            traits->GetVM().GetMovieRoot().GetMovieImpl()->AddTopmostLevelCharacter(character);
        else
            traits->GetVM().GetMovieRoot().GetMovieImpl()->RemoveTopmostLevelCharacter(character);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142416740

// @f4 0x142416b70
// Scaleform::GFx::AS3::Classes::fl_gfx::GamePad::supportsAnalogEvents   as3_obj_gfx_gamepad.cpp:68
namespace f4m_142416b80 {
void fl_gfx_GamePad_supportsAnalogEvents(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace f4m_142416b80

// @f4 0x1424173a0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::xvalueGet   as3_obj_gfx_gamepadanalogevent.cpp:99
namespace f4m_1424173b0 {
struct Record_1424173b0
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_gfx_GamePadAnalogEvent_xvalueGet(const Record_1424173b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173b0

// @f4 0x1424173b0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::xvalueSet   as3_obj_gfx_gamepadanalogevent.cpp:107
namespace f4m_1424173c0 {
struct Record_1424173c0
{
    unsigned char unknown[0x68];
    double value;
};

void fl_gfx_GamePadAnalogEvent_xvalueSet(Record_1424173c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173c0

// @f4 0x1424173c0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::yvalueGet   as3_obj_gfx_gamepadanalogevent.cpp:116
namespace f4m_1424173d0 {
struct Record_1424173d0
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_gfx_GamePadAnalogEvent_yvalueGet(const Record_1424173d0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173d0

// @f4 0x1424173d0
// Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent::yvalueSet   as3_obj_gfx_gamepadanalogevent.cpp:124
namespace f4m_1424173e0 {
struct Record_1424173e0
{
    unsigned char unknown[0x70];
    double value;
};

void fl_gfx_GamePadAnalogEvent_yvalueSet(Record_1424173e0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173e0

// @f4 0x142b36c70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b36c80 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b36c80()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b36c80

// @f4 0x142b36cb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,1,bool>::Method''   as3_obj_gfx_extensions.cpp:259
namespace f4m_142b36cc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_enabledGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method()
{
	AS3_ThunkFunc0_Method_17 = &MemberOwner::fl_gfx_Extensions_enabledGet;
}
}   // namespace f4m_142b36cc0

// @f4 0x142b36ce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,3,bool>::Method''   as3_obj_gfx_extensions.cpp:261
namespace f4m_142b36cf0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_noInvisibleAdvanceGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_21)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_2()
{
	AS3_ThunkFunc0_Method_21 = &MemberOwner::fl_gfx_Extensions_noInvisibleAdvanceGet;
}
}   // namespace f4m_142b36cf0

// @f4 0x142b36d10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,10,unsigned long>::Method''   as3_obj_gfx_extensions.cpp:268
namespace f4m_142b36d20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_numControllersGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_3()
{
	AS3_ThunkFunc0_Method_7 = &MemberOwner::fl_gfx_Extensions_numControllersGet;
}
}   // namespace f4m_142b36d20

// @f4 0x142b36d40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Method''   as3_obj_gfx_extensions.cpp:269
namespace f4m_142b36d50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_visibleRectGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_4()
{
	AS3_ThunkFunc0_Method_9 = &MemberOwner::fl_gfx_Extensions_visibleRectGet;
}
}   // namespace f4m_142b36d50

// @f4 0x142b36d70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,12,bool>::Method''   as3_obj_gfx_extensions.cpp:270
namespace f4m_142b36d80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_isScaleformGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_5()
{
	AS3_ThunkFunc0_Method_10 = &MemberOwner::fl_gfx_Extensions_isScaleformGet;
}
}   // namespace f4m_142b36d80

// @f4 0x142b36da0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,1,bool>::Method''   as3_obj_gfx_focusmanager.cpp:480
namespace f4m_142b36db0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_alwaysEnableArrowKeysGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_6()
{
	AS3_ThunkFunc0_Method_2 = &MemberOwner::fl_gfx_FocusManager_alwaysEnableArrowKeysGet;
}
}   // namespace f4m_142b36db0

// @f4 0x142b36dd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,3,bool>::Method''   as3_obj_gfx_focusmanager.cpp:482
namespace f4m_142b36de0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_disableFocusKeysGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_7()
{
	AS3_ThunkFunc0_Method_4 = &MemberOwner::fl_gfx_FocusManager_disableFocusKeysGet;
}
}   // namespace f4m_142b36de0

// @f4 0x142b36e00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,8,unsigned long>::Method''   as3_obj_gfx_focusmanager.cpp:487
namespace f4m_142b36e10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_numFocusGroupsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_8()
{
	AS3_ThunkFunc0_Method_11 = &MemberOwner::fl_gfx_FocusManager_numFocusGroupsGet;
}
}   // namespace f4m_142b36e10

// @f4 0x142b36e30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::GamePad,0,bool>::Method''   as3_obj_gfx_gamepad.cpp:86
namespace f4m_142b36e40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePad_supportsAnalogEvents();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_9()
{
	AS3_ThunkFunc0_Method_12 = &MemberOwner::fl_gfx_GamePad_supportsAnalogEvents;
}
}   // namespace f4m_142b36e40

// @f4 0x142b36e60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,2,unsigned long>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:44
namespace f4m_142b36e70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_controllerIdxGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_10()
{
	AS3_ThunkFunc0_Method_14 = &MemberOwner::fl_gfx_GamePadAnalogEvent_controllerIdxGet;
}
}   // namespace f4m_142b36e70

// @f4 0x142b36e90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,4,double>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:46
namespace f4m_142b36ea0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_xvalueGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_11()
{
	AS3_ThunkFunc0_Method_16 = &MemberOwner::fl_gfx_GamePadAnalogEvent_xvalueGet;
}
}   // namespace f4m_142b36ea0

// @f4 0x142b36ec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,6,double>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:48
namespace f4m_142b36ed0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_yvalueGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_12()
{
	AS3_ThunkFunc0_Method_19 = &MemberOwner::fl_gfx_GamePadAnalogEvent_yvalueGet;
}
}   // namespace f4m_142b36ed0

// @f4 0x142b36ef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Me   as3_obj_gfx_gamepadanalogevent.cpp:50
namespace f4m_142b36f00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_clone_2();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_13()
{
	AS3_ThunkFunc0_Method_22 = &MemberOwner::fl_gfx_GamePadAnalogEvent_clone_2;
}
}   // namespace f4m_142b36f00

// @f4 0x142b36f20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,9,Scaleform::GFx::ASString>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:51
namespace f4m_142b36f30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_toString();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_14()
{
	AS3_ThunkFunc0_Method = &MemberOwner::fl_gfx_GamePadAnalogEvent_toString;
}
}   // namespace f4m_142b36f30

// @f4 0x142b36f50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,0,unsigned long>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:42
namespace f4m_142b36f60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_codeGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_15()
{
	AS3_ThunkFunc0_Method_13 = &MemberOwner::fl_gfx_GamePadAnalogEvent_codeGet;
}
}   // namespace f4m_142b36f60

// @f4 0x142b36f80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,3,Scaleform::GFx::ASString>::Method''   as3_obj_gfx_imeex.cpp:262
namespace f4m_142b36f90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_IMEEx_GetOSVersion();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_16()
{
	AS3_ThunkFunc0_Method_18 = &MemberOwner::fl_gfx_IMEEx_GetOSVersion;
}
}   // namespace f4m_142b36f90

// @f4 0x142b36fb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,4,Scaleform::GFx::ASString>::Method''   as3_obj_gfx_imeex.cpp:263
namespace f4m_142b36fc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_IMEEx_GetCompositionString();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_17()
{
	AS3_ThunkFunc0_Method_20 = &MemberOwner::fl_gfx_IMEEx_GetCompositionString;
}
}   // namespace f4m_142b36fc0

// @f4 0x142b36fe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle> >::Meth   as3_obj_gfx_imeex.cpp:259
namespace f4m_142b36ff0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_IMEEx_getIMECandidateListStyle();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_18()
{
	AS3_ThunkFunc0_Method_15 = &MemberOwner::fl_gfx_IMEEx_getIMECandidateListStyle;
}
}   // namespace f4m_142b36ff0

// @f4 0x142b37010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,1,bool>::Method''   as3_obj_gfx_systemex.cpp:142
namespace f4m_142b37020 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_actionVerboseGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_19()
{
	AS3_ThunkFunc0_Method_3 = &MemberOwner::fl_gfx_SystemEx_actionVerboseGet;
}
}   // namespace f4m_142b37020

// @f4 0x142b37040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,3,Scaleform::GFx::ASString>::Method''   as3_obj_gfx_systemex.cpp:144
namespace f4m_142b37050 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_getStackTrace();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_20()
{
	AS3_ThunkFunc0_Method_5 = &MemberOwner::fl_gfx_SystemEx_getStackTrace;
}
}   // namespace f4m_142b37050

// @f4 0x142b37070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,4,Scaleform::GFx::ASString>::Method''   as3_obj_gfx_systemex.cpp:145
namespace f4m_142b37080 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_getCodeFileName();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_21()
{
	AS3_ThunkFunc0_Method_6 = &MemberOwner::fl_gfx_SystemEx_getCodeFileName;
}
}   // namespace f4m_142b37080

// @f4 0x142b370a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_gfx_systemex.cpp:146
namespace f4m_142b370b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_getCodeFileNames();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_22()
{
	AS3_ThunkFunc0_Method_8 = &MemberOwner::fl_gfx_SystemEx_getCodeFileNames;
}
}   // namespace f4m_142b370b0

// @f4 0x142b370d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,1,bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Method''   as3_obj_gfx_displayobjectex.cpp:122
namespace f4m_142b370e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_isBatchingDisabled();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_23()
{
	AS3_ThunkFunc1_Method_7 = &MemberOwner::fl_gfx_DisplayObjectEx_isBatchingDisabled;
}
}   // namespace f4m_142b370e0

// @f4 0x142b37100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,3,Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>:   as3_obj_gfx_displayobjectex.cpp:124
namespace f4m_142b37110 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_getRendererString();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_24()
{
	AS3_ThunkFunc1_Method_14 = &MemberOwner::fl_gfx_DisplayObjectEx_getRendererString;
}
}   // namespace f4m_142b37110

// @f4 0x142b37130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,5,double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Method''   as3_obj_gfx_displayobjectex.cpp:126
namespace f4m_142b37140 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_getRendererFloat();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_25()
{
	AS3_ThunkFunc1_Method_15 = &MemberOwner::fl_gfx_DisplayObjectEx_getRendererFloat;
}
}   // namespace f4m_142b37140

// @f4 0x142b37160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_gfx_extensions.cpp:260
namespace f4m_142b37170 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_noInvisibleAdvanceSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_26()
{
	AS3_ThunkFunc1_Method_12 = &MemberOwner::fl_gfx_Extensions_noInvisibleAdvanceSet;
}
}   // namespace f4m_142b37170

// @f4 0x142b37190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,7,Scaleform::GFx::ASString,unsigned long>::Method''   as3_obj_gfx_extensions.cpp:265
namespace f4m_142b371a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_getMouseCursorType();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_27()
{
	AS3_ThunkFunc1_Method_16 = &MemberOwner::fl_gfx_Extensions_getMouseCursorType;
}
}   // namespace f4m_142b371a0

// @f4 0x142b371c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,8,unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Method''   as3_obj_gfx_extensions.cpp:266
namespace f4m_142b371d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_getEdgeAAMode();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_28()
{
	AS3_ThunkFunc1_Method_17 = &MemberOwner::fl_gfx_Extensions_getEdgeAAMode;
}
}   // namespace f4m_142b371d0

// @f4 0x142b371f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,0,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_gfx_extensions.cpp:258
namespace f4m_142b37200 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_enabledSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_29()
{
	AS3_ThunkFunc1_Method_10 = &MemberOwner::fl_gfx_Extensions_enabledSet;
}
}   // namespace f4m_142b37200

// @f4 0x142b37220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_gfx_focusmanager.cpp:481
namespace f4m_142b37230 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_disableFocusKeysSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_30()
{
	AS3_ThunkFunc1_Method_3 = &MemberOwner::fl_gfx_FocusManager_disableFocusKeysSet;
}
}   // namespace f4m_142b37230

// @f4 0x142b37250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,7,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,   as3_obj_gfx_focusmanager.cpp:486
namespace f4m_142b37260 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_getFocus();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_31()
{
	AS3_ThunkFunc1_Method_5 = &MemberOwner::fl_gfx_FocusManager_getFocus;
}
}   // namespace f4m_142b37260

// @f4 0x142b37280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,10,unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::Method''   as3_obj_gfx_focusmanager.cpp:489
namespace f4m_142b37290 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_getFocusGroupMask();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_32()
{
	AS3_ThunkFunc1_Method_18 = &MemberOwner::fl_gfx_FocusManager_getFocusGroupMask;
}
}   // namespace f4m_142b37290

// @f4 0x142b372b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,0,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_gfx_focusmanager.cpp:479
namespace f4m_142b372c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_alwaysEnableArrowKeysSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_33()
{
	AS3_ThunkFunc1_Method_2 = &MemberOwner::fl_gfx_FocusManager_alwaysEnableArrowKeysSet;
}
}   // namespace f4m_142b372c0

// @f4 0x142b372e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,12,unsigned long,unsigned long>::Method''   as3_obj_gfx_focusmanager.cpp:491
namespace f4m_142b372f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_getControllerFocusGroup();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_34()
{
	AS3_ThunkFunc1_Method_19 = &MemberOwner::fl_gfx_FocusManager_getControllerFocusGroup;
}
}   // namespace f4m_142b372f0

// @f4 0x142b37310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,13,unsigned long,unsigned long>::Method''   as3_obj_gfx_focusmanager.cpp:492
namespace f4m_142b37320 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_getControllerMaskByFocusGroup();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_35()
{
	AS3_ThunkFunc1_Method_20 = &MemberOwner::fl_gfx_FocusManager_getControllerMaskByFocusGroup;
}
}   // namespace f4m_142b37320

// @f4 0x142b37340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,unsigned l   as3_obj_gfx_focusmanager.cpp:493
namespace f4m_142b37350 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_getModalClip();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_36()
{
	AS3_ThunkFunc1_Method_6 = &MemberOwner::fl_gfx_FocusManager_getModalClip;
}
}   // namespace f4m_142b37350

// @f4 0x142b37370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:43
namespace f4m_142b37380 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_codeSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_37()
{
	AS3_ThunkFunc1_Method_8 = &MemberOwner::fl_gfx_GamePadAnalogEvent_codeSet;
}
}   // namespace f4m_142b37380

// @f4 0x142b373a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:45
namespace f4m_142b373b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_controllerIdxSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_38()
{
	AS3_ThunkFunc1_Method_9 = &MemberOwner::fl_gfx_GamePadAnalogEvent_controllerIdxSet;
}
}   // namespace f4m_142b373b0

// @f4 0x142b373d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:47
namespace f4m_142b373e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_xvalueSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_39()
{
	AS3_ThunkFunc1_Method_11 = &MemberOwner::fl_gfx_GamePadAnalogEvent_xvalueSet;
}
}   // namespace f4m_142b373e0

// @f4 0x142b37400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_gfx_gamepadanalogevent.cpp:49
namespace f4m_142b37410 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_GamePadAnalogEvent_yvalueSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_40()
{
	AS3_ThunkFunc1_Method_13 = &MemberOwner::fl_gfx_GamePadAnalogEvent_yvalueSet;
}
}   // namespace f4m_142b37410

// @f4 0x142b37430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle    as3_obj_gfx_imeex.cpp:260
namespace f4m_142b37440 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_IMEEx_setIMECandidateListStyle();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_21)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_41()
{
	AS3_ThunkFunc1_Method_21 = &MemberOwner::fl_gfx_IMEEx_setIMECandidateListStyle;
}
}   // namespace f4m_142b37440

// @f4 0x142b37460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx,1,bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::Method''   as3_obj_gfx_interactiveobjectex.cpp:100
namespace f4m_142b37470 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_InteractiveObjectEx_getHitTestDisable();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_42()
{
	AS3_ThunkFunc1_Method_22 = &MemberOwner::fl_gfx_InteractiveObjectEx_getHitTestDisable;
}
}   // namespace f4m_142b37470

// @f4 0x142b37490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx,3,bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::Method''   as3_obj_gfx_interactiveobjectex.cpp:102
namespace f4m_142b374a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_InteractiveObjectEx_getTopmostLevel();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_23)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_43()
{
	AS3_ThunkFunc1_Method_23 = &MemberOwner::fl_gfx_InteractiveObjectEx_getTopmostLevel;
}
}   // namespace f4m_142b374a0

// @f4 0x142b374c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,2,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_gfx_systemex.cpp:143
namespace f4m_142b374d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_setBackgroundAlpha();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_44()
{
	AS3_ThunkFunc1_Method_4 = &MemberOwner::fl_gfx_SystemEx_setBackgroundAlpha;
}
}   // namespace f4m_142b374d0

// @f4 0x142b374f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,6,Scaleform::GFx::ASString,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_gfx_systemex.cpp:147
namespace f4m_142b37500 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_describeType();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_24)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_45()
{
	AS3_ThunkFunc1_Method_24 = &MemberOwner::fl_gfx_SystemEx_describeType;
}
}   // namespace f4m_142b37500

// @f4 0x142b37520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,0,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_gfx_systemex.cpp:141
namespace f4m_142b37530 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_actionVerboseSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_46()
{
	AS3_ThunkFunc1_Method = &MemberOwner::fl_gfx_SystemEx_actionVerboseSet;
}
}   // namespace f4m_142b37530

// @f4 0x142b37550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,2,Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:606
namespace f4m_142b37560 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getVerticalAlign();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_25)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_47()
{
	AS3_ThunkFunc1_Method_25 = &MemberOwner::fl_gfx_TextFieldEx_getVerticalAlign;
}
}   // namespace f4m_142b37560

// @f4 0x142b37580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,4,Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:608
namespace f4m_142b37590 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getVerticalAutoSize();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_26)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_48()
{
	AS3_ThunkFunc1_Method_26 = &MemberOwner::fl_gfx_TextFieldEx_getVerticalAutoSize;
}
}   // namespace f4m_142b37590

// @f4 0x142b375b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,6,Scaleform::GFx::ASString,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:610
namespace f4m_142b375c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getTextAutoSize();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_27)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_49()
{
	AS3_ThunkFunc1_Method_27 = &MemberOwner::fl_gfx_TextFieldEx_getTextAutoSize;
}
}   // namespace f4m_142b375c0

// @f4 0x142b375e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,17,unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:621
namespace f4m_142b375f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getSelectionBkgColor();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_28)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_50()
{
	AS3_ThunkFunc1_Method_28 = &MemberOwner::fl_gfx_TextFieldEx_getSelectionBkgColor;
}
}   // namespace f4m_142b375f0

// @f4 0x142b37610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,19,unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:623
namespace f4m_142b37620 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getInactiveSelectionTextColor();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_29)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_51()
{
	AS3_ThunkFunc1_Method_29 = &MemberOwner::fl_gfx_TextFieldEx_getInactiveSelectionTextColor;
}
}   // namespace f4m_142b37620

// @f4 0x142b37640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,21,unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:625
namespace f4m_142b37650 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getInactiveSelectionBkgColor();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_30)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_52()
{
	AS3_ThunkFunc1_Method_30 = &MemberOwner::fl_gfx_TextFieldEx_getInactiveSelectionBkgColor;
}
}   // namespace f4m_142b37650

// @f4 0x142b37670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,11,bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:615
namespace f4m_142b37680 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getNoTranslate();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_31)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_53()
{
	AS3_ThunkFunc1_Method_31 = &MemberOwner::fl_gfx_TextFieldEx_getNoTranslate;
}
}   // namespace f4m_142b37680

// @f4 0x142b376a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,13,bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:617
namespace f4m_142b376b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getBidirectionalTextEnabled();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_32)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_54()
{
	AS3_ThunkFunc1_Method_32 = &MemberOwner::fl_gfx_TextFieldEx_getBidirectionalTextEnabled;
}
}   // namespace f4m_142b376b0

// @f4 0x142b376d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,15,unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::Method''   as3_obj_gfx_textfieldex.cpp:619
namespace f4m_142b376e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_getSelectionTextColor();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_33)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_55()
{
	AS3_ThunkFunc1_Method_33 = &MemberOwner::fl_gfx_TextFieldEx_getSelectionTextColor;
}
}   // namespace f4m_142b376e0

// @f4 0x142b37700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayO   as3_obj_gfx_displayobjectex.cpp:123
namespace f4m_142b37710 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_setRendererString();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_56()
{
	AS3_ThunkFunc2_Method_6 = &MemberOwner::fl_gfx_DisplayObjectEx_setRendererString;
}
}   // namespace f4m_142b37710

// @f4 0x142b37730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayO   as3_obj_gfx_displayobjectex.cpp:125
namespace f4m_142b37740 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_setRendererFloat();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_57()
{
	AS3_ThunkFunc2_Method_7 = &MemberOwner::fl_gfx_DisplayObjectEx_setRendererFloat;
}
}   // namespace f4m_142b37740

// @f4 0x142b37760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayO   as3_obj_gfx_displayobjectex.cpp:121
namespace f4m_142b37770 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_DisplayObjectEx_disableBatching();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_58()
{
	AS3_ThunkFunc2_Method_8 = &MemberOwner::fl_gfx_DisplayObjectEx_disableBatching;
}
}   // namespace f4m_142b37770

// @f4 0x142b37790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,bool,u   as3_obj_gfx_extensions.cpp:263
namespace f4m_142b377a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_getMouseTopMostEntity();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_59()
{
	AS3_ThunkFunc2_Method_9 = &MemberOwner::fl_gfx_Extensions_getMouseTopMostEntity;
}
}   // namespace f4m_142b377a0

// @f4 0x142b377c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,6,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,unsigned long>::Method''   as3_obj_gfx_extensions.cpp:264
namespace f4m_142b377d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_setMouseCursorType();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_60()
{
	AS3_ThunkFunc2_Method_10 = &MemberOwner::fl_gfx_Extensions_setMouseCursorType;
}
}   // namespace f4m_142b377d0

// @f4 0x142b377f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject   as3_obj_gfx_extensions.cpp:267
namespace f4m_142b37800 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_setEdgeAAMode();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_61()
{
	AS3_ThunkFunc2_Method_11 = &MemberOwner::fl_gfx_Extensions_setEdgeAAMode;
}
}   // namespace f4m_142b37800

// @f4 0x142b37820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,6,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interactive   as3_obj_gfx_focusmanager.cpp:485
namespace f4m_142b37830 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_setFocus();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_62()
{
	AS3_ThunkFunc2_Method_12 = &MemberOwner::fl_gfx_FocusManager_setFocus;
}
}   // namespace f4m_142b37830

// @f4 0x142b37850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interactive   as3_obj_gfx_focusmanager.cpp:488
namespace f4m_142b37860 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_setFocusGroupMask();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_63()
{
	AS3_ThunkFunc2_Method_13 = &MemberOwner::fl_gfx_FocusManager_setFocusGroupMask;
}
}   // namespace f4m_142b37860

// @f4 0x142b37880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,11,bool,unsigned long,unsigned long>::Method''   as3_obj_gfx_focusmanager.cpp:490
namespace f4m_142b37890 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_setControllerFocusGroup();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_64()
{
	AS3_ThunkFunc2_Method_14 = &MemberOwner::fl_gfx_FocusManager_setControllerFocusGroup;
}
}   // namespace f4m_142b37890

// @f4 0x142b378b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,15,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,u   as3_obj_gfx_focusmanager.cpp:494
namespace f4m_142b378c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_setModalClip();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_65()
{
	AS3_ThunkFunc2_Method_15 = &MemberOwner::fl_gfx_FocusManager_setModalClip;
}
}   // namespace f4m_142b378c0

// @f4 0x142b378e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Inte   as3_obj_gfx_interactiveobjectex.cpp:101
namespace f4m_142b378f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_InteractiveObjectEx_setTopmostLevel();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_66()
{
	AS3_ThunkFunc2_Method_16 = &MemberOwner::fl_gfx_InteractiveObjectEx_setTopmostLevel;
}
}   // namespace f4m_142b378f0

// @f4 0x142b37910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Inte   as3_obj_gfx_interactiveobjectex.cpp:99
namespace f4m_142b37920 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_InteractiveObjectEx_setHitTestDisable();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_67()
{
	AS3_ThunkFunc2_Method = &MemberOwner::fl_gfx_InteractiveObjectEx_setHitTestDisable;
}
}   // namespace f4m_142b37920

// @f4 0x142b37940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:605
namespace f4m_142b37950 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setVerticalAlign();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_68()
{
	AS3_ThunkFunc2_Method_3 = &MemberOwner::fl_gfx_TextFieldEx_setVerticalAlign;
}
}   // namespace f4m_142b37950

// @f4 0x142b37970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:607
namespace f4m_142b37980 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setVerticalAutoSize();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_69()
{
	AS3_ThunkFunc2_Method_4 = &MemberOwner::fl_gfx_TextFieldEx_setVerticalAutoSize;
}
}   // namespace f4m_142b37980

// @f4 0x142b379a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:609
namespace f4m_142b379b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setTextAutoSize();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_70()
{
	AS3_ThunkFunc2_Method_5 = &MemberOwner::fl_gfx_TextFieldEx_setTextAutoSize;
}
}   // namespace f4m_142b379b0

// @f4 0x142b379d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,boo   as3_obj_gfx_textfieldex.cpp:611
namespace f4m_142b379e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setIMEEnabled();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_71()
{
	AS3_ThunkFunc2_Method_17 = &MemberOwner::fl_gfx_TextFieldEx_setIMEEnabled;
}
}   // namespace f4m_142b379e0

// @f4 0x142b37a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:612
namespace f4m_142b37a10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setImageSubstitutions();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_72()
{
	AS3_ThunkFunc2_Method_18 = &MemberOwner::fl_gfx_TextFieldEx_setImageSubstitutions;
}
}   // namespace f4m_142b37a10

// @f4 0x142b37a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,10,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,bo   as3_obj_gfx_textfieldex.cpp:614
namespace f4m_142b37a40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setNoTranslate();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_73()
{
	AS3_ThunkFunc2_Method_19 = &MemberOwner::fl_gfx_TextFieldEx_setNoTranslate;
}
}   // namespace f4m_142b37a40

// @f4 0x142b37a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:604
namespace f4m_142b37a70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_appendHtml();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_74()
{
	AS3_ThunkFunc2_Method_2 = &MemberOwner::fl_gfx_TextFieldEx_appendHtml;
}
}   // namespace f4m_142b37a70

// @f4 0x142b37a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,16,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,un   as3_obj_gfx_textfieldex.cpp:620
namespace f4m_142b37aa0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setSelectionBkgColor();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_75()
{
	AS3_ThunkFunc2_Method_20 = &MemberOwner::fl_gfx_TextFieldEx_setSelectionBkgColor;
}
}   // namespace f4m_142b37aa0

// @f4 0x142b37ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,un   as3_obj_gfx_textfieldex.cpp:622
namespace f4m_142b37ad0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setInactiveSelectionTextColor();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_21)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_76()
{
	AS3_ThunkFunc2_Method_21 = &MemberOwner::fl_gfx_TextFieldEx_setInactiveSelectionTextColor;
}
}   // namespace f4m_142b37ad0

// @f4 0x142b37af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,un   as3_obj_gfx_textfieldex.cpp:624
namespace f4m_142b37b00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setInactiveSelectionBkgColor();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_77()
{
	AS3_ThunkFunc2_Method_22 = &MemberOwner::fl_gfx_TextFieldEx_setInactiveSelectionBkgColor;
}
}   // namespace f4m_142b37b00

// @f4 0x142b37b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,12,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,bo   as3_obj_gfx_textfieldex.cpp:616
namespace f4m_142b37b30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setBidirectionalTextEnabled();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_23)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_78()
{
	AS3_ThunkFunc2_Method_23 = &MemberOwner::fl_gfx_TextFieldEx_setBidirectionalTextEnabled;
}
}   // namespace f4m_142b37b30

// @f4 0x142b37b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,un   as3_obj_gfx_textfieldex.cpp:618
namespace f4m_142b37b60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_setSelectionTextColor();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_24)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_79()
{
	AS3_ThunkFunc2_Method_24 = &MemberOwner::fl_gfx_TextFieldEx_setSelectionTextColor;
}
}   // namespace f4m_142b37b60

// @f4 0x142b37b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::Extensions,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,double   as3_obj_gfx_extensions.cpp:262
namespace f4m_142b37b90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_Extensions_getTopMostEntity();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_80()
{
	AS3_ThunkFunc3_Method = &MemberOwner::fl_gfx_Extensions_getTopMostEntity;
}
}   // namespace f4m_142b37b90

// @f4 0x142b37bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform   as3_obj_gfx_imeex.cpp:261
namespace f4m_142b37bc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_IMEEx_SendLangBarMessage();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_81()
{
	AS3_ThunkFunc3_Method_2 = &MemberOwner::fl_gfx_IMEEx_SendLangBarMessage;
}
}   // namespace f4m_142b37bc0

// @f4 0x142b37be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::SystemEx,7,Scaleform::GFx::AS3::Value const ,bool,unsigned long,Scaleform::GFx::ASString const &>::Metho   as3_obj_gfx_systemex.cpp:148
namespace f4m_142b37bf0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_SystemEx_printObjectsReport();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_82()
{
	AS3_ThunkFunc3_Method_3 = &MemberOwner::fl_gfx_SystemEx_printObjectsReport;
}
}   // namespace f4m_142b37bf0

// @f4 0x142b37c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextField *,Sca   as3_obj_gfx_textfieldex.cpp:613
namespace f4m_142b37c20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_TextFieldEx_updateImageSubstitution();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_83()
{
	AS3_ThunkFunc3_Method_4 = &MemberOwner::fl_gfx_TextFieldEx_updateImageSubstitution;
}
}   // namespace f4m_142b37c20

// @f4 0x142b37c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,   as3_obj_gfx_focusmanager.cpp:483
namespace f4m_142b37c50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_moveFocus();
};

extern void (MemberOwner::*AS3_ThunkFunc4_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_84()
{
	AS3_ThunkFunc4_Method = &MemberOwner::fl_gfx_FocusManager_moveFocus;
}
}   // namespace f4m_142b37c50

// @f4 0x142b37c70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,   as3_obj_gfx_focusmanager.cpp:484
namespace f4m_142b37c80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_gfx_FocusManager_findFocus();
};

extern void (MemberOwner::*AS3_ThunkFunc6_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_85()
{
	AS3_ThunkFunc6_Method = &MemberOwner::fl_gfx_FocusManager_findFocus;
}
}   // namespace f4m_142b37c80
