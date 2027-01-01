#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142402170
// Scaleform::GFx::AS3::ClassTraits::fl_ui::KeyLocation::MakeClassTraits   as3_obj_ui_keylocation.cpp:68
namespace f4m_142402180 {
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
extern const ClassInfo AS3_fl_ui_KeyLocationCI;
extern const void* const DAT_142f13e30[];
extern const void* const DAT_142f13e90[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f13e30;
    }
    static Pickable<KeyLocation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class KeyLocation;
}}

namespace Classes { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT;
    uint32_t NUM_PAD;
    uint32_t RIGHT;
    uint32_t STANDARD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(ClassTraits::fl_ui::KeyLocation& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f13e90;
        LEFT = 1;
        NUM_PAD = 3;
        RIGHT = 2;
        STANDARD = 0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10450 (TypeInfo "KeyLocation", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::KeyLocation> ClassTraits::fl_ui::KeyLocation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyLocation> ctr(new (mh) KeyLocation(vm, AS3_fl_ui_KeyLocationCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::KeyLocation> itr(static_cast<InstanceTraits::fl_ui::KeyLocation*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_KeyLocationCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::KeyLocation> cl(new (mh) Classes::fl_ui::KeyLocation(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402180

// @f4 0x142402260
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenu::MakeClassTraits   as3_obj_ui_contextmenu.cpp:177
namespace f4m_142402270 {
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
extern const ClassInfo AS3_fl_ui_ContextMenuCI;
extern const void* const DAT_142f13890[];
extern const void* const DAT_142f13810[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f13890;
    }
    static Pickable<ContextMenu> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor_2(this, vm, ci);
        vtable = DAT_142f13810;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenu;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12308 (TypeInfo "ContextMenu", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenu> ClassTraits::fl_ui::ContextMenu::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenu> ctr(new (mh) ContextMenu(vm, AS3_fl_ui_ContextMenuCI));
    Pickable<InstanceTraits::fl_ui::ContextMenu> itr(new (mh) InstanceTraits::fl_ui::ContextMenu(vm, AS3_fl_ui_ContextMenuCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142402270

// @f4 0x142402340
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Mouse::MakeClassTraits   as3_obj_ui_mouse.cpp:136
namespace f4m_142402350 {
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
extern const ClassInfo AS3_fl_ui_MouseCI;
extern const void* const DAT_142f13f60[];
extern const void* const DAT_142f13fc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f13f60;
    }
    static Pickable<Mouse> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Mouse;
}}

namespace Classes { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(ClassTraits::fl_ui::Mouse& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f13fc0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10510 (TypeInfo "Mouse", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Mouse> ClassTraits::fl_ui::Mouse::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Mouse> ctr(new (mh) Mouse(vm, AS3_fl_ui_MouseCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Mouse> itr(static_cast<InstanceTraits::fl_ui::Mouse*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_MouseCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Mouse> cl(new (mh) Classes::fl_ui::Mouse(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402350

// @f4 0x142402430
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> >::Func   as3_marshalling.h:2626
namespace f4m_142402440 {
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
extern int32_t DAT_146593528;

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
    AS3_ThunkFunc0_Method(holder->unk10 + DAT_146593528, &l.obj);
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
}   // namespace f4m_142402440

// @f4 0x1424024e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_1424024f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424024f0
{
    virtual ~NativeBaseA_1424024f0();
};

struct NativeBaseB_1424024f0
{
    virtual ~NativeBaseB_1424024f0();
};

struct NativeTarget_1424024f0 : NativeBaseA_1424024f0, NativeBaseB_1424024f0
{
};

extern void (NativeTarget_1424024f0::*AS3_ThunkFunc0_Method_2)(bool& result);

struct CallState_1424024f0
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

struct CallArgs_1424024f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424024f0* target;  // 0x10
};

struct ResultValue_1424024f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424024f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424024f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424024f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424024f0* state;
    ResultSlot_1424024f0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_2(void* self, CallState_1424024f0* state, CallArgs_1424024f0* args, ResultSlot_1424024f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_2)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424024f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424024f0(flag);
    }
}
}   // namespace f4m_1424024f0

// @f4 0x142402600
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,1,bool>::Func   as3_marshalling.h:2626
namespace f4m_142402610 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402610
{
    virtual ~NativeBaseA_142402610();
};

struct NativeBaseB_142402610
{
    virtual ~NativeBaseB_142402610();
};

struct NativeTarget_142402610 : NativeBaseA_142402610, NativeBaseB_142402610
{
};

extern void (NativeTarget_142402610::*AS3_ThunkFunc0_Method_3)(bool& result);

struct CallState_142402610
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

struct CallArgs_142402610
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402610* target;  // 0x10
};

struct ResultValue_142402610
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402610(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402610
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402610 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402610* state;
    ResultSlot_142402610* out;
    bool result;
};

void AS3_ThunkFunc0_Func_3(void* self, CallState_142402610* state, CallArgs_142402610* args, ResultSlot_142402610* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_3)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402610* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402610(flag);
    }
}
}   // namespace f4m_142402610

// @f4 0x142402670
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_142402680 {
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

extern LookupFn AS3_ThunkFunc0_Method_4;
extern int32_t DAT_146593548;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_4(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_4(holder->unk10 + DAT_146593548, &l.obj);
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
}   // namespace f4m_142402680

// @f4 0x142402720
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,2,bool>::Func   as3_marshalling.h:2626
namespace f4m_142402730 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402730
{
    virtual ~NativeBaseA_142402730();
};

struct NativeBaseB_142402730
{
    virtual ~NativeBaseB_142402730();
};

struct NativeTarget_142402730 : NativeBaseA_142402730, NativeBaseB_142402730
{
};

extern void (NativeTarget_142402730::*AS3_ThunkFunc0_Method_5)(bool& result);

struct CallState_142402730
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

struct CallArgs_142402730
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402730* target;  // 0x10
};

struct ResultValue_142402730
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402730(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402730
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402730 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402730* state;
    ResultSlot_142402730* out;
    bool result;
};

void AS3_ThunkFunc0_Func_5(void* self, CallState_142402730* state, CallArgs_142402730* args, ResultSlot_142402730* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_5)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402730* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402730(flag);
    }
}
}   // namespace f4m_142402730

// @f4 0x142402940
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,1,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_142402950 {
extern void (*AS3_ThunkFunc0_Method_6)(void* target, void* slot);
extern int32_t DAT_1465935c8;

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

void AS3_ThunkFunc0_Func_6(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_6(anchor + DAT_1465935c8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142402950

// @f4 0x1424029b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,5,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1424029c0 {
extern int DAT_146593578;
extern void (*AS3_ThunkFunc0_Method_7)(void*, void*);

void AS3_ThunkFunc0_Func_7(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_7(*reinterpret_cast<char**>(apC + 0x10) + DAT_146593578, apD);
}
}   // namespace f4m_1424029c0

// @f4 0x1424029d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,2,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1424029e0 {
extern int DAT_1465935d8;
extern void (*AS3_ThunkFunc0_Method_8)(void*, void*);

void AS3_ThunkFunc0_Func_8(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_8(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465935d8, apD);
}
}   // namespace f4m_1424029e0

// @f4 0x1424029f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,3,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_142402a00 {
extern int DAT_1465935e8;
extern void (*AS3_ThunkFunc0_Method_9)(void*, void*);

void AS3_ThunkFunc0_Func_9(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_9(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465935e8, apD);
}
}   // namespace f4m_142402a00

// @f4 0x142402a10
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::MakeClassTraits   as3_obj_ui_mousecursor.cpp:70
namespace f4m_142402a20 {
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
extern const ClassInfo AS3_fl_ui_MouseCursorCI;
extern const void* const DAT_142f140e0[];
extern const void* const DAT_142f14140[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f140e0;
    }
    static Pickable<MouseCursor> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MouseCursor;
}}

namespace Classes { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ARROW;
    const char* AUTO;
    const char* BUTTON;
    const char* HAND;
    const char* IBEAM;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(ClassTraits::fl_ui::MouseCursor& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f14140;
        ARROW = "arrow";
        AUTO = "auto";
        BUTTON = "button";
        HAND = "hand";
        IBEAM = "ibeam";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10630 (TypeInfo "MouseCursor", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MouseCursor> ClassTraits::fl_ui::MouseCursor::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursor> ctr(new (mh) MouseCursor(vm, AS3_fl_ui_MouseCursorCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MouseCursor> itr(static_cast<InstanceTraits::fl_ui::MouseCursor*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_MouseCursorCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MouseCursor> cl(new (mh) Classes::fl_ui::MouseCursor(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402a20

// @f4 0x142402b30
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Keyboard::MakeClassTraits   as3_obj_ui_keyboard.cpp:607
namespace f4m_142402b40 {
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
extern "C" void fl_ui_Keyboard_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_ui_KeyboardCI;
extern const void* const DAT_142f13ae0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Keyboard
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Keyboard(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f13ae0;
    }
    static Pickable<Keyboard> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Keyboard;
}}

namespace Classes { namespace fl_ui {
class Keyboard;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10708 (TypeInfo "Keyboard", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Keyboard> ClassTraits::fl_ui::Keyboard::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Keyboard> ctr(new (mh) Keyboard(vm, AS3_fl_ui_KeyboardCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Keyboard> itr(static_cast<InstanceTraits::fl_ui::Keyboard*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_KeyboardCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x668, 0);
    if (cl)
        fl_ui_Keyboard_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142402b40

// @f4 0x142402c10
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Multitouch::MakeClassTraits   as3_obj_ui_multitouch.cpp:175
namespace f4m_142402c20 {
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
extern const ClassInfo AS3_fl_ui_MultitouchCI;
extern const void* const DAT_142f14210[];
extern const void* const DAT_142f14270[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f14210;
    }
    static Pickable<Multitouch> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Multitouch;
}}

namespace Classes { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(ClassTraits::fl_ui::Multitouch& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f14270;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f11ee0 (TypeInfo "Multitouch", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Multitouch> ClassTraits::fl_ui::Multitouch::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Multitouch> ctr(new (mh) Multitouch(vm, AS3_fl_ui_MultitouchCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Multitouch> itr(static_cast<InstanceTraits::fl_ui::Multitouch*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_MultitouchCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Multitouch> cl(new (mh) Classes::fl_ui::Multitouch(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142402c20

// @f4 0x142402d00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,0,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_142402d10 {
extern void (*AS3_ThunkFunc0_Method_10)(void* target, void* slot);
extern int32_t DAT_1465935f8;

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

void AS3_ThunkFunc0_Func_10(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_10(anchor + DAT_1465935f8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142402d10

// @f4 0x142402e70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,2,long>::Func   as3_marshalling.h:2626
namespace f4m_142402e80 {
extern int DAT_146593618;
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
    AS3_ThunkFunc0_Method_11(static_cast<long long>(DAT_146593618) + source->offset, &lookup.code);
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
}   // namespace f4m_142402e80

// @f4 0x142402ee0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >::Func   as3_marshalling.h:2626
namespace f4m_142402ef0 {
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

extern void (*AS3_ThunkFunc0_Method_12)(void* receiver, ScriptReference* result);
extern int32_t DAT_146593628;

void AS3_Value_AssignUnsafe(ResultReceiver* receiver, ScriptObject* object);

void AS3_ThunkFunc0_Func_12(void* unusedContext, LoadState* load, const ScriptSource* source, ResultReceiver* receiver)
{
    ScriptCallbackState callback = { load, receiver, { 0 } };
    AS3_ThunkFunc0_Method_12(source->object + DAT_146593628, &callback.result);
    if (!callback.load->cancelled)
    {
        ResultReceiver* destination = callback.receiver;
        ScriptReference result = callback.result.Copy();
        AS3_Value_AssignUnsafe(destination, result.object);
        result.Release();
    }
    callback.result.Release();
}
}   // namespace f4m_142402ef0

// @f4 0x142402f90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,4,bool>::Func   as3_marshalling.h:2626
namespace f4m_142402fa0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142402fa0
{
    virtual ~NativeBaseA_142402fa0();
};

struct NativeBaseB_142402fa0
{
    virtual ~NativeBaseB_142402fa0();
};

struct NativeTarget_142402fa0 : NativeBaseA_142402fa0, NativeBaseB_142402fa0
{
};

extern void (NativeTarget_142402fa0::*AS3_ThunkFunc0_Method_13)(bool& result);

struct CallState_142402fa0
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

struct CallArgs_142402fa0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142402fa0* target;  // 0x10
};

struct ResultValue_142402fa0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142402fa0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142402fa0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142402fa0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142402fa0* state;
    ResultSlot_142402fa0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_13(void* self, CallState_142402fa0* state, CallArgs_142402fa0* args, ResultSlot_142402fa0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_13)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142402fa0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142402fa0(flag);
    }
}
}   // namespace f4m_142402fa0

// @f4 0x142403000
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,5,bool>::Func   as3_marshalling.h:2626
namespace f4m_142403010 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142403010
{
    virtual ~NativeBaseA_142403010();
};

struct NativeBaseB_142403010
{
    virtual ~NativeBaseB_142403010();
};

struct NativeTarget_142403010 : NativeBaseA_142403010, NativeBaseB_142403010
{
};

extern void (NativeTarget_142403010::*AS3_ThunkFunc0_Method_14)(bool& result);

struct CallState_142403010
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

struct CallArgs_142403010
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142403010* target;  // 0x10
};

struct ResultValue_142403010
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142403010(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142403010
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142403010 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142403010* state;
    ResultSlot_142403010* out;
    bool result;
};

void AS3_ThunkFunc0_Func_14(void* self, CallState_142403010* state, CallArgs_142403010* args, ResultSlot_142403010* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_14)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142403010* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142403010(flag);
    }
}
}   // namespace f4m_142403010

// @f4 0x142403070
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MultitouchInputMode::MakeClassTraits   as3_obj_ui_multitouchinputmode.cpp:66
namespace f4m_142403080 {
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
extern const ClassInfo AS3_fl_ui_MultitouchInputModeCI;
extern const void* const DAT_142f14360[];
extern const void* const DAT_142f143c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f14360;
    }
    static Pickable<MultitouchInputMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MultitouchInputMode;
}}

namespace Classes { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GESTURE;
    const char* NONE;
    const char* TOUCH_POINT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(ClassTraits::fl_ui::MultitouchInputMode& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f143c0;
        GESTURE = "gesture";
        NONE = "none";
        TOUCH_POINT = "touchPoint";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12258 (TypeInfo "MultitouchInputMode", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MultitouchInputMode> ClassTraits::fl_ui::MultitouchInputMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MultitouchInputMode> ctr(new (mh) MultitouchInputMode(vm, AS3_fl_ui_MultitouchInputModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MultitouchInputMode> itr(static_cast<InstanceTraits::fl_ui::MultitouchInputMode*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_ui_MultitouchInputModeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MultitouchInputMode> cl(new (mh) Classes::fl_ui::MultitouchInputMode(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142403080

// @f4 0x142403180
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuBuiltInItems::MakeClassTraits   as3_obj_ui_contextmenubuiltinitems.cpp:101
namespace f4m_142403190 {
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
extern const ClassInfo AS3_fl_ui_ContextMenuBuiltInItemsCI;
extern const void* const DAT_142f13530[];
extern const void* const DAT_142f134b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f13530;
    }
    static Pickable<ContextMenuBuiltInItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f134b0;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuBuiltInItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12060 (TypeInfo "ContextMenuBuiltInItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuBuiltInItems> ClassTraits::fl_ui::ContextMenuBuiltInItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuBuiltInItems> ctr(new (mh) ContextMenuBuiltInItems(vm, AS3_fl_ui_ContextMenuBuiltInItemsCI));
    Pickable<InstanceTraits::fl_ui::ContextMenuBuiltInItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuBuiltInItems(vm, AS3_fl_ui_ContextMenuBuiltInItemsCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403190

// @f4 0x142403260
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuItem::MakeClassTraits   as3_obj_ui_contextmenuitem.cpp:70
namespace f4m_142403270 {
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
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_ui_ContextMenuItemCI;
extern const void* const DAT_142f13710[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuItem
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuItem(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f13710;
    }
    static Pickable<ContextMenuItem> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuItem;
}}

namespace Classes { namespace fl_ui {
class ContextMenuItem;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12368 (TypeInfo "ContextMenuItem", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuItem> ClassTraits::fl_ui::ContextMenuItem::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuItem> ctr(new (mh) ContextMenuItem(vm, AS3_fl_ui_ContextMenuItemCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::ContextMenuItem> itr(static_cast<InstanceTraits::fl_ui::ContextMenuItem*>(itrMemory ? fl_events_EventDispatcher_ctor_2(itrMemory, vm, AS3_fl_ui_ContextMenuItemCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403270

// @f4 0x142403340
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuClipboardItems::MakeClassTraits   as3_obj_ui_contextmenuclipboarditems.cpp:95
namespace f4m_142403350 {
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
extern const ClassInfo AS3_fl_ui_ContextMenuClipboardItemsCI;
extern const void* const DAT_142f136b0[];
extern const void* const DAT_142f13630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f136b0;
    }
    static Pickable<ContextMenuClipboardItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f13630;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuClipboardItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f120c0 (TypeInfo "ContextMenuClipboardItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuClipboardItems> ClassTraits::fl_ui::ContextMenuClipboardItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuClipboardItems> ctr(new (mh) ContextMenuClipboardItems(vm, AS3_fl_ui_ContextMenuClipboardItemsCI));
    Pickable<InstanceTraits::fl_ui::ContextMenuClipboardItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuClipboardItems(vm, AS3_fl_ui_ContextMenuClipboardItemsCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142403350

// @f4 0x142403420
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>   as3_value.h:712
namespace f4m_142403430 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_142403430

// @f4 0x142403440
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>   as3_value.h:712
namespace f4m_142403450 {
struct ScriptValue
{
    ScriptValue* AS3_Value_op_assign_2(const ScriptValue& source);
};

void AS3_Value_Pick(ScriptValue* value, const ScriptValue& source);

ScriptValue* ScriptValue::AS3_Value_op_assign_2(const ScriptValue& source)
{
    AS3_Value_Pick(this, source);
    return this;
}
}   // namespace f4m_142403450

// @f4 0x142403460
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>   as3_value.h:712
namespace f4m_142403470 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_142403470

// @f4 0x142403490
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>   as3_vm.h:2400
namespace f4m_1424034a0 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1424034a0

// @f4 0x1424034c0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1424034d0 {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char AS3_fl_ui_ContextMenuBuiltInItemsTI[];

void AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void AS3_Value_ReleaseWeakRef(void* a_value);
void AS3_Value_ReleaseInternal(void* a_value);

void GFx_AS3_Convert(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue_1424034d0
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue_1424034d0 value;
    value.type = 0;
    value.objectInterface = 0;
    AS3_Impl_CoerceInternal(a_owner, AS3_fl_ui_ContextMenuBuiltInItemsTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace f4m_1424034d0

// @f4 0x1424035f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu>   as3_value.h:675
namespace f4m_142403600 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403600 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142403600 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_142403600 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142403600

// @f4 0x142403600
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>   as3_value.h:675
namespace f4m_142403610 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403610 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142403610 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_142403610 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142403610

// @f4 0x142403610
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems>   as3_value.h:675
namespace f4m_142403620 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142403620 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142403620 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_142403620 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142403620

// @f4 0x142403620
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>   as3_marshalling.h:2617
namespace f4m_142403630 {
// Scaleform AS3 value (src: Scaleform GFx 4 SDK layout): kind in the low 5 flag bits, weak-reference bit 9.
class AS3Value_142403630
{
public:
    AS3Value_142403630() throw() : flags(0), bonus(0) {}
    ~AS3Value_142403630() throw()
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

extern char AS3_fl_ui_ContextMenuBuiltInItemsTI;   // target type info for the conversion

void AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value_142403630* result, const AS3Value_142403630* source) throw();

// Converts argument index (if present) to the target type and stores the object pointer.
void GFx_AS3_ReadArg(void* vm, uint32_t index, void** result, uint32_t argc, const AS3Value_142403630* argv)
{
    if (argc > index)
    {
        AS3Value_142403630 value;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_ui_ContextMenuBuiltInItemsTI, &value, &argv[index]);
        *result = value.object;
    }
}
}   // namespace f4m_142403630

// @f4 0x142403690
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_ui:   as3_marshalling.h:999
namespace f4m_1424036a0 {
// Scripted value holder: type tag first, then the managing interface and the payload.
struct ScaleformValue
{
    uint32_t type;
    void* objectInterface;
    void* data;
    uint64_t dataAux;

    ScaleformValue() : type(0), objectInterface(0) {}
    int GetKind() const { return type & 0x1f; }
    bool IsDisplayObject() const { return (type >> 9) & 1; }
    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsDisplayObject())
                AS3_Value_ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

    void AS3_Value_ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();
};

class ScaleformMemberName;
extern ScaleformMemberName AS3_fl_ui_ContextMenuBuiltInItemsTI;

struct ScaleformObject
{
    void* unk00;
    void AS3_Impl_CoerceInternal(ScaleformMemberName* name, ScaleformValue* value);
};

struct ValueReader
{
    void* unk00;
    ValueReader* Impl_Coerce_ctor(ScaleformObject* object, void** result);
};

// Reads one member of the object, hands back its payload and releases the value.
ValueReader* ValueReader::Impl_Coerce_ctor(ScaleformObject* object, void** result)
{
    ScaleformValue value;
    object->AS3_Impl_CoerceInternal(&AS3_fl_ui_ContextMenuBuiltInItemsTI, &value);
    *result = value.data;
    value.Release();
    return this;
}
}   // namespace f4m_1424036a0

// @f4 0x142403710
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<   as3_marshalling.h:683
namespace f4m_142403720 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_142403720
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe(void* target, HandleEntry_142403720* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_142403720* entry);

struct TaggedHandle_142403720
{
    HandleEntry_142403720* entry;

    TaggedHandle_142403720(const TaggedHandle_142403720& other) : entry(other.entry) {}

    ~TaggedHandle_142403720()
    {
        HandleEntry_142403720* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_142403720*)((char*)current - 1);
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

struct HandleSink_142403720
{
    HandleSink_142403720* Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_142403720 handle);
};

HandleSink_142403720* HandleSink_142403720::Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_142403720 handle)
{
    AS3_Value_AssignUnsafe(target, handle.entry);
    return this;
}
}   // namespace f4m_142403720

// @f4 0x142403820
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::I   as3_marshalling.h:2268
namespace f4m_142403830 {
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

extern char AS3_fl_ui_ContextMenuBuiltInItemsTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_ui_ContextMenuBuiltInItemsTI, &result, extra);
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
}   // namespace f4m_142403830

// @f4 0x1424038b0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenu::ContextMenu   as3_obj_ui_contextmenu.cpp:170
namespace f4m_1424038c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13890[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenu_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenu_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f13890;
    return this;
}
}   // namespace f4m_1424038c0

// @f4 0x1424038e0
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu::ContextMenu   as3_obj_ui_contextmenu.cpp:148
namespace f4m_1424038f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13810[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenu_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenu_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f13810;
    return this;
}
}   // namespace f4m_1424038f0

// @f4 0x142403910
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::ContextMenu   as3_obj_ui_contextmenu.cpp:58
namespace f4m_142403920 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13770[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenu_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenu_ctor_3()
{
    fl_events_EventDispatcher_ctor_3(this);
    vftable = DAT_142f13770;
    return this;
}
}   // namespace f4m_142403920

// @f4 0x142403940
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuBuiltInItems::ContextMenuBuiltInItems   as3_obj_ui_contextmenubuiltinitems.cpp:94
namespace f4m_142403950 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13530[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenuBuiltInItems_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenuBuiltInItems_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f13530;
    return this;
}
}   // namespace f4m_142403950

// @f4 0x142403970
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems::ContextMenuBuiltInItems   as3_obj_ui_contextmenubuiltinitems.cpp:72
namespace f4m_142403980 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f134b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenuBuiltInItems_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenuBuiltInItems_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f134b0;
    return this;
}
}   // namespace f4m_142403980

// @f4 0x1424039a0
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems::ContextMenuBuiltInItems   as3_obj_ui_contextmenubuiltinitems.cpp:45
namespace f4m_1424039b0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};
extern void* DAT_142f13410[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_ui_ContextMenuBuiltInItems_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f13410;
	apThis->u40 = 0x1010101;
	apThis->u44 = 0x1010101;
	return apThis;
}
}   // namespace f4m_1424039b0

// @f4 0x1424039d0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuClipboardItems::ContextMenuClipboardItems   as3_obj_ui_contextmenuclipboarditems.cpp:88
namespace f4m_1424039e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f136b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenuClipboardItems_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenuClipboardItems_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f136b0;
    return this;
}
}   // namespace f4m_1424039e0

// @f4 0x142403a00
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems::ContextMenuClipboardItems   as3_obj_ui_contextmenuclipboarditems.cpp:66
namespace f4m_142403a10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13630[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_ContextMenuClipboardItems_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_ContextMenuClipboardItems_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f13630;
    return this;
}
}   // namespace f4m_142403a10

// @f4 0x142403a30
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems::ContextMenuClipboardItems   as3_obj_ui_contextmenuclipboarditems.cpp:42
namespace f4m_142403a40 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};
extern void* DAT_142f13590[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_ui_ContextMenuClipboardItems_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f13590;
	apThis->u40 = 0;
	apThis->u44 = 1;
	return apThis;
}
}   // namespace f4m_142403a40

// @f4 0x142403a60
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuItem::ContextMenuItem   as3_obj_ui_contextmenuitem.cpp:63
namespace f4m_142403a70 {
extern const void* const DAT_142f13710[];

void fl_events_EventDispatcher_ctor(void* object);

// Runs the base constructor, then installs the derived vtable.
void* fl_ui_ContextMenuItem_ctor(void* object)
{
    fl_events_EventDispatcher_ctor(object);
    *static_cast<const void* const**>(object) = DAT_142f13710;
    return object;
}
}   // namespace f4m_142403a70

// @f4 0x142403a90
// Scaleform::GFx::AS3::ClassTraits::fl_ui::KeyLocation::KeyLocation   as3_obj_ui_keylocation.cpp:61
namespace f4m_142403aa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13e30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_KeyLocation_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_KeyLocation_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f13e30;
    return this;
}
}   // namespace f4m_142403aa0

// @f4 0x142403ac0
// Scaleform::GFx::AS3::Classes::fl_ui::KeyLocation::KeyLocation   as3_obj_ui_keylocation.cpp:39
namespace f4m_142403ad0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned __int64 u58;
};
extern void* DAT_142f13e90[];
void AS3_Class_ctor(Object* apThis);

Object* fl_ui_KeyLocation_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f13e90;
	apThis->u50 = 1;
	apThis->u54 = 3;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace f4m_142403ad0

// @f4 0x142403b00
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Keyboard::Keyboard   as3_obj_ui_keyboard.cpp:600
namespace f4m_142403b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13ae0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_Keyboard_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_Keyboard_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f13ae0;
    return this;
}
}   // namespace f4m_142403b10

// @f4 0x142403b30
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::Keyboard   as3_obj_ui_keyboard.cpp:280
namespace f4m_142403b40 {
struct KeyboardClass;
struct ClassTraits;
extern void AS3_Class_ctor(KeyboardClass*, ClassTraits*);
extern const void* const DAT_142f13b40[];

struct KeyboardClass {
    const void* dispatch;
    void* runtime;
    void* collectorLinks[2];
    unsigned referenceFlags;
    ClassTraits* traits;
    void* propertyStorage;
    void* scope;
    void* parentClass;
    void* prototype;
    enum { A, ALTERNATE, B, BACKQUOTE, BACKSLASH, BACKSPACE, C, CAPS_LOCK };
    unsigned firstKeyCodes[8];
    const void* characterCodeStrings;
    enum { COMMA, COMMAND, CONTROL, D, DELETE, DOWN, E, END, ENTER, EQUAL, ESCAPE, F, F1, F10, F11, F12, F13, F14, F15, F2, F3, F4, F5, F6, F7, F8, F9, G, H, HOME, I, INSERT, J, K };
    unsigned remainingKeyCodes[34];
    const char* keyNames[72];
    enum { L, LEFT, LEFTBRACKET, M, MINUS, N, NUMBER_0, NUMBER_1, NUMBER_2, NUMBER_3, NUMBER_4, NUMBER_5, NUMBER_6, NUMBER_7, NUMBER_8, NUMBER_9, NUMPAD, NUMPAD_0, NUMPAD_1, NUMPAD_2, NUMPAD_3, NUMPAD_4, NUMPAD_5, NUMPAD_6, NUMPAD_7, NUMPAD_8, NUMPAD_9, NUMPAD_ADD, NUMPAD_DECIMAL, NUMPAD_DIVIDE, NUMPAD_ENTER, NUMPAD_MULTIPLY, NUMPAD_SUBTRACT, O, P, PAGE_DOWN, PAGE_UP, PERIOD, Q, QUOTE, R, RIGHT, RIGHTBRACKET, S, SEMICOLON, SHIFT, SLASH, SPACE };
    unsigned middleKeyCodes[48];
    const char* keyCharacters[72];
    enum { T, TAB, U, UP, V, W, X, Y, Z };
    unsigned lastKeyCodes[9];
    KeyboardClass* fl_ui_Keyboard_ctor(ClassTraits* traits);
};

KeyboardClass* KeyboardClass::fl_ui_Keyboard_ctor(ClassTraits* traits) {
    AS3_Class_ctor(this, traits);
    dispatch = DAT_142f13b40;

    firstKeyCodes[A] = 0x41;
    firstKeyCodes[ALTERNATE] = 0x12;
    firstKeyCodes[B] = 0x42;
    firstKeyCodes[BACKQUOTE] = 0xc0;
    firstKeyCodes[BACKSLASH] = 0xdc;
    firstKeyCodes[BACKSPACE] = 8;
    firstKeyCodes[C] = 0x43;
    firstKeyCodes[CAPS_LOCK] = 0x14;
    characterCodeStrings = 0;
    remainingKeyCodes[COMMA] = 0xbc;
    remainingKeyCodes[COMMAND] = 0xf;
    remainingKeyCodes[CONTROL] = 0x11;
    remainingKeyCodes[D] = 0x44;
    remainingKeyCodes[DELETE] = 0x2e;
    remainingKeyCodes[DOWN] = 0x28;
    remainingKeyCodes[E] = 0x45;
    remainingKeyCodes[END] = 0x23;
    remainingKeyCodes[ENTER] = 0xd;
    remainingKeyCodes[EQUAL] = 0xbb;
    remainingKeyCodes[ESCAPE] = 0x1b;
    remainingKeyCodes[F] = 0x46;
    remainingKeyCodes[F1] = 0x70;
    remainingKeyCodes[F10] = 0x79;
    remainingKeyCodes[F11] = 0x7a;
    remainingKeyCodes[F12] = 0x7b;
    remainingKeyCodes[F13] = 0x7c;
    remainingKeyCodes[F14] = 0x7d;
    remainingKeyCodes[F15] = 0x7e;
    remainingKeyCodes[F2] = 0x71;
    remainingKeyCodes[F3] = 0x72;
    remainingKeyCodes[F4] = 0x73;
    remainingKeyCodes[F5] = 0x74;
    remainingKeyCodes[F6] = 0x75;
    remainingKeyCodes[F7] = 0x76;
    remainingKeyCodes[F8] = 0x77;
    remainingKeyCodes[F9] = 0x78;
    remainingKeyCodes[G] = 0x47;
    remainingKeyCodes[H] = 0x48;
    remainingKeyCodes[HOME] = 0x24;
    remainingKeyCodes[I] = 0x49;
    remainingKeyCodes[INSERT] = 0x2d;
    remainingKeyCodes[J] = 0x4a;
    remainingKeyCodes[K] = 0x4b;

    keyNames[0] = "Begin";
    keyNames[1] = "Break";
    keyNames[2] = "ClrDsp";
    keyNames[3] = "ClrLn";
    keyNames[4] = "Delete";
    keyNames[5] = "DelChr";
    keyNames[6] = "DelLn";
    keyNames[7] = "Down";
    keyNames[8] = "End";
    keyNames[9] = "Exec";
    keyNames[10] = "F1";
    keyNames[11] = "F10";
    keyNames[12] = "F11";
    keyNames[13] = "F12";
    keyNames[14] = "F13";
    keyNames[15] = "F14";
    keyNames[16] = "F15";
    keyNames[17] = "F16";
    keyNames[18] = "F17";
    keyNames[19] = "F18";
    keyNames[20] = "F19";
    keyNames[21] = "F2";
    keyNames[22] = "F20";
    keyNames[23] = "F21";
    keyNames[24] = "F22";
    keyNames[25] = "F23";
    keyNames[26] = "F24";
    keyNames[27] = "F25";
    keyNames[28] = "F26";
    keyNames[29] = "F27";
    keyNames[30] = "F28";
    keyNames[31] = "F29";
    keyNames[32] = "F3";
    keyNames[33] = "F30";
    keyNames[34] = "F31";
    keyNames[35] = "F32";
    keyNames[36] = "F33";
    keyNames[37] = "F34";
    keyNames[38] = "F35";
    keyNames[39] = "F4";
    keyNames[40] = "F5";
    keyNames[41] = "F6";
    keyNames[42] = "F7";
    keyNames[43] = "F8";
    keyNames[44] = "F9";
    keyNames[45] = "Find";
    keyNames[46] = "Help";
    keyNames[47] = "Home";
    keyNames[48] = "Insert";
    keyNames[49] = "InsChr";
    keyNames[50] = "InsLn";
    keyNames[51] = "Left";
    keyNames[52] = "Menu";
    keyNames[53] = "ModeSw";
    keyNames[54] = "Next";
    keyNames[55] = "PgDn";
    keyNames[56] = "PgUp";
    keyNames[57] = "Pause";
    keyNames[58] = "Prev";
    keyNames[59] = "Print";
    keyNames[60] = "PrntScrn";
    keyNames[61] = "Redo";
    keyNames[62] = "Reset";
    keyNames[63] = "Right";
    keyNames[64] = "ScrlLck";
    keyNames[65] = "Select";
    keyNames[66] = "Stop";
    keyNames[67] = "SysReq";
    keyNames[68] = "Sys";
    keyNames[69] = "Undo";
    keyNames[70] = "Up";
    keyNames[71] = "User";

    middleKeyCodes[L] = 0x4c;
    middleKeyCodes[LEFT] = 0x25;
    middleKeyCodes[LEFTBRACKET] = 0xdb;
    middleKeyCodes[M] = 0x4d;
    middleKeyCodes[MINUS] = 0xbd;
    middleKeyCodes[N] = 0x4e;
    middleKeyCodes[NUMBER_0] = 0x30;
    middleKeyCodes[NUMBER_1] = 0x31;
    middleKeyCodes[NUMBER_2] = 0x32;
    middleKeyCodes[NUMBER_3] = 0x33;
    middleKeyCodes[NUMBER_4] = 0x34;
    middleKeyCodes[NUMBER_5] = 0x35;
    middleKeyCodes[NUMBER_6] = 0x36;
    middleKeyCodes[NUMBER_7] = 0x37;
    middleKeyCodes[NUMBER_8] = 0x38;
    middleKeyCodes[NUMBER_9] = 0x39;
    middleKeyCodes[NUMPAD] = 0x15;
    middleKeyCodes[NUMPAD_0] = 0x60;
    middleKeyCodes[NUMPAD_1] = 0x61;
    middleKeyCodes[NUMPAD_2] = 0x62;
    middleKeyCodes[NUMPAD_3] = 0x63;
    middleKeyCodes[NUMPAD_4] = 0x64;
    middleKeyCodes[NUMPAD_5] = 0x65;
    middleKeyCodes[NUMPAD_6] = 0x66;
    middleKeyCodes[NUMPAD_7] = 0x67;
    middleKeyCodes[NUMPAD_8] = 0x68;
    middleKeyCodes[NUMPAD_9] = 0x69;
    middleKeyCodes[NUMPAD_ADD] = 0x6b;
    middleKeyCodes[NUMPAD_DECIMAL] = 0x6e;
    middleKeyCodes[NUMPAD_DIVIDE] = 0x6f;
    middleKeyCodes[NUMPAD_ENTER] = 0x6c;
    middleKeyCodes[NUMPAD_MULTIPLY] = 0x6a;
    middleKeyCodes[NUMPAD_SUBTRACT] = 0x6d;
    middleKeyCodes[O] = 0x4f;
    middleKeyCodes[P] = 0x50;
    middleKeyCodes[PAGE_DOWN] = 0x22;
    middleKeyCodes[PAGE_UP] = 0x21;
    middleKeyCodes[PERIOD] = 0xbe;
    middleKeyCodes[Q] = 0x51;
    middleKeyCodes[QUOTE] = 0xde;
    middleKeyCodes[R] = 0x52;
    middleKeyCodes[RIGHT] = 0x27;
    middleKeyCodes[RIGHTBRACKET] = 0xdd;
    middleKeyCodes[S] = 0x53;
    middleKeyCodes[SEMICOLON] = 0xba;
    middleKeyCodes[SHIFT] = 0x10;
    middleKeyCodes[SLASH] = 0xbf;
    middleKeyCodes[SPACE] = 0x20;

    keyCharacters[0] = "\xef\x9c\xaa";
    keyCharacters[1] = "\xef\x9c\xb2";
    keyCharacters[2] = "\xef\x9c\xba";
    keyCharacters[3] = "\xef\x9c\xb9";
    keyCharacters[4] = "\xef\x9c\xa8";
    keyCharacters[5] = "\xef\x9c\xbe";
    keyCharacters[6] = "\xef\x9c\xbc";
    keyCharacters[7] = "\xef\x9c\x81";
    keyCharacters[8] = "\xef\x9c\xab";
    keyCharacters[9] = "\xef\x9d\x82";
    keyCharacters[10] = "\xef\x9c\x84";
    keyCharacters[11] = "\xef\x9c\x8d";
    keyCharacters[12] = "\xef\x9c\x8e";
    keyCharacters[13] = "\xef\x9c\x8f";
    keyCharacters[14] = "\xef\x9c\x90";
    keyCharacters[15] = "\xef\x9c\x91";
    keyCharacters[16] = "\xef\x9c\x92";
    keyCharacters[17] = "\xef\x9c\x93";
    keyCharacters[18] = "\xef\x9c\x94";
    keyCharacters[19] = "\xef\x9c\x95";
    keyCharacters[20] = "\xef\x9c\x96";
    keyCharacters[21] = "\xef\x9c\x85";
    keyCharacters[22] = "\xef\x9c\x97";
    keyCharacters[23] = "\xef\x9c\x98";
    keyCharacters[24] = "\xef\x9c\x99";
    keyCharacters[25] = "\xef\x9c\x9a";
    keyCharacters[26] = "\xef\x9c\x9b";
    keyCharacters[27] = "\xef\x9c\x9c";
    keyCharacters[28] = "\xef\x9c\x9d";
    keyCharacters[29] = "\xef\x9c\x9e";
    keyCharacters[30] = "\xef\x9c\x9f";
    keyCharacters[31] = "\xef\x9c\xa0";
    keyCharacters[32] = "\xef\x9c\x86";
    keyCharacters[33] = "\xef\x9c\xa1";
    keyCharacters[34] = "\xef\x9c\xa2";
    keyCharacters[35] = "\xef\x9c\xa3";
    keyCharacters[36] = "\xef\x9c\xa4";
    keyCharacters[37] = "\xef\x9c\xa5";
    keyCharacters[38] = "\xef\x9c\xa6";
    keyCharacters[39] = "\xef\x9c\x87";
    keyCharacters[40] = "\xef\x9c\x88";
    keyCharacters[41] = "\xef\x9c\x89";
    keyCharacters[42] = "\xef\x9c\x8a";
    keyCharacters[43] = "\xef\x9c\x8b";
    keyCharacters[44] = "\xef\x9c\x8c";
    keyCharacters[45] = "\xef\x9d\x85";
    keyCharacters[46] = "\xef\x9d\x86";
    keyCharacters[47] = "\xef\x9c\xa9";
    keyCharacters[48] = "\xef\x9c\xa7";
    keyCharacters[49] = "\xef\x9c\xbd";
    keyCharacters[50] = "\xef\x9c\xbb";
    keyCharacters[51] = "\xef\x9c\x82";
    keyCharacters[52] = "\xef\x9c\xb5";
    keyCharacters[53] = "\xef\x9d\x87";
    keyCharacters[54] = "\xef\x9d\x80";
    keyCharacters[55] = "\xef\x9c\xad";
    keyCharacters[56] = "\xef\x9c\xac";
    keyCharacters[57] = "\xef\x9c\xb0";
    keyCharacters[58] = "\xef\x9c\xbf";
    keyCharacters[59] = "\xef\x9c\xb8";
    keyCharacters[60] = "\xef\x9c\xae";
    keyCharacters[61] = "\xef\x9d\x84";
    keyCharacters[62] = "\xef\x9c\xb3";
    keyCharacters[63] = "\xef\x9c\x83";
    keyCharacters[64] = "\xef\x9c\xaf";
    keyCharacters[65] = "\xef\x9d\x81";
    keyCharacters[66] = "\xef\x9c\xb4";
    keyCharacters[67] = "\xef\x9c\xb1";
    keyCharacters[68] = "\xef\x9c\xb7";
    keyCharacters[69] = "\xef\x9d\x83";
    keyCharacters[70] = "\xef\x9c\x80";
    keyCharacters[71] = "\xef\x9c\xb6";

    lastKeyCodes[T] = 0x54;
    lastKeyCodes[TAB] = 9;
    lastKeyCodes[U] = 0x55;
    lastKeyCodes[UP] = 0x26;
    lastKeyCodes[V] = 0x56;
    lastKeyCodes[W] = 0x57;
    lastKeyCodes[X] = 0x58;
    lastKeyCodes[Y] = 0x59;
    lastKeyCodes[Z] = 0x5a;
    return this;
}
}   // namespace f4m_142403b40

// @f4 0x142404700
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Mouse::Mouse   as3_obj_ui_mouse.cpp:129
namespace f4m_142404710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13f60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_Mouse_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_Mouse_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f13f60;
    return this;
}
}   // namespace f4m_142404710

// @f4 0x142404730
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::Mouse   as3_obj_ui_mouse.cpp:36
namespace f4m_142404740 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13fc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_Mouse_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_Mouse_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f13fc0;
    return this;
}
}   // namespace f4m_142404740

// @f4 0x142404760
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::MouseCursor   as3_obj_ui_mousecursor.cpp:63
namespace f4m_142404770 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f140e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_MouseCursor_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_MouseCursor_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f140e0;
    return this;
}
}   // namespace f4m_142404770

// @f4 0x142404790
// Scaleform::GFx::AS3::Classes::fl_ui::MouseCursor::MouseCursor   as3_obj_ui_mousecursor.cpp:40
namespace f4m_1424047a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
	void** pVtable70;
};
extern void* DAT_142f14140[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142eb3fa0[];
extern void* DAT_142ca0dd4[];
extern void* DAT_142eb3fa8[];
extern void* DAT_142eb3fb0[];
extern void* DAT_142eb3fb8[];

Object* fl_ui_MouseCursor_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f14140;
	apThis->pVtable50 = DAT_142eb3fa0;
	apThis->pVtable58 = DAT_142ca0dd4;
	apThis->pVtable60 = DAT_142eb3fa8;
	apThis->pVtable68 = DAT_142eb3fb0;
	apThis->pVtable70 = DAT_142eb3fb8;
	return apThis;
}
}   // namespace f4m_1424047a0

// @f4 0x1424047f0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Multitouch::Multitouch   as3_obj_ui_multitouch.cpp:168
namespace f4m_142404800 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14210[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_Multitouch_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_Multitouch_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f14210;
    return this;
}
}   // namespace f4m_142404800

// @f4 0x142404820
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::Multitouch   as3_obj_ui_multitouch.cpp:37
namespace f4m_142404830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14270[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_Multitouch_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_Multitouch_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f14270;
    return this;
}
}   // namespace f4m_142404830

// @f4 0x142404850
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MultitouchInputMode::MultitouchInputMode   as3_obj_ui_multitouchinputmode.cpp:59
namespace f4m_142404860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14360[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_ui_MultitouchInputMode_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_ui_MultitouchInputMode_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f14360;
    return this;
}
}   // namespace f4m_142404860

// @f4 0x142404880
// Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode::MultitouchInputMode   as3_obj_ui_multitouchinputmode.cpp:38
namespace f4m_142404890 {
extern "C" void AS3_Class_ctor(void* self);
extern "C" void* DAT_142f143c0;
extern "C" const char DAT_142f14348[];
extern "C" const char DAT_142c9c200[];
extern "C" const char DAT_142f14338[];

extern "C" void* fl_ui_MultitouchInputMode_ctor_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AS3_Class_ctor(self);
    *reinterpret_cast<void**>(p) = &DAT_142f143c0;
    *reinterpret_cast<const char**>(p + 0x50) = DAT_142f14348;
    *reinterpret_cast<const char**>(p + 0x58) = DAT_142c9c200;
    *reinterpret_cast<const char**>(p + 0x60) = DAT_142f14338;
    return self;
}
}   // namespace f4m_142404890

// @f4 0x142404900
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui   as3_marshalling.h:2156
namespace f4m_142404910 {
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
}   // namespace f4m_142404910

// @f4 0x1424049b0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenu::~ContextMenu
namespace f4m_1424049c0 {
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

void fl_ui_ContextMenu_dtor(Host* self) {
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
}   // namespace f4m_1424049c0

// @f4 0x142404a30
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuBuiltInItems::~ContextMenuBuiltInItems
namespace f4m_142404a40 {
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

void fl_ui_ContextMenuBuiltInItems_dtor(Host* self) {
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
}   // namespace f4m_142404a40

// @f4 0x142404ab0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuClipboardItems::~ContextMenuClipboardItems
namespace f4m_142404ac0 {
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

void fl_ui_ContextMenuClipboardItems_dtor(Host* self) {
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
}   // namespace f4m_142404ac0

// @f4 0x142404b30
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuItem::~ContextMenuItem
namespace f4m_142404b40 {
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

void fl_ui_ContextMenuItem_dtor(Host* self) {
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
}   // namespace f4m_142404b40

// @f4 0x142404b90
// Scaleform::GFx::AS3::ClassTraits::fl_ui::KeyLocation::~KeyLocation
namespace f4m_142404ba0 {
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

void fl_ui_KeyLocation_dtor(Host* self) {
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
}   // namespace f4m_142404ba0

// @f4 0x142404c00
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Keyboard::~Keyboard
namespace f4m_142404c10 {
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

void fl_ui_Keyboard_dtor(Host* self) {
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
}   // namespace f4m_142404c10

// @f4 0x142404c60
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::~Keyboard
namespace f4m_142404c70 {
extern "C" void AS3_Class_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);

struct Cls_142404c70 {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" void fl_ui_Keyboard_dtor_2(Cls_142404c70* self)
{
    void* p = self->ptr70;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr70 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3FFFFF) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Class_dtor(self);
}
}   // namespace f4m_142404c70

// @f4 0x142404cb0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Mouse::~Mouse
namespace f4m_142404cc0 {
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

void fl_ui_Mouse_dtor(Host* self) {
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
}   // namespace f4m_142404cc0

// @f4 0x142404d20
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::~MouseCursor
namespace f4m_142404d30 {
// fl_ui_MouseCursor_dtor: Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::~MouseCursor
// src: PDB 1.10.155

// Scaleform::GFx::AS3::Traits::~Traits
extern "C" __int64 AS3_Traits_dtor(__int64);

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);

// Stand-in for the Traits object with refcount at offset 0x20
struct ScaleformTraits {
    char pad[0x20];
    unsigned int RefCount;
    char pad2[0x100 - 0x24]; // size doesn't matter, just for offset
};

// Stand-in for the class containing ITraits at offset 0xc8
struct MouseCursor {
    char pad[0xC8];
    ScaleformTraits* ITraits_pObject;
};

void fl_ui_MouseCursor_dtor(MouseCursor* cursor) {
    ScaleformTraits* pObject = cursor->ITraits_pObject;
    if (pObject != nullptr) {
        if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
            cursor->ITraits_pObject = reinterpret_cast<ScaleformTraits*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            AS3_Traits_dtor(reinterpret_cast<__int64>(cursor));
            return;
        }
        unsigned int RefCount = pObject->RefCount;
        if ((RefCount & 0x3FFFFF) != 0) {
            pObject->RefCount = RefCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pObject);
        }
    }
    AS3_Traits_dtor(reinterpret_cast<__int64>(cursor));
}
}   // namespace f4m_142404d30

// @f4 0x142404d90
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Multitouch::~Multitouch
namespace f4m_142404da0 {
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

void fl_ui_Multitouch_dtor(Host* self) {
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
}   // namespace f4m_142404da0

// @f4 0x142404e00
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MultitouchInputMode::~MultitouchInputMode
namespace f4m_142404e10 {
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

void fl_ui_MultitouchInputMode_dtor(Host* self) {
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
}   // namespace f4m_142404e10

// @f4 0x142404e70
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenu::`scalar deleting destructor'
namespace f4m_142404e80 {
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
Object* fl_ui_ContextMenu_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142404e80

// @f4 0x142404ee0
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu::`scalar deleting destructor'
namespace f4m_142404ef0 {
// Owner deleting destructor: releases the owner's resources and, when bit 0 of the flags is set, frees it to the heap
// at Scaleform_Memory_pGlobalHeap.  src: symbol map (Owner::ReleaseResources)

class IMemoryHeap
{
public:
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* a_memory);  // 60
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

class Owner
{
public:
	void ReleaseResources();
	Owner* fl_ui_ContextMenu_scalar_deleting_destructor_2(uint32_t a_flags);
};

Owner* Owner::fl_ui_ContextMenu_scalar_deleting_destructor_2(uint32_t a_flags)
{
	ReleaseResources();
	if (a_flags & 1)
		Scaleform_Memory_pGlobalHeap->Free(this);
	return this;
}
}   // namespace f4m_142404ef0

// @f4 0x142404f20
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::`scalar deleting destructor'
namespace f4m_142404f30 {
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
void fl_events_EventDispatcher_dtor(void* apThis);

void* fl_ui_ContextMenu_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	fl_events_EventDispatcher_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142404f30

// @f4 0x142404f60
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuBuiltInItems::`scalar deleting destructor'
namespace f4m_142404f70 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);
extern "C" void AS3_Traits_dtor(void* self);

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* Scaleform_Memory_pGlobalHeap;

// The reference-counted object reached through the tagged slot.  src: reasoned name
struct RefCounted {
    char pad00[0x20];
    uint32_t count;  // 0x20
};

// The object that owns the tagged reference slot.  src: reasoned name
struct PackageDataOwner {
    char pad00[0xc8];
    void* slot;  // 0xc8
};

// Releases the tagged reference, destroys the object and frees its storage when asked.  src: reasoned name
PackageDataOwner* PackageDataOwner_Destroy(PackageDataOwner* self, unsigned int flags)
{
    void* tagged = self->slot;
    if (tagged != NULL) {
        if (((uintptr_t)tagged & 1) != 0) {
            self->slot = (void*)((uintptr_t)tagged - 1);
        } else {
            RefCounted* object = (RefCounted*)tagged;
            if ((object->count & 0x3fffff) != 0) {
                object->count = object->count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }

    AS3_Traits_dtor(self);

    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace f4m_142404f70

// @f4 0x142404fd0
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems::`scalar deleting destructor'
namespace f4m_142404fe0 {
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
void* Owner_Destroy_142404fe0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142404fe0

// @f4 0x142405010
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems::`scalar deleting destructor'
namespace f4m_142405020 {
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

void* fl_ui_ContextMenuBuiltInItems_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405020

// @f4 0x142405050
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuClipboardItems::`scalar deleting destructor'
namespace f4m_142405060 {
class Allocator_142405060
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

extern Allocator_142405060* Scaleform_Memory_pGlobalHeap;

struct Shared_142405060
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void AS3_RefCountBaseGC_ReleaseInternal(Shared_142405060* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_142405060 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* fl_ui_ContextMenuClipboardItems_scalar_deleting_destructor(uint32_t flags);

    Shared_142405060* shared;   // 0xC8
};

void* Obj_142405060::fl_ui_ContextMenuClipboardItems_scalar_deleting_destructor(uint32_t flags)
{
    Shared_142405060* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_142405060*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142405060

// @f4 0x1424050c0
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems::`scalar deleting destructor'
namespace f4m_1424050d0 {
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
void* Owner_Destroy_1424050d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424050d0

// @f4 0x142405100
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuClipboardItems::`scalar deleting destructor'
namespace f4m_142405110 {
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

void* fl_ui_ContextMenuClipboardItems_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405110

// @f4 0x142405140
// Scaleform::GFx::AS3::ClassTraits::fl_ui::ContextMenuItem::`scalar deleting destructor'
namespace f4m_142405150 {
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
Object* fl_ui_ContextMenuItem_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142405150

// @f4 0x1424051b0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::KeyLocation::`scalar deleting destructor'
namespace f4m_1424051c0 {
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
Object* fl_ui_KeyLocation_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424051c0

// @f4 0x142405220
// Scaleform::GFx::AS3::Classes::fl_ui::KeyLocation::`scalar deleting destructor'
namespace f4m_142405230 {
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

void* fl_ui_KeyLocation_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405230

// @f4 0x142405260
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Keyboard::`scalar deleting destructor'
namespace f4m_142405270 {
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
Object* fl_ui_Keyboard_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142405270

// @f4 0x1424052d0
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::`scalar deleting destructor'
namespace f4m_1424052e0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject1424052e0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject1424052e0* object);

// The allocator; slot 12 frees an object.
struct Allocator1424052e0 {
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
extern Allocator1424052e0* Scaleform_Memory_pGlobalHeap;

struct Object1424052e0 {
    char pad00[0x70];
    uintptr_t gcObject;  // 70 (bit 0 set: tagged, not owned)

    Object1424052e0* fl_ui_Keyboard_scalar_deleting_destructor_2(uint32_t flags);
};
// Base class destructor.
void AS3_Class_dtor(Object1424052e0* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object1424052e0* Object1424052e0::fl_ui_Keyboard_scalar_deleting_destructor_2(uint32_t flags)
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
            GcObject1424052e0* object = reinterpret_cast<GcObject1424052e0*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    AS3_Class_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1424052e0

// @f4 0x142405340
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Mouse::`scalar deleting destructor'
namespace f4m_142405350 {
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
Object* fl_ui_Mouse_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142405350

// @f4 0x1424053b0
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::`scalar deleting destructor'
namespace f4m_1424053c0 {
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

void* fl_ui_Mouse_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424053c0

// @f4 0x1424053f0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::`scalar deleting destructor'
namespace f4m_142405400 {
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
Object* fl_ui_MouseCursor_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142405400

// @f4 0x142405460
// Scaleform::GFx::AS3::Classes::fl_ui::MouseCursor::`scalar deleting destructor'
namespace f4m_142405470 {
// Forward declarations

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void AS3_Class_dtor(void *thisptr); // Scaleform::GFx::AS3::Class::~Class // src: PDB 1.10.155

// Scalar deleting destructor for Scaleform::GFx::AS3::Classes::fl_ui::MouseCursor // src: PDB 1.10.155
void *fl_ui_MouseCursor_scalar_deleting_destructor_2(void *thisptr, int doFree)
{
    AS3_Class_dtor(thisptr);
    if (doFree & 1)
    {
        void **heap = (void **)Scaleform_Memory_pGlobalHeap;
        void **vtable = (void **)*heap;
        ((void(*)(void *, void *))vtable[0xC])(heap, thisptr);
    }
    return thisptr;
}
}   // namespace f4m_142405470

// @f4 0x1424054a0
// Scaleform::GFx::AS3::ClassTraits::fl_ui::Multitouch::`scalar deleting destructor'
namespace f4m_1424054b0 {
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
Object* fl_ui_Multitouch_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1424054b0

// @f4 0x142405510
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::`scalar deleting destructor'
namespace f4m_142405520 {
struct ResourceNode;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[12])();
    void (*free)(ScaleformHeap* heap, void* storage);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(ResourceNode* node);

ResourceNode* fl_ui_Multitouch_scalar_deleting_destructor_2(ResourceNode* node, uint32_t flags)
{
    AS3_Class_dtor(node);
    if (flags & 1)
    {
        ScaleformHeap* heap = Scaleform_Memory_pGlobalHeap;
        heap->dispatch->free(heap, node);
    }
    return node;
}
}   // namespace f4m_142405520

// @f4 0x142405550
// Scaleform::GFx::AS3::ClassTraits::fl_ui::MultitouchInputMode::`scalar deleting destructor'
namespace f4m_142405560 {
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
Object* fl_ui_MultitouchInputMode_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142405560

// @f4 0x1424055c0
// Scaleform::GFx::AS3::Classes::fl_ui::MultitouchInputMode::`scalar deleting destructor'
namespace f4m_1424055d0 {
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

void* fl_ui_MultitouchInputMode_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424055d0

// @f4 0x142405690
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu::MakeInstance   as3_obj_ui_contextmenu.h:164
namespace f4m_1424056a0 {
extern unsigned char DAT_142f13770[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_ui_ContextMenu_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_events_EventDispatcher_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f13770;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1424056a0

// @f4 0x142405700
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems::MakeInstance   as3_obj_ui_contextmenubuiltinitems.h:117
namespace f4m_142405710 {
uint64_t AS3_Traits_Alloc(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f13410[];

uint64_t fl_ui_ContextMenuBuiltInItems_MakeInstance(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2, arg2, arg3, arg4);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x1010101;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f13410);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x1010101;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142405710

// @f4 0x142405780
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems::MakeInstance   as3_obj_ui_contextmenuclipboarditems.h:114
namespace f4m_142405790 {
uint64_t AS3_Traits_Alloc(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f13590[];

uint64_t fl_ui_ContextMenuClipboardItems_MakeInstance(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2, arg2, arg3, arg4);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f13590);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x44) = 1;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142405790

// @f4 0x142405800
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenu::MakeObject   as3_obj_ui_contextmenu.cpp:155
namespace f4m_142405810 {
extern unsigned char DAT_142f13770[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_ui_ContextMenu_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_EventDispatcher_ctor_3(created, source);
        created->unknown000 = DAT_142f13770;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_142405810

// @f4 0x142405860
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuBuiltInItems::MakeObject   as3_obj_ui_contextmenubuiltinitems.cpp:79
namespace f4m_142405870 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};

extern char DAT_142f13410[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_ui_ContextMenuBuiltInItems_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->u40 = 0x1010101;
	r0->p0 = DAT_142f13410;
	r0->u44 = 0x1010101;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_142405870

// @f4 0x1424058d0
// Scaleform::GFx::AS3::InstanceTraits::fl_ui::ContextMenuClipboardItems::MakeObject   as3_obj_ui_contextmenuclipboarditems.cpp:73
namespace f4m_1424058e0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};

extern char DAT_142f13590[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_ui_ContextMenuClipboardItems_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f13590;
	r0->u44 = 1;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_1424058e0

// @f4 0x142405970
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::builtInItemsGet   as3_obj_ui_contextmenu.cpp:110
namespace f4m_142405980 {
extern char DAT_142f138f0[];

struct Dummy_142405980
{
    void* p;
};

class Target_142405980
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405980
{
    char pad0[0x20];
    Target_142405980* target;     // 0x20
};

struct Movie_142405980
{
    char pad0[0x80];
    Holder_142405980* holder;     // 0x80
};

struct Menu_142405980
{
    char pad0[0x28];
    Movie_142405980* movie;       // 0x28
};

void AS3_VM_constructBuiltinObject(Holder_142405980* holder, Dummy_142405980* result, void* out, const char* name, uint32_t a, void* b);

void* fl_ui_ContextMenu_builtInItemsGet(Menu_142405980* self, void* out)
{
    *(void**)out = 0;
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405980 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
    return out;
}
}   // namespace f4m_142405980

// @f4 0x1424059f0
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::builtInItemsGet   as3_obj_ui_contextmenu.cpp:64
namespace f4m_142405a00 {
extern char DAT_142f138f0[];

struct Dummy_142405a00
{
    void* p;
};

class Target_142405a00
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405a00
{
    char pad0[0x20];
    Target_142405a00* target;     // 0x20
};

struct Movie_142405a00
{
    char pad0[0x80];
    Holder_142405a00* holder;     // 0x80
};

struct Menu_142405a00
{
    char pad0[0x28];
    Movie_142405a00* movie;       // 0x28
};

void AS3_VM_constructBuiltinObject(Holder_142405a00* holder, Dummy_142405a00* result, void* out, const char* name, uint32_t a, void* b);

void fl_ui_ContextMenu_builtInItemsGet_2(Menu_142405a00* self, void* out)
{
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405a00 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
}
}   // namespace f4m_142405a00

// @f4 0x142405a60
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::builtInItemsSet   as3_obj_ui_contextmenu.cpp:73
namespace f4m_142405a70 {
struct Log_142405a70
{
    virtual ~Log_142405a70();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405a70 { unsigned char unknown[0x20]; Log_142405a70* log; };
struct Runtime_142405a70 { unsigned char unknown[0x80]; Services_142405a70* services; };
struct Binding_142405a70 { unsigned char unknown[0x28]; Runtime_142405a70* runtime; };
extern const char DAT_142f13960[];

void fl_ui_ContextMenu_builtInItemsSet(const Binding_142405a70* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13960);
}
}   // namespace f4m_142405a70

// @f4 0x142405a90
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::capsLockGet   as3_obj_ui_keyboard.cpp:285
namespace f4m_142405aa0 {
extern "C" void GFx_KeyboardState_GetKeyModifiers(void* self, uint8_t* out);

extern "C" void fl_ui_Keyboard_capsLockGet(void* self, uint8_t* out)
{
    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x2D0);
    uint8_t* d = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x10)) + 0x2230;
    uint8_t result;
    GFx_KeyboardState_GetKeyModifiers(d, &result);
    *out = (result >> 3) & 1;
}
}   // namespace f4m_142405aa0

// @f4 0x142405ae0
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::clone   as3_obj_ui_contextmenu.cpp:95
namespace f4m_142405af0 {
struct Log_142405af0
{
    virtual ~Log_142405af0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405af0 { unsigned char unknown[0x20]; Log_142405af0* log; };
struct Runtime_142405af0 { unsigned char unknown[0x80]; Services_142405af0* services; };
struct Binding_142405af0 { unsigned char unknown[0x28]; Runtime_142405af0* runtime; };
extern const char DAT_142f13a48[];

void fl_ui_ContextMenu_clone(const Binding_142405af0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a48);
}
}   // namespace f4m_142405af0

// @f4 0x142405b10
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::cursorGet   as3_obj_ui_mouse.cpp:50
namespace f4m_142405b20 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142405b20;
struct Object2_142405b20;
struct Object3_142405b20;

struct Object_142405b20
{
    uint8_t pad0[0x28];
    Object2_142405b20* m28; // +0x28
};

struct Object2_142405b20
{
    uint8_t pad0[0x80];
    Object3_142405b20* m80; // +0x80
};

struct Object3_142405b20
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void AS3_MovieRoot_GetMouseCursorType(void*, void*, int);

void fl_ui_Mouse_cursorGet(Object_142405b20* apArg1, void* apArg2)
{
    AS3_MovieRoot_GetMouseCursorType(apArg1->m28->m80->m2d0, apArg2, 0);
}
}   // namespace f4m_142405b20

// @f4 0x142405b30
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::cursorSet   as3_obj_ui_mouse.cpp:41
namespace f4m_142405b40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142405b40;
struct Object2_142405b40;
struct Object3_142405b40;

struct Object_142405b40
{
    uint8_t pad0[0x28];
    Object2_142405b40* m28; // +0x28
};

struct Object2_142405b40
{
    uint8_t pad0[0x80];
    Object3_142405b40* m80; // +0x80
};

struct Object3_142405b40
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void AS3_MovieRoot_SetMouseCursorType(void*, void*, int);

void fl_ui_Mouse_cursorSet(Object_142405b40* apArg1, void* apArg2, void* apArg3)
{
    AS3_MovieRoot_SetMouseCursorType(apArg1->m28->m80->m2d0, apArg3, 0);
}
}   // namespace f4m_142405b40

// @f4 0x142405b50
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::customItemsGet   as3_obj_ui_contextmenu.cpp:116
namespace f4m_142405b60 {
struct Self;
struct Result;
void fl_ui_ContextMenu_customItemsGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_ui_ContextMenu_customItemsGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_ui_ContextMenu_customItemsGet(self, out);
    return out;
}
}   // namespace f4m_142405b60

// @f4 0x142405b70
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::customItemsGet   as3_obj_ui_contextmenu.cpp:80
namespace f4m_142405b80 {
struct Object_142405b80;
struct Object2_142405b80;
struct Object3_142405b80;
struct Object4_142405b80;
struct Object5_142405b80;
struct Object6_142405b80;
struct Object7_142405b80;

struct Object_142405b80
{
    uint8_t pad0[0x28];
    Object2_142405b80* m28; 
};

struct Object2_142405b80
{
    uint8_t pad0[0x80];
    Object6_142405b80* m80; 
};

struct Object3_142405b80
{
    Object5_142405b80* m0; 
};

struct Object4_142405b80
{
    void* m0; 
};

struct Object5_142405b80
{
    uint8_t pad0[0x20];
    int m20; 
};

struct Object6_142405b80
{
    uint8_t pad0[0x20];
    Object7_142405b80* m20; 
};

struct Object7_142405b80
{
    virtual void unk0();
    virtual void unk8(int, const char*);
};

Object4_142405b80* AS3_VM_MakeArray(void*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

extern char DAT_142f139b0[];

void fl_ui_ContextMenu_customItemsGet(Object_142405b80* apArg1, Object3_142405b80* apArg2)
{
    Object2_142405b80* first28 = apArg1->m28;
    Object6_142405b80* first80 = first28->m80;
    Object4_142405b80* result;
    {
        __int64 tmp;
        result = (Object4_142405b80*)(AS3_VM_MakeArray(first80, &tmp));
    }
    void* value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                apArg2->m0 = (Object5_142405b80*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = result->m0;
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value4 = apArg2->m0;
                    void* value5 = result->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object5_142405b80*)value9;
        value10 = value9;
    }
    apArg1->m28->m80->m20->unk8(2, DAT_142f139b0);
}
}   // namespace f4m_142405b80

// @f4 0x142405c00
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::customItemsSet   as3_obj_ui_contextmenu.cpp:88
namespace f4m_142405c10 {
struct Log_142405c10
{
    virtual ~Log_142405c10();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405c10 { unsigned char unknown[0x20]; Log_142405c10* log; };
struct Runtime_142405c10 { unsigned char unknown[0x80]; Services_142405c10* services; };
struct Binding_142405c10 { unsigned char unknown[0x28]; Runtime_142405c10* runtime; };
extern const char DAT_142f13a00[];

void fl_ui_ContextMenu_customItemsSet(const Binding_142405c10* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a00);
}
}   // namespace f4m_142405c10

// @f4 0x142405c30
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::hide   as3_obj_ui_mouse.cpp:59
namespace f4m_142405c40 {
// src: reasoned names for the state entries whose purposes are not yet known.
struct Reference {
    void* object;
};

struct EventPayload {
    void* target;
};

struct Event {
    Event(uint32_t eventType) : handled(false), payload() { type = eventType; }
    uint32_t type;
    bool handled;
    EventPayload payload;
};

struct EventSink {
    virtual void Reserved() = 0;
    virtual void Dispatch(void* owner, Event* event) = 0;
};

struct FallbackObject {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t property;
};

struct Owner;
struct Owner {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    EventSink* sink;
};

struct OwnerLink {
    uint64_t state00;
    uint64_t state01;
    Owner* owner;
};

struct ViewState {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    uint64_t state69;
    uint64_t state70;
    uint64_t state71;
    uint64_t state72;
    uint64_t state73;
    uint64_t state74;
    uint64_t state75;
    uint64_t state76;
    uint64_t state77;
    uint64_t state78;
    uint64_t state79;
    uint64_t state80;
    uint64_t state81;
    uint64_t state82;
    uint64_t state83;
    uint64_t state84;
    uint64_t state85;
    uint64_t state86;
    uint64_t state87;
    uint64_t state88;
    uint64_t state89;
    OwnerLink* link;
};

struct View {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    ViewState* state;
};

struct Action {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    View* view;
};

extern Reference* GFx_StateBag_GetLogState(void* source, Reference* result);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void GFx_LogBase_LogScriptWarning(void* property, const void* value);
extern const uint64_t DAT_142f14090;

// src: reasoned name retained as an address placeholder pending identification.
void fl_ui_Mouse_hide(Action* action) {
    Owner* owner = action->view->state->link->owner;
    if (owner->sink) {
        Event event(22);
        owner->sink->Dispatch(owner, &event);
    } else {
        void* source = &owner->state02;
        void* objectToCheck;
        {
            Reference reference;
            objectToCheck = GFx_StateBag_GetLogState(source, &reference)->object;
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
        if (objectToCheck) {
            Reference reference;
            FallbackObject* object = static_cast<FallbackObject*>(GFx_StateBag_GetLogState(source, &reference)->object);
            GFx_LogBase_LogScriptWarning(&object->property, &DAT_142f14090);
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
    }
}
}   // namespace f4m_142405c40

// @f4 0x142405cf0
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::hideBuiltInItems   as3_obj_ui_contextmenu.cpp:102
namespace f4m_142405d00 {
struct Log_142405d00
{
    virtual ~Log_142405d00();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405d00 { unsigned char unknown[0x20]; Log_142405d00* log; };
struct Runtime_142405d00 { unsigned char unknown[0x80]; Services_142405d00* services; };
struct Binding_142405d00 { unsigned char unknown[0x28]; Runtime_142405d00* runtime; };
extern const char DAT_142f13a90[];

void fl_ui_ContextMenu_hideBuiltInItems(const Binding_142405d00* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a90);
}
}   // namespace f4m_142405d00

// @f4 0x142405de0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::inputModeSet   as3_obj_ui_multitouch.cpp:64
namespace f4m_142405df0 {
struct Delegate_142405df0
{
    char pad00[0x2d0];
    struct Target_142405df0* target;    // 0x2d0
};

struct Target_142405df0
{
    char pad00[0x10];
    void* object;                       // 0x10
};

struct Owner_142405df0
{
    char pad00[0x80];
    Delegate_142405df0* delegate;       // 0x80
};

struct Holder_142405df0
{
    char pad00[0x28];
    Owner_142405df0* owner;             // 0x28
};

struct Value_142405df0
{
    const char* string;
};

void GFx_MovieImpl_SetMultitouchInputMode(void* object, int mode);

void fl_ui_Multitouch_inputModeSet(Holder_142405df0* self, void* unused, Value_142405df0** value)
{
    Delegate_142405df0* delegate = self->owner->delegate;
    int mode = 0;
    const char* name = (*value)->string;
    if (strcmp(name, "touchPoint") == 0)
        mode = 1;
    else if (strcmp(name, "gesture") == 0)
        mode = 2;
    else if (strcmp(name, "mixed") == 0)
        mode = 3;
    GFx_MovieImpl_SetMultitouchInputMode(delegate->target->object, mode);
}
}   // namespace f4m_142405df0

// @f4 0x142405ea0
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::isAccessible   as3_obj_ui_keyboard.cpp:316
namespace f4m_142405eb0 {
void fl_ui_Keyboard_isAccessible(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_142405eb0

// @f4 0x142405eb0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::maxTouchPointsGet   as3_obj_ui_multitouch.cpp:79
namespace f4m_142405ec0 {
struct Node3 {
    uint8_t field_0[0x10];
    void* field_10;
};

struct Node2 {
    uint8_t field_0[0x2d0];
    Node3* field_2d0;
};

struct Node1 {
    uint8_t field_0[0x80];
    Node2* field_80;
};

struct Node0 {
    uint8_t field_0[0x28];
    Node1* field_28;
};

int32_t GFx_MovieImpl_GetMaxTouchPoints(void* node);

void fl_ui_Multitouch_maxTouchPointsGet(Node0* object, int32_t* result) {
    Node2* second = object->field_28->field_80;
    Node3* third = second->field_2d0;
    void* node = third->field_10;
    *result = GFx_MovieImpl_GetMaxTouchPoints(node);
}
}   // namespace f4m_142405ec0

// @f4 0x142405ee0
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::numLockGet   as3_obj_ui_keyboard.cpp:301
namespace f4m_142405ef0 {
extern "C" void GFx_KeyboardState_GetKeyModifiers(void* self, void* out);

extern "C" void fl_ui_Keyboard_numLockGet(void* self, uint8_t* out)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x2d0);
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x10);
    uint8_t buf;
    GFx_KeyboardState_GetKeyModifiers(reinterpret_cast<uint8_t*>(s) + 0x2230, &buf);
    *out = (buf >> 4) & 1;
}
}   // namespace f4m_142405ef0

// @f4 0x142405f30
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::show   as3_obj_ui_mouse.cpp:77
namespace f4m_142405f40 {
struct Watched;

// A report event delivered to the handler.  src: reasoned name
struct WatchedEvent {
    int32_t type;       // 0x00
    uint8_t flag;       // 0x04
    char pad05[3];      // 0x05
    uint32_t dataLo;    // 0x08
    uint32_t dataHi;    // 0x0c
};

// The handler installed on the watched object.  src: reasoned name
struct WatchedHandler {
    virtual void Unused();
    virtual void Report(Watched* watched, WatchedEvent* event);
};

// The source object whose chain of members leads to the watched object.  src: reasoned name
struct Root {
    char pad00[0x28];   // 0x000
    void* ownerA;       // 0x028
};

struct OwnerA {
    char pad00[0x80];   // 0x000
    void* ownerB;       // 0x080
};

struct OwnerB {
    char pad00[0x2d0];  // 0x000
    void* ownerC;       // 0x2d0
};

struct OwnerC {
    char pad00[0x10];   // 0x000
    Watched* watched;   // 0x010
};

// The watched object and the report handler installed on it.  src: reasoned name
struct Watched {
    char pad00[0x10];         // 0x000
    char registry[0x218];     // 0x010
    WatchedHandler* handler;  // 0x228
};

extern "C" void** GFx_StateBag_GetLogState(void* self, void** result);
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void GFx_LogBase_LogScriptWarning(void* object, const char* name);
extern "C" char DAT_142f14090[];

// Reports an unavailable watched object, or records the failure when no handler
// is installed.  src: reasoned name
void fl_ui_Mouse_show(Root* self)
{
    OwnerC* c = (OwnerC*)((OwnerB*)((OwnerA*)self->ownerA)->ownerB)->ownerC;
    Watched* watched = c->watched;

    if (watched->handler != NULL) {
        WatchedEvent event;
        event.flag = 0;
        event.type = 0x15;
        event.dataLo = 0;
        event.dataHi = 0;
        watched->handler->Report(watched, &event);
        return;
    }

    void* slot;
    void** ref = GFx_StateBag_GetLogState(watched->registry, &slot);
    void* found = *ref;
    if (slot != NULL)
        Scaleform_RefCountImpl_Release(slot);

    if (found != NULL) {
        void** ref2 = GFx_StateBag_GetLogState(watched->registry, &slot);
        GFx_LogBase_LogScriptWarning((char*)*ref2 + 0x18, DAT_142f14090);
        if (slot != NULL)
            Scaleform_RefCountImpl_Release(slot);
    }
}
}   // namespace f4m_142405f40

// @f4 0x1424061a0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::supportsGestureEventsGet   as3_obj_ui_multitouch.cpp:107
namespace f4m_1424061b0 {
// State object consulted by the query at 0x142101950.
struct QueryTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* state;                // +0x10
};

// A record whose +0x2d0 slot holds the query target.
struct QueryRecord {
    uint8_t reserved[0x2d0];
    QueryTarget* target;        // +0x2d0
};

// An intermediate holder whose +0x80 slot holds the record.
struct QueryHolder {
    uint8_t reserved[0x80];
    QueryRecord* record;        // +0x80
};

// The receiver: its +0x28 slot holds the holder.
struct QueryOwner {
    uint8_t reserved[0x28];
    QueryHolder* holder;        // +0x28
};

extern "C" int GFx_MovieImpl_GetSupportedGesturesMask(void* state);

// fl_ui_Multitouch_supportsGestureEventsGet: asks the state query whether the owner's current state is active.
void fl_ui_Multitouch_supportsGestureEventsGet(QueryOwner* self, bool* out)
{
    QueryHolder* holder = self->holder;
    QueryRecord* record = holder->record;
    QueryTarget* target = record->target;
    void* state = target->state;
    *out = GFx_MovieImpl_GetSupportedGesturesMask(state) != 0;
}
}   // namespace f4m_1424061b0

// @f4 0x1424061e0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::supportsTouchEventsGet   as3_obj_ui_multitouch.cpp:116
namespace f4m_1424061f0 {
extern "C" int GFx_MovieImpl_GetMaxTouchPoints(void* self);

struct Obj_1424061f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

struct Inner_1424061f0 {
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
    void* unk80;
};

struct Sub_1424061f0 {
    uint8_t unk00[0x2d0];
    void* unk2d0;
};

extern "C" void fl_ui_Multitouch_supportsTouchEventsGet(Obj_1424061f0* self, uint8_t* out)
{
    Inner_1424061f0* inner = static_cast<Inner_1424061f0*>(self->unk28);
    Sub_1424061f0* sub = static_cast<Sub_1424061f0*>(inner->unk80);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(sub->unk2d0) + 0x10);
    int result = GFx_MovieImpl_GetMaxTouchPoints(target);
    *out = result != 0 ? 1 : 0;
}
}   // namespace f4m_1424061f0

// @f4 0x142b368a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b368b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b368b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b368b0

// @f4 0x142b368e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_ui_contextmenu.cpp:47
namespace f4m_142b368f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_customItemsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method()
{
	AS3_ThunkFunc0_Method_4 = &MemberOwner::fl_ui_ContextMenu_customItemsGet;
}
}   // namespace f4m_142b368f0

// @f4 0x142b36910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeMenu> >::Meth   as3_obj_ui_contextmenu.cpp:49
namespace f4m_142b36920 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_2()
{
	AS3_ThunkFunc0_Method_15 = &MemberOwner::fl_ui_ContextMenu_clone;
}
}   // namespace f4m_142b36920

// @f4 0x142b36940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,5,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_ui_contextmenu.cpp:50
namespace f4m_142b36950 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_hideBuiltInItems();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_3()
{
	AS3_ThunkFunc0_Method_7 = &MemberOwner::fl_ui_ContextMenu_hideBuiltInItems;
}
}   // namespace f4m_142b36950

// @f4 0x142b36970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuiltInItems>   as3_obj_ui_contextmenu.cpp:45
namespace f4m_142b36980 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_builtInItemsGet_2();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_4()
{
	AS3_ThunkFunc0_Method = &MemberOwner::fl_ui_ContextMenu_builtInItemsGet_2;
}
}   // namespace f4m_142b36980

// @f4 0x142b369a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,1,bool>::Method''   as3_obj_ui_keyboard.cpp:332
namespace f4m_142b369b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Keyboard_numLockGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_5()
{
	AS3_ThunkFunc0_Method_3 = &MemberOwner::fl_ui_Keyboard_numLockGet;
}
}   // namespace f4m_142b369b0

// @f4 0x142b369d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,2,bool>::Method''   as3_obj_ui_keyboard.cpp:333
namespace f4m_142b369e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Keyboard_isAccessible();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_6()
{
	AS3_ThunkFunc0_Method_5 = &MemberOwner::fl_ui_Keyboard_isAccessible;
}
}   // namespace f4m_142b369e0

// @f4 0x142b36a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Keyboard,0,bool>::Method''   as3_obj_ui_keyboard.cpp:331
namespace f4m_142b36a10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Keyboard_capsLockGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_7()
{
	AS3_ThunkFunc0_Method_2 = &MemberOwner::fl_ui_Keyboard_capsLockGet;
}
}   // namespace f4m_142b36a10

// @f4 0x142b36a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,1,Scaleform::GFx::ASString>::Method''   as3_obj_ui_mouse.cpp:105
namespace f4m_142b36a40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Mouse_cursorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_8()
{
	AS3_ThunkFunc0_Method_6 = &MemberOwner::fl_ui_Mouse_cursorGet;
}
}   // namespace f4m_142b36a40

// @f4 0x142b36a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,2,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_ui_mouse.cpp:106
namespace f4m_142b36a70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Mouse_hide();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_9()
{
	AS3_ThunkFunc0_Method_8 = &MemberOwner::fl_ui_Mouse_hide;
}
}   // namespace f4m_142b36a70

// @f4 0x142b36a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,3,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_ui_mouse.cpp:107
namespace f4m_142b36aa0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Mouse_show();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_10()
{
	AS3_ThunkFunc0_Method_9 = &MemberOwner::fl_ui_Mouse_show;
}
}   // namespace f4m_142b36aa0

// @f4 0x142b36ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,2,long>::Method''   as3_obj_ui_multitouch.cpp:139
namespace f4m_142b36ad0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_maxTouchPointsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_11()
{
	AS3_ThunkFunc0_Method_11 = &MemberOwner::fl_ui_Multitouch_maxTouchPointsGet;
}
}   // namespace f4m_142b36ad0

// @f4 0x142b36af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >::Method''   as3_obj_ui_multitouch.cpp:140
namespace f4m_142b36b00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_supportedGesturesGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_12()
{
	AS3_ThunkFunc0_Method_12 = &MemberOwner::fl_ui_Multitouch_supportedGesturesGet;
}
}   // namespace f4m_142b36b00

// @f4 0x142b36b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,4,bool>::Method''   as3_obj_ui_multitouch.cpp:141
namespace f4m_142b36b30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_supportsGestureEventsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_13()
{
	AS3_ThunkFunc0_Method_13 = &MemberOwner::fl_ui_Multitouch_supportsGestureEventsGet;
}
}   // namespace f4m_142b36b30

// @f4 0x142b36b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,5,bool>::Method''   as3_obj_ui_multitouch.cpp:142
namespace f4m_142b36b60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_supportsTouchEventsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_14()
{
	AS3_ThunkFunc0_Method_14 = &MemberOwner::fl_ui_Multitouch_supportsTouchEventsGet;
}
}   // namespace f4m_142b36b60

// @f4 0x142b36b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,0,Scaleform::GFx::ASString>::Method''   as3_obj_ui_multitouch.cpp:137
namespace f4m_142b36b90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_inputModeGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_15()
{
	AS3_ThunkFunc0_Method_10 = &MemberOwner::fl_ui_Multitouch_inputModeGet;
}
}   // namespace f4m_142b36b90

// @f4 0x142b36bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_ui::ContextMenuBuilt   as3_obj_ui_contextmenu.cpp:46
namespace f4m_142b36bc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_builtInItemsSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_16()
{
	AS3_ThunkFunc1_Method = &MemberOwner::fl_ui_ContextMenu_builtInItemsSet;
}
}   // namespace f4m_142b36bc0

// @f4 0x142b36be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::Method''   as3_obj_ui_contextmenu.cpp:48
namespace f4m_142b36bf0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_ContextMenu_customItemsSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_17()
{
	AS3_ThunkFunc1_Method_2 = &MemberOwner::fl_ui_ContextMenu_customItemsSet;
}
}   // namespace f4m_142b36bf0

// @f4 0x142b36c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_ui::Mouse,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_ui_mouse.cpp:104
namespace f4m_142b36c20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Mouse_cursorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_18()
{
	AS3_ThunkFunc1_Method_3 = &MemberOwner::fl_ui_Mouse_cursorSet;
}
}   // namespace f4m_142b36c20

// @f4 0x142b36c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_ui::Multitouch,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_ui_multitouch.cpp:138
namespace f4m_142b36c50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_ui_Multitouch_inputModeSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_19()
{
	AS3_ThunkFunc1_Method_4 = &MemberOwner::fl_ui_Multitouch_inputModeSet;
}
}   // namespace f4m_142b36c50
