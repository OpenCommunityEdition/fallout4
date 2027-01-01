#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x14220cba0
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::MakeClassTraits   as3_obj_events_event.cpp:505
namespace f4m_14220cbb0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    // Slots preceding the allocation overload used by Traits.
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_EventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed08c0[];
extern const void* const DAT_142ed0840[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class Event : public Traits
{
public:
    Event(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed0840;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
class Event;
}
}

namespace Classes
{
namespace fl_events
{
class Event
{
    friend class ClassTraits::fl_events::Event;

private:
    __declspec(nothrow) explicit Event(ClassTraits::Traits& traits);

    uint64_t ClassState[0x30];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Event(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed08c0;
    }

    char TraitState[0xc8];
};

// src: PC_PDB_2019 0x14220cbb0
Pickable<Traits> Event::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Event), 0)) Event(vm, AS3_fl_events_EventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::Event), 0)) InstanceTraits::fl_events::Event(vm, AS3_fl_events_EventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::Event), 0)) Classes::fl_events::Event(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220cbb0

// @f4 0x14220cc80
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::MakeClassTraits   as3_obj_events_pressandtapgestureevent.cpp:326
namespace f4m_14220cc90 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220cc90)

struct Heap_14220cc90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220cc90 {
    uint64_t f0[6];
    Heap_14220cc90* MHeap;
};

struct Traits_14220cc90 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220cc90 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220cc90 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220cc90 {
    Traits_14220cc90* p;
    Pickable_14220cc90(Traits_14220cc90* q) : p(q) {}
    Pickable_14220cc90(const Pickable_14220cc90& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_PressAndTapGestureEventCI;
extern "C" void* DAT_142ed2640;
extern "C" void* DAT_142ed25c0;
extern "C" void* DAT_142ed26a0;
extern "C" void* DAT_142ed4758;
extern "C" void fl_Object_ctor(Traits_14220cc90* t, VM_14220cc90* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220cc90* t, VM_14220cc90* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220cc90* t, InstTraits_14220cc90* it);
extern "C" void AS3_Class_ctor(Ctor_14220cc90* c, Traits_14220cc90* t);

Pickable_14220cc90 fl_events_PressAndTapGestureEvent_MakeClassTraits(VM_14220cc90& vm) {
    Heap_14220cc90* heap = vm.MHeap;
    Traits_14220cc90* mem = static_cast<Traits_14220cc90*>(heap->Alloc(0xd0, 0));
    Pickable_14220cc90 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_PressAndTapGestureEventCI), mem->vftable = &DAT_142ed2640, mem) : nullptr);
    InstTraits_14220cc90* mem2 = static_cast<InstTraits_14220cc90*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_PressAndTapGestureEventCI), mem2->vftable = &DAT_142ed25c0, mem2) : nullptr);
    Ctor_14220cc90* mem3 = static_cast<Ctor_14220cc90*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed26a0;
        mem3->name = &DAT_142ed4758;
    }
    return result;
}
}   // namespace f4m_14220cc90

// @f4 0x14220dd00
// Scaleform::GFx::AS3::ClassTraits::fl_events::IOErrorEvent::MakeClassTraits   as3_obj_events_ioerrorevent.cpp:192
namespace f4m_14220dd10 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220dd10)

struct Heap_14220dd10 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220dd10 {
    uint64_t f0[6];
    Heap_14220dd10* MHeap;
};

struct Traits_14220dd10 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220dd10 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220dd10 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220dd10 {
    Traits_14220dd10* p;
    Pickable_14220dd10(Traits_14220dd10* q) : p(q) {}
    Pickable_14220dd10(const Pickable_14220dd10& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_IOErrorEventCI;
extern "C" void* DAT_142ed3000;
extern "C" void* DAT_142ed2f80;
extern "C" void* DAT_142ed3060;
extern "C" void* DAT_142ed38a8;
extern "C" void fl_Object_ctor(Traits_14220dd10* t, VM_14220dd10* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220dd10* t, VM_14220dd10* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220dd10* t, InstTraits_14220dd10* it);
extern "C" void AS3_Class_ctor(Ctor_14220dd10* c, Traits_14220dd10* t);

Pickable_14220dd10 fl_events_IOErrorEvent_MakeClassTraits(VM_14220dd10& vm) {
    Heap_14220dd10* heap = vm.MHeap;
    Traits_14220dd10* mem = static_cast<Traits_14220dd10*>(heap->Alloc(0xd0, 0));
    Pickable_14220dd10 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_IOErrorEventCI), mem->vftable = &DAT_142ed3000, mem) : nullptr);
    InstTraits_14220dd10* mem2 = static_cast<InstTraits_14220dd10*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_IOErrorEventCI), mem2->vftable = &DAT_142ed2f80, mem2) : nullptr);
    Ctor_14220dd10* mem3 = static_cast<Ctor_14220dd10*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed3060;
        mem3->name = &DAT_142ed38a8;
    }
    return result;
}
}   // namespace f4m_14220dd10

// @f4 0x14220e0f0
// Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent::MakeClassTraits   as3_obj_events_imeevent.cpp:136
namespace f4m_14220e100 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e100)

struct Heap_14220e100 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220e100 {
    uint64_t f0[6];
    Heap_14220e100* MHeap;
};

struct Traits_14220e100 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220e100 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220e100 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220e100 {
    Traits_14220e100* p;
    Pickable_14220e100(Traits_14220e100* q) : p(q) {}
    Pickable_14220e100(const Pickable_14220e100& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_IMEEventCI;
extern "C" void* DAT_142ed3f10;
extern "C" void* DAT_142ed3e90;
extern "C" void* DAT_142ed3f70;
extern "C" void* DAT_142ed4038;
extern "C" void fl_Object_ctor(Traits_14220e100* t, VM_14220e100* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220e100* t, VM_14220e100* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220e100* t, InstTraits_14220e100* it);
extern "C" void AS3_Class_ctor(Ctor_14220e100* c, Traits_14220e100* t);

Pickable_14220e100 fl_events_IMEEvent_MakeClassTraits(VM_14220e100& vm) {
    Heap_14220e100* heap = vm.MHeap;
    Traits_14220e100* mem = static_cast<Traits_14220e100*>(heap->Alloc(0xd0, 0));
    Pickable_14220e100 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_IMEEventCI), mem->vftable = &DAT_142ed3f10, mem) : nullptr);
    InstTraits_14220e100* mem2 = static_cast<InstTraits_14220e100*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_IMEEventCI), mem2->vftable = &DAT_142ed3e90, mem2) : nullptr);
    Ctor_14220e100* mem3 = static_cast<Ctor_14220e100*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed3f70;
        mem3->name = &DAT_142ed4038;
    }
    return result;
}
}   // namespace f4m_14220e100

// @f4 0x14220e3c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::SecurityErrorEvent::MakeClassTraits   as3_obj_events_securityerrorevent.cpp:78
namespace f4m_14220e3d0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e3d0)

struct Heap_14220e3d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220e3d0 {
    uint64_t f0[6];
    Heap_14220e3d0* MHeap;
};

struct Traits_14220e3d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220e3d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220e3d0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220e3d0 {
    Traits_14220e3d0* p;
    Pickable_14220e3d0(Traits_14220e3d0* q) : p(q) {}
    Pickable_14220e3d0(const Pickable_14220e3d0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_SecurityErrorEventCI;
extern "C" void* DAT_142ed4190;
extern "C" void* DAT_142ed1320;
extern "C" void* DAT_142ed41f0;
extern "C" void* DAT_142ed42b8;
extern "C" void fl_Object_ctor(Traits_14220e3d0* t, VM_14220e3d0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220e3d0* t, VM_14220e3d0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220e3d0* t, InstTraits_14220e3d0* it);
extern "C" void AS3_Class_ctor(Ctor_14220e3d0* c, Traits_14220e3d0* t);

Pickable_14220e3d0 fl_events_SecurityErrorEvent_MakeClassTraits(VM_14220e3d0& vm) {
    Heap_14220e3d0* heap = vm.MHeap;
    Traits_14220e3d0* mem = static_cast<Traits_14220e3d0*>(heap->Alloc(0xd0, 0));
    Pickable_14220e3d0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_SecurityErrorEventCI), mem->vftable = &DAT_142ed4190, mem) : nullptr);
    InstTraits_14220e3d0* mem2 = static_cast<InstTraits_14220e3d0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_SecurityErrorEventCI), mem2->vftable = &DAT_142ed1320, mem2) : nullptr);
    Ctor_14220e3d0* mem3 = static_cast<Ctor_14220e3d0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed41f0;
        mem3->name = &DAT_142ed42b8;
    }
    return result;
}
}   // namespace f4m_14220e3d0

// @f4 0x14220e5a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Func   as3_marshalling.h:2626
namespace f4m_14220e5b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
class VM;
class Value;
template <class C, int M, class R> struct ThunkFunc0;
template <class T> class SPtr;
namespace Instances {
namespace fl_events {
class IMEEvent;
class Event;
}
}
}
}
}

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

// Garbage-collected object: the low bits of RefCount are the reference count. // src: PDB 1.10.155
struct GcObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    GcObject* r;      // +0x10
};

extern "C" {
extern void AS3_Value_AssignUnsafe(AS3Value* result, GcObject* object); // src: PDB 1.10.155 Value::AssignUnsafe
extern void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*AS3_ThunkFunc0_Method_6)(void* instance, GcObject** outObject); // src: PDB 1.10.155
extern int DAT_14657ef28; // src: PDB 1.10.155
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <>
struct ThunkFunc0<Instances::fl_events::IMEEvent, 0, SPtr<Instances::fl_events::Event> >
{
    static void Func(const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv); // src: PC_PDB_2019 0x14220e5b0
};
}
}
}

void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent, 0,
     Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Func(
     const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
     unsigned int argc, const Value* argv)
{
    UnboxArgV0 args;
    args.Vm = (AS3VM*)&vm;
    args.Result = (AS3Value*)&result;
    args.r = nullptr;

    AS3_ThunkFunc0_Method_6((char*)((const AS3Value*)&obj)->pObject + DAT_14657ef28, &args.r);

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        GcObject* pObject = args.r;
        if (pObject != nullptr)
        {
            ++pObject->RefCount;
            pObject->RefCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(out, pObject);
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

    GcObject* pStored = args.r;
    if (pStored != nullptr && ((uintptr_t)pStored & 1) == 0)
    {
        unsigned int refCount = pStored->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pStored->RefCount = refCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pStored);
        }
    }
}
}   // namespace f4m_14220e5b0

// @f4 0x14220e770
// Scaleform::GFx::AS3::ClassTraits::fl_events::HTTPStatusEvent::MakeClassTraits   as3_obj_events_httpstatusevent.cpp:91
namespace f4m_14220e780 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap_20e780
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
    MemoryHeap_20e780* MHeap;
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
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_events_HTTPStatusEventCI;
extern const void* const DAT_142ed3c20[];
extern const void* const DAT_142ed0840[];
extern const void* const DAT_142ed3c80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142ed3c20;
    }
    static Pickable<HTTPStatusEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142ed0840;
    }
};
}}

namespace Classes { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* httpResponseStatus;
    const char* httpStatus;

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(ClassTraits::fl_events::HTTPStatusEvent& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142ed3c80;
        httpResponseStatus = "httpResponseStatus";
        httpStatus = "httpStatus";
    }
};
}}

}}}

// src: PC_PDB_2019 0x14220e780
Pickable<ClassTraits::fl_events::HTTPStatusEvent> ClassTraits::fl_events::HTTPStatusEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap_20e780* mh = vm.MHeap;
    Pickable<HTTPStatusEvent> ctr(new (mh) HTTPStatusEvent(vm, AS3_fl_events_HTTPStatusEventCI));
    Pickable<InstanceTraits::fl_events::HTTPStatusEvent> itr(new (mh) InstanceTraits::fl_events::HTTPStatusEvent(vm, AS3_fl_events_HTTPStatusEventCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    new (mh) Classes::fl_events::HTTPStatusEvent(*ctr.pV);
    return ctr;
}
}   // namespace f4m_14220e780

// @f4 0x14220ea90
// Scaleform::GFx::AS3::ClassTraits::fl_events::AsyncErrorEvent::MakeClassTraits   as3_obj_events_asyncerrorevent.cpp:119
namespace f4m_14220eaa0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eaa0)

struct Heap_14220eaa0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220eaa0 {
    uint64_t f0[6];
    Heap_14220eaa0* MHeap;
};

struct Traits_14220eaa0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eaa0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eaa0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eaa0 {
    Traits_14220eaa0* p;
    Pickable_14220eaa0(Traits_14220eaa0* q) : p(q) {}
    Pickable_14220eaa0(const Pickable_14220eaa0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_AsyncErrorEventCI;
extern "C" void* DAT_142ed1610;
extern "C" void* DAT_142ed1590;
extern "C" void* DAT_142ed1670;
extern "C" void* DAT_142ed1738;
extern "C" void fl_Object_ctor(Traits_14220eaa0* t, VM_14220eaa0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220eaa0* t, VM_14220eaa0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220eaa0* t, InstTraits_14220eaa0* it);
extern "C" void AS3_Class_ctor(Ctor_14220eaa0* c, Traits_14220eaa0* t);

Pickable_14220eaa0 fl_events_AsyncErrorEvent_MakeClassTraits(VM_14220eaa0& vm) {
    Heap_14220eaa0* heap = vm.MHeap;
    Traits_14220eaa0* mem = static_cast<Traits_14220eaa0*>(heap->Alloc(0xd0, 0));
    Pickable_14220eaa0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_AsyncErrorEventCI), mem->vftable = &DAT_142ed1610, mem) : nullptr);
    InstTraits_14220eaa0* mem2 = static_cast<InstTraits_14220eaa0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_AsyncErrorEventCI), mem2->vftable = &DAT_142ed1590, mem2) : nullptr);
    Ctor_14220eaa0* mem3 = static_cast<Ctor_14220eaa0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed1670;
        mem3->name = &DAT_142ed1738;
    }
    return result;
}
}   // namespace f4m_14220eaa0

// @f4 0x14220eb80
// Scaleform::GFx::AS3::ClassTraits::fl_events::ActivityEvent::MakeClassTraits   as3_obj_events_activityevent.cpp:82
namespace f4m_14220eb90 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eb90)

struct Heap_14220eb90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220eb90 {
    uint64_t f0[6];
    Heap_14220eb90* MHeap;
};

struct Traits_14220eb90 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eb90 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eb90 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eb90 {
    Traits_14220eb90* p;
    Pickable_14220eb90(Traits_14220eb90* q) : p(q) {}
    Pickable_14220eb90(const Pickable_14220eb90& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_ActivityEventCI;
extern "C" void* DAT_142ed0eb0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed0f10;
extern "C" void* DAT_142ed0fd8;
extern "C" void fl_Object_ctor(Traits_14220eb90* t, VM_14220eb90* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220eb90* t, VM_14220eb90* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220eb90* t, InstTraits_14220eb90* it);
extern "C" void AS3_Class_ctor(Ctor_14220eb90* c, Traits_14220eb90* t);

Pickable_14220eb90 fl_events_ActivityEvent_MakeClassTraits(VM_14220eb90& vm) {
    Heap_14220eb90* heap = vm.MHeap;
    Traits_14220eb90* mem = static_cast<Traits_14220eb90*>(heap->Alloc(0xd0, 0));
    Pickable_14220eb90 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_ActivityEventCI), mem->vftable = &DAT_142ed0eb0, mem) : nullptr);
    InstTraits_14220eb90* mem2 = static_cast<InstTraits_14220eb90*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_ActivityEventCI), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_14220eb90* mem3 = static_cast<Ctor_14220eb90*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed0f10;
        mem3->name = &DAT_142ed0fd8;
    }
    return result;
}
}   // namespace f4m_14220eb90

// @f4 0x14220ec70
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::MakeClassTraits   as3_obj_events_accelerometerevent.cpp:245
namespace f4m_14220ec80 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220ec80)

struct Heap_14220ec80 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220ec80 {
    uint64_t f0[6];
    Heap_14220ec80* MHeap;
};

struct Traits_14220ec80 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220ec80 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220ec80 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220ec80 {
    Traits_14220ec80* p;
    Pickable_14220ec80(Traits_14220ec80* q) : p(q) {}
    Pickable_14220ec80(const Pickable_14220ec80& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_AccelerometerEventCI;
extern "C" void* DAT_142ed0b30;
extern "C" void* DAT_142ed0ab0;
extern "C" void* DAT_142ed0b90;
extern "C" void* DAT_142eaf21c;
extern "C" void fl_Object_ctor(Traits_14220ec80* t, VM_14220ec80* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220ec80* t, VM_14220ec80* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220ec80* t, InstTraits_14220ec80* it);
extern "C" void AS3_Class_ctor(Ctor_14220ec80* c, Traits_14220ec80* t);

Pickable_14220ec80 fl_events_AccelerometerEvent_MakeClassTraits(VM_14220ec80& vm) {
    Heap_14220ec80* heap = vm.MHeap;
    Traits_14220ec80* mem = static_cast<Traits_14220ec80*>(heap->Alloc(0xd0, 0));
    Pickable_14220ec80 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_AccelerometerEventCI), mem->vftable = &DAT_142ed0b30, mem) : nullptr);
    InstTraits_14220ec80* mem2 = static_cast<InstTraits_14220ec80*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_AccelerometerEventCI), mem2->vftable = &DAT_142ed0ab0, mem2) : nullptr);
    Ctor_14220ec80* mem3 = static_cast<Ctor_14220ec80*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed0b90;
        mem3->name = &DAT_142eaf21c;
    }
    return result;
}
}   // namespace f4m_14220ec80

// @f4 0x14220eed0
// Scaleform::GFx::AS3::ClassTraits::fl_events::NetStatusEvent::MakeClassTraits   as3_obj_events_netstatusevent.cpp:209
namespace f4m_14220eee0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eee0)

struct Heap_14220eee0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220eee0 {
    uint64_t f0[6];
    Heap_14220eee0* MHeap;
};

struct Traits_14220eee0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eee0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eee0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eee0 {
    Traits_14220eee0* p;
    Pickable_14220eee0(Traits_14220eee0* q) : p(q) {}
    Pickable_14220eee0(const Pickable_14220eee0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_NetStatusEventCI;
extern "C" void* DAT_142ed3270;
extern "C" void* DAT_142ed31f0;
extern "C" void* DAT_142ed32d0;
extern "C" void* DAT_142ed38f0;
extern "C" void fl_Object_ctor(Traits_14220eee0* t, VM_14220eee0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220eee0* t, VM_14220eee0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220eee0* t, InstTraits_14220eee0* it);
extern "C" void AS3_Class_ctor(Ctor_14220eee0* c, Traits_14220eee0* t);

Pickable_14220eee0 fl_events_NetStatusEvent_MakeClassTraits(VM_14220eee0& vm) {
    Heap_14220eee0* heap = vm.MHeap;
    Traits_14220eee0* mem = static_cast<Traits_14220eee0*>(heap->Alloc(0xd0, 0));
    Pickable_14220eee0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_NetStatusEventCI), mem->vftable = &DAT_142ed3270, mem) : nullptr);
    InstTraits_14220eee0* mem2 = static_cast<InstTraits_14220eee0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_NetStatusEventCI), mem2->vftable = &DAT_142ed31f0, mem2) : nullptr);
    Ctor_14220eee0* mem3 = static_cast<Ctor_14220eee0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed32d0;
        mem3->name = &DAT_142ed38f0;
    }
    return result;
}
}   // namespace f4m_14220eee0

// @f4 0x14220f030
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::MakeClassTraits   as3_obj_events_keyboardevent.cpp:367
namespace f4m_14220f040 {
// src: PC_PDB_2019 0x14220f040 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf1f8[];
extern uint8_t DAT_142eaf200[];
extern uint8_t AS3_fl_events_KeyboardEventCI[];
extern uint8_t DAT_142ed2830[];
extern uint8_t DAT_142ed28b0[];
extern uint8_t DAT_142ed2910[];
void AS3_Class_ctor(uint8_t*, uint8_t*);
void ClassTraits_Traits_SetInstanceTraits(uint64_t, uint64_t);
void fl_Object_ctor(uint64_t, uint8_t*, uint8_t*);
void fl_Object_ctor_2(uint64_t, uint8_t*, uint8_t*);

uint8_t* fl_events_KeyboardEvent_MakeClassTraits(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint8_t* v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* t6;
    uint64_t t7;
    uint64_t r8;
    uint8_t* t9;
    t0 = *(uint64_t*)(a1 + 0x30);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0xd0, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        fl_Object_ctor(r2, a1, AS3_fl_events_KeyboardEventCI);
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142ed28b0;
        v0 = r2;
        v1 = DAT_142ed28b0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    *(uint64_t*)(a0) = v0;
    r5 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50))(t0, 0xf0, 0);
    t6 = *(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50);
    if ((r5 != (uint64_t)0)) {
        fl_Object_ctor_2(r5, a1, AS3_fl_events_KeyboardEventCI);
        *(uint64_t*)((uint8_t*)(uint8_t*)r5) = (uint64_t)DAT_142ed2830;
        v2 = r5;
        v3 = DAT_142ed2830;
    } else {
        v2 = 0;
        v3 = 0;
    }
    ClassTraits_Traits_SetInstanceTraits(*(uint64_t*)(a0), v2);
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r8 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50))(t0, (0 + 0x60), 0);
    t9 = *(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50);
    if ((r8 != (uint64_t)0)) {
        AS3_Class_ctor((uint8_t*)r8, (uint8_t*)*(uint64_t*)(a0));
        *(uint64_t*)((uint8_t*)(uint8_t*)r8) = (uint64_t)DAT_142ed2910;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x50) = (uint64_t)DAT_142eaf1f8;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x58) = (uint64_t)DAT_142eaf200;
        v4 = r8;
        v5 = DAT_142eaf200;
    } else {
        v4 = (uint64_t)0;
        v5 = 0;
    }
    return a0;
}
}   // namespace f4m_14220f040

// @f4 0x14220f3a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FullScreenEvent::MakeClassTraits   as3_obj_events_fullscreenevent.cpp:80
namespace f4m_14220f3b0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220f3b0)

struct Heap_14220f3b0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220f3b0 {
    uint64_t f0[6];
    Heap_14220f3b0* MHeap;
};

struct Traits_14220f3b0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220f3b0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220f3b0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220f3b0 {
    Traits_14220f3b0* p;
    Pickable_14220f3b0(Traits_14220f3b0* q) : p(q) {}
    Pickable_14220f3b0(const Pickable_14220f3b0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_FullScreenEventCI;
extern "C" void* DAT_142ed3ad0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed3b30;
extern "C" void* DAT_142ed0318;
extern "C" void fl_Object_ctor(Traits_14220f3b0* t, VM_14220f3b0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220f3b0* t, VM_14220f3b0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220f3b0* t, InstTraits_14220f3b0* it);
extern "C" void AS3_Class_ctor(Ctor_14220f3b0* c, Traits_14220f3b0* t);

Pickable_14220f3b0 fl_events_FullScreenEvent_MakeClassTraits(VM_14220f3b0& vm) {
    Heap_14220f3b0* heap = vm.MHeap;
    Traits_14220f3b0* mem = static_cast<Traits_14220f3b0*>(heap->Alloc(0xd0, 0));
    Pickable_14220f3b0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_FullScreenEventCI), mem->vftable = &DAT_142ed3ad0, mem) : nullptr);
    InstTraits_14220f3b0* mem2 = static_cast<InstTraits_14220f3b0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_FullScreenEventCI), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_14220f3b0* mem3 = static_cast<Ctor_14220f3b0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed3b30;
        mem3->name = &DAT_142ed0318;
    }
    return result;
}
}   // namespace f4m_14220f3b0

// @f4 0x14220f490
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientationEvent::MakeClassTraits   as3_obj_events_stageorientationevent.cpp:217
namespace f4m_14220f4a0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_StageOrientationEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed4d30[];
extern const void* const DAT_142ed4cb0[];
extern const void* const DAT_142ed4d90[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class StageOrientationEvent : public Traits
{
public:
    StageOrientationEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed4cb0;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class StageOrientationEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageOrientationEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed4d30;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class StageOrientationEventClass : public Class
{
public:
    __declspec(nothrow) explicit StageOrientationEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed4d90;
        changeEvent = "orientationChange";
        changingEvent = "orientationChanging";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220f4a0
Pickable<Traits> StageOrientationEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageOrientationEvent), 0)) StageOrientationEvent(vm, AS3_fl_events_StageOrientationEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::StageOrientationEvent), 0)) InstanceTraits::fl_events::StageOrientationEvent(vm, AS3_fl_events_StageOrientationEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(StageOrientationEventClass), 0)) StageOrientationEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220f4a0

// @f4 0x14220fb40
// Scaleform::GFx::AS3::ClassTraits::fl_events::ContextMenuEvent::MakeClassTraits   as3_obj_events_contextmenuevent.cpp:89
namespace f4m_14220fb50 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_ContextMenuEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed1750[];
extern const void* const DAT_142ed0840[];
extern const void* const DAT_142ed17b0[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class ContextMenuEvent : public Traits
{
public:
    ContextMenuEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed0840;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class ContextMenuEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ContextMenuEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1750;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ContextMenuEventClass : public Class
{
public:
    __declspec(nothrow) explicit ContextMenuEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed17b0;
        changeEvent = "menuItemSelect";
        changingEvent = "menuSelect";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220fb50
Pickable<Traits> ContextMenuEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ContextMenuEvent), 0)) ContextMenuEvent(vm, AS3_fl_events_ContextMenuEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ContextMenuEvent), 0)) InstanceTraits::fl_events::ContextMenuEvent(vm, AS3_fl_events_ContextMenuEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ContextMenuEventClass), 0)) ContextMenuEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220fb50

// @f4 0x14220fc40
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::MakeClassTraits   as3_obj_events_gestureevent.cpp:485
namespace f4m_14220fc50 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220fc50)

struct Heap_14220fc50 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14220fc50 {
    uint64_t f0[6];
    Heap_14220fc50* MHeap;
};

struct Traits_14220fc50 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220fc50 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220fc50 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220fc50 {
    Traits_14220fc50* p;
    Pickable_14220fc50(Traits_14220fc50* q) : p(q) {}
    Pickable_14220fc50(const Pickable_14220fc50& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_GestureEventCI;
extern "C" void* DAT_142ed2160;
extern "C" void* DAT_142ed20e0;
extern "C" void* DAT_142ed21c0;
extern "C" void* DAT_142ed4700;
extern "C" void fl_Object_ctor(Traits_14220fc50* t, VM_14220fc50* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_14220fc50* t, VM_14220fc50* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14220fc50* t, InstTraits_14220fc50* it);
extern "C" void AS3_Class_ctor(Ctor_14220fc50* c, Traits_14220fc50* t);

Pickable_14220fc50 fl_events_GestureEvent_MakeClassTraits(VM_14220fc50& vm) {
    Heap_14220fc50* heap = vm.MHeap;
    Traits_14220fc50* mem = static_cast<Traits_14220fc50*>(heap->Alloc(0xd0, 0));
    Pickable_14220fc50 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_GestureEventCI), mem->vftable = &DAT_142ed2160, mem) : nullptr);
    InstTraits_14220fc50* mem2 = static_cast<InstTraits_14220fc50*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_GestureEventCI), mem2->vftable = &DAT_142ed20e0, mem2) : nullptr);
    Ctor_14220fc50* mem3 = static_cast<Ctor_14220fc50*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed21c0;
        mem3->name = &DAT_142ed4700;
    }
    return result;
}
}   // namespace f4m_14220fc50

// @f4 0x1422107d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::DataEvent::MakeClassTraits   as3_obj_events_dataevent.cpp:84
namespace f4m_1422107e0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_DataEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed18a0[];
extern const void* const DAT_142ed10b0[];
extern const void* const DAT_142ed1900[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class DataEvent : public Traits
{
public:
    DataEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed10b0;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class DataEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    DataEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed18a0;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class DataEventClass : public Class
{
public:
    __declspec(nothrow) explicit DataEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed1900;
        changeEvent = "data";
        changingEvent = "uploadCompleteData";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422107e0
Pickable<Traits> DataEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(DataEvent), 0)) DataEvent(vm, AS3_fl_events_DataEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::DataEvent), 0)) InstanceTraits::fl_events::DataEvent(vm, AS3_fl_events_DataEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(DataEventClass), 0)) DataEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422107e0

// @f4 0x142210b10
// Scaleform::GFx::AS3::ClassTraits::fl_events::StatusEvent::MakeClassTraits   as3_obj_events_statusevent.cpp:228
namespace f4m_142210b20 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142210b20)

struct Heap_142210b20 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_142210b20 {
    uint64_t f0[6];
    Heap_142210b20* MHeap;
};

struct Traits_142210b20 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142210b20 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142210b20 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_142210b20 {
    Traits_142210b20* p;
    Pickable_142210b20(Traits_142210b20* q) : p(q) {}
    Pickable_142210b20(const Pickable_142210b20& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_StatusEventCI;
extern "C" void* DAT_142ed34e0;
extern "C" void* DAT_142ed3460;
extern "C" void* DAT_142ed3540;
extern "C" void* DAT_142df56c0;
extern "C" void fl_Object_ctor(Traits_142210b20* t, VM_142210b20* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_142210b20* t, VM_142210b20* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_142210b20* t, InstTraits_142210b20* it);
extern "C" void AS3_Class_ctor(Ctor_142210b20* c, Traits_142210b20* t);

Pickable_142210b20 fl_events_StatusEvent_MakeClassTraits(VM_142210b20& vm) {
    Heap_142210b20* heap = vm.MHeap;
    Traits_142210b20* mem = static_cast<Traits_142210b20*>(heap->Alloc(0xd0, 0));
    Pickable_142210b20 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_StatusEventCI), mem->vftable = &DAT_142ed34e0, mem) : nullptr);
    InstTraits_142210b20* mem2 = static_cast<InstTraits_142210b20*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_StatusEventCI), mem2->vftable = &DAT_142ed3460, mem2) : nullptr);
    Ctor_142210b20* mem3 = static_cast<Ctor_142210b20*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed3540;
        mem3->name = &DAT_142df56c0;
    }
    return result;
}
}   // namespace f4m_142210b20

// @f4 0x142210c70
// Scaleform::GFx::AS3::ClassTraits::fl_events::ProgressEvent::MakeClassTraits   as3_obj_events_progressevent.cpp:209
namespace f4m_142210c80 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_ProgressEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed2b20[];
extern const void* const DAT_142ed2aa0[];
extern const void* const DAT_142ed2b80[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class ProgressEvent : public Traits
{
public:
    ProgressEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed2aa0;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class ProgressEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ProgressEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed2b20;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ProgressEventClass : public Class
{
public:
    __declspec(nothrow) explicit ProgressEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed2b80;
        changeEvent = "progress";
        changingEvent = "socketData";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142210c80
Pickable<Traits> ProgressEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ProgressEvent), 0)) ProgressEvent(vm, AS3_fl_events_ProgressEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ProgressEvent), 0)) InstanceTraits::fl_events::ProgressEvent(vm, AS3_fl_events_ProgressEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ProgressEventClass), 0)) ProgressEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142210c80

// @f4 0x142210f00
// Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent::MakeClassTraits   as3_obj_events_textevent.cpp:193
namespace f4m_142210f10 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_TextEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed1130[];
extern const void* const DAT_142ed10b0[];
extern const void* const DAT_142ed1190[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class TextEvent : public Traits
{
public:
    TextEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed10b0;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class TextEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TextEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1130;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class TextEventClass : public Class
{
public:
    __declspec(nothrow) explicit TextEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed1190;
        changeEvent = "link";
        changingEvent = "textInput";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142210f10
Pickable<Traits> TextEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TextEvent), 0)) TextEvent(vm, AS3_fl_events_TextEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TextEvent), 0)) InstanceTraits::fl_events::TextEvent(vm, AS3_fl_events_TextEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TextEventClass), 0)) TextEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142210f10

// @f4 0x1422110d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::SyncEvent::MakeClassTraits   as3_obj_events_syncevent.cpp:83
namespace f4m_1422110e0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422110e0)

struct Heap_1422110e0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422110e0 {
    uint64_t f0[6];
    Heap_1422110e0* MHeap;
};

struct Traits_1422110e0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422110e0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422110e0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_1422110e0 {
    Traits_1422110e0* p;
    Pickable_1422110e0(Traits_1422110e0* q) : p(q) {}
    Pickable_1422110e0(const Pickable_1422110e0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_SyncEventCI;
extern "C" void* DAT_142ed42d0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed4330;
extern "C" void* DAT_142ed43f8;
extern "C" void fl_Object_ctor(Traits_1422110e0* t, VM_1422110e0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_1422110e0* t, VM_1422110e0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422110e0* t, InstTraits_1422110e0* it);
extern "C" void AS3_Class_ctor(Ctor_1422110e0* c, Traits_1422110e0* t);

Pickable_1422110e0 fl_events_SyncEvent_MakeClassTraits(VM_1422110e0& vm) {
    Heap_1422110e0* heap = vm.MHeap;
    Traits_1422110e0* mem = static_cast<Traits_1422110e0*>(heap->Alloc(0xd0, 0));
    Pickable_1422110e0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_SyncEventCI), mem->vftable = &DAT_142ed42d0, mem) : nullptr);
    InstTraits_1422110e0* mem2 = static_cast<InstTraits_1422110e0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_SyncEventCI), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_1422110e0* mem3 = static_cast<Ctor_1422110e0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed4330;
        mem3->name = &DAT_142ed43f8;
    }
    return result;
}
}   // namespace f4m_1422110e0

// @f4 0x142211300
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::MakeClassTraits   as3_obj_events_mouseevent.cpp:600
namespace f4m_142211310 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_MouseEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed1c80[];
extern const void* const DAT_142ed1c00[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class MouseEvent : public Traits
{
public:
    MouseEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed1c00;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class MouseEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    MouseEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1c80;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_events
{
class MouseEvent
{
    friend class ClassTraits::fl_events::MouseEvent;

private:
    __declspec(nothrow) explicit MouseEvent(ClassTraits::Traits& traits);

    char ClassState[0xd8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142211310
Pickable<Traits> MouseEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(MouseEvent), 0)) MouseEvent(vm, AS3_fl_events_MouseEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::MouseEvent), 0)) InstanceTraits::fl_events::MouseEvent(vm, AS3_fl_events_MouseEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::MouseEvent), 0)) Classes::fl_events::MouseEvent(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142211310

// @f4 0x142211450
// Scaleform::GFx::AS3::ClassTraits::fl_events::GesturePhase::MakeClassTraits   as3_obj_events_gesturephase.cpp:68
namespace f4m_142211460 {
struct MemoryHeap_142211460 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142211460*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211460 {
    uint8_t unk00[0x30];
    MemoryHeap_142211460* heap;
};

struct ClassTraitsObj_142211460 {
    void* vtbl;
};

struct InstanceTraitsObj_142211460 {
    void* vtbl;
};

struct ClassObj_142211460 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_142211460 {
    ClassTraitsObj_142211460* pV;
    PickableClassTraits_142211460(ClassTraitsObj_142211460* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_events_GesturePhaseCI;
extern uint8_t DAT_142ed4840;
extern uint8_t DAT_142ed48a0;
extern uint8_t DAT_142c9c95c;
extern uint8_t DAT_142d8f0bc;
void fl_Object_ctor(ClassTraitsObj_142211460* self, VM_142211460& vm, const void* ci);
InstanceTraitsObj_142211460* fl_Object_ctor_2(void* mem, VM_142211460& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_142211460* ct, InstanceTraitsObj_142211460* it);
void AS3_Class_ctor(ClassObj_142211460* self, ClassTraitsObj_142211460& ct);
}

// src: PC_PDB_2019 0x142211460
PickableClassTraits_142211460 MakeClassTraits_142211460(VM_142211460& vm) {
    MemoryHeap_142211460* heap = vm.heap;
    ClassTraitsObj_142211460* ct = (ClassTraitsObj_142211460*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_events_GesturePhaseCI);
        ct->vtbl = &DAT_142ed4840;
    } else {
        ct = 0;
    }
    PickableClassTraits_142211460 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142211460* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_events_GesturePhaseCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_142211460* cls = (ClassObj_142211460*)heap->Alloc(0x70, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142ed48a0;
        cls->f0 = (const char*)&DAT_142c9c95c;
        cls->f1 = "begin";
        cls->f2 = (const char*)&DAT_142d8f0bc;
        cls->f3 = "update";
    }
    return result;
}
}   // namespace f4m_142211460

// @f4 0x1422116c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::MakeClassTraits   as3_obj_events_eventphase.cpp:66
namespace f4m_1422116d0 {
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
extern const ClassInfo AS3_fl_events_EventPhaseCI;
extern const void* const DAT_142ed3920[];
extern const void* const DAT_142ed3980[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142ed3920;
    }
    static Pickable<EventPhase> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class EventPhase;
}}

namespace Classes { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t AT_TARGET;
    uint32_t BUBBLING_PHASE;
    uint32_t CAPTURING_PHASE;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(ClassTraits::fl_events::EventPhase& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142ed3980;
        AT_TARGET = 2;
        BUBBLING_PHASE = 3;
        CAPTURING_PHASE = 1;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422116d0
Pickable<ClassTraits::fl_events::EventPhase> ClassTraits::fl_events::EventPhase::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<EventPhase> ctr(new (mh) EventPhase(vm, AS3_fl_events_EventPhaseCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_events::EventPhase> itr(static_cast<InstanceTraits::fl_events::EventPhase*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_events_EventPhaseCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_events::EventPhase> cl(new (mh) Classes::fl_events::EventPhase(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1422116d0

// @f4 0x142211d10
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::MakeClassTraits   as3_obj_events_stageorientation.cpp:70
namespace f4m_142211d20 {
struct MemoryHeap_142211d20 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142211d20*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211d20 {
    uint8_t unk00[0x30];
    MemoryHeap_142211d20* heap;
};

struct ClassTraitsObj_142211d20 {
    void* vtbl;
};

struct InstanceTraitsObj_142211d20 {
    void* vtbl;
};

struct ClassObj_142211d20 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
    const char* f4;
};

struct PickableClassTraits_142211d20 {
    ClassTraitsObj_142211d20* pV;
    PickableClassTraits_142211d20(ClassTraitsObj_142211d20* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_events_StageOrientationCI;
extern uint8_t DAT_142ed4e90;
extern uint8_t DAT_142ed4ef0;
void fl_Object_ctor(ClassTraitsObj_142211d20* self, VM_142211d20& vm, const void* ci);
InstanceTraitsObj_142211d20* fl_Object_ctor_2(void* mem, VM_142211d20& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_142211d20* ct, InstanceTraitsObj_142211d20* it);
void AS3_Class_ctor(ClassObj_142211d20* self, ClassTraitsObj_142211d20& ct);
}

// src: PC_PDB_2019 0x142211d20
PickableClassTraits_142211d20 MakeClassTraits_142211d20(VM_142211d20& vm) {
    MemoryHeap_142211d20* heap = vm.heap;
    ClassTraitsObj_142211d20* ct = (ClassTraitsObj_142211d20*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_events_StageOrientationCI);
        ct->vtbl = &DAT_142ed4e90;
    } else {
        ct = 0;
    }
    PickableClassTraits_142211d20 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142211d20* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_events_StageOrientationCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_142211d20* cls = (ClassObj_142211d20*)heap->Alloc(0x78, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142ed4ef0;
        cls->f0 = "default";
        cls->f1 = "rotatedLeft";
        cls->f2 = "rotatedRight";
        cls->f3 = "unknown";
        cls->f4 = "upsideDown";
    }
    return result;
}
}   // namespace f4m_142211d20

// @f4 0x1422123c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::MakeClassTraits   as3_obj_events_transformgestureevent.cpp:409
namespace f4m_1422123d0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_TransformGestureEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed23d0[];
extern const void* const DAT_142ed2350[];
extern const void* const DAT_142ed2430[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class TransformGestureEvent : public Traits
{
public:
    TransformGestureEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed2350;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class TransformGestureEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TransformGestureEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed23d0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class TransformGestureEventClass : public Class
{
public:
    __declspec(nothrow) explicit TransformGestureEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed2430;
        gesturePan = "gesturePan";
        gestureRotate = "gestureRotate";
        gestureSwipe = "gestureSwipe";
        gestureZoom = "gestureZoom";
    }

private:
    const char* gesturePan;
    const char* gestureRotate;
    const char* gestureSwipe;
    const char* gestureZoom;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422123d0
Pickable<Traits> TransformGestureEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TransformGestureEvent), 0)) TransformGestureEvent(vm, AS3_fl_events_TransformGestureEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TransformGestureEvent), 0))
            InstanceTraits::fl_events::TransformGestureEvent(vm, AS3_fl_events_TransformGestureEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TransformGestureEventClass), 0)) TransformGestureEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422123d0

// @f4 0x142212ed0
// Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent::MakeClassTraits   as3_obj_events_errorevent.cpp:176
namespace f4m_142212ee0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142212ee0)

struct Heap_142212ee0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_142212ee0 {
    uint64_t f0[6];
    Heap_142212ee0* MHeap;
};

struct Traits_142212ee0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142212ee0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142212ee0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_142212ee0 {
    Traits_142212ee0* p;
    Pickable_142212ee0(Traits_142212ee0* q) : p(q) {}
    Pickable_142212ee0(const Pickable_142212ee0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_ErrorEventCI;
extern "C" void* DAT_142ed13a0;
extern "C" void* DAT_142ed1320;
extern "C" void* DAT_142ed1400;
extern "C" void* DAT_142dd13c0;
extern "C" void fl_Object_ctor(Traits_142212ee0* t, VM_142212ee0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_142212ee0* t, VM_142212ee0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_142212ee0* t, InstTraits_142212ee0* it);
extern "C" void AS3_Class_ctor(Ctor_142212ee0* c, Traits_142212ee0* t);

Pickable_142212ee0 fl_events_ErrorEvent_MakeClassTraits(VM_142212ee0& vm) {
    Heap_142212ee0* heap = vm.MHeap;
    Traits_142212ee0* mem = static_cast<Traits_142212ee0*>(heap->Alloc(0xd0, 0));
    Pickable_142212ee0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_ErrorEventCI), mem->vftable = &DAT_142ed13a0, mem) : nullptr);
    InstTraits_142212ee0* mem2 = static_cast<InstTraits_142212ee0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_ErrorEventCI), mem2->vftable = &DAT_142ed1320, mem2) : nullptr);
    Ctor_142212ee0* mem3 = static_cast<Ctor_142212ee0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed1400;
        mem3->name = &DAT_142dd13c0;
    }
    return result;
}
}   // namespace f4m_142212ee0

// @f4 0x142213a50
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::MakeClassTraits   as3_obj_events_eventdispatcher.cpp:1627
namespace f4m_142213a60 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Slot28() = 0;
    virtual void Slot30() = 0;
    virtual void Slot38() = 0;
    virtual void Slot40() = 0;
    virtual void Slot48() = 0;
    __declspec(nothrow) virtual void* Alloc(uint64_t size, const AllocInfo* info) = 0;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

extern "C"
{
    extern const ClassInfo AS3_fl_events_EventDispatcherCI;
    extern const void* const DAT_142ed0d80[];
    extern const void* const DAT_142ed0d00[];
    extern const void* const DAT_142ed0de0[];
}

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" __declspec(nothrow) void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void ClassTraits_Traits_SetInstanceTraits(ClassTraits::Traits* classTraits, Pickable<InstanceTraits::Traits> instanceTraits);
extern "C" __declspec(nothrow) void AS3_Class_ctor(void* object, ClassTraits::Traits& traits);

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits)
    {
        AS3_Class_ctor(this, traits);
    }

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class EventDispatcher : public Traits
{
public:
    EventDispatcher(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed0d00;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class EventDispatcher : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    EventDispatcher(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed0d80;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class EventDispatcherClass : public Class
{
public:
    __declspec(nothrow) explicit EventDispatcherClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed0de0;
        (&member50)[0] = 0;
        (&member58)[0] = 0;
    }

private:
    void* member50;
    void* member58;
};
}

namespace ClassTraits
{
namespace fl_events
{
Pickable<Traits> EventDispatcher::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(EventDispatcher), 0)) EventDispatcher(vm, AS3_fl_events_EventDispatcherCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::EventDispatcher), 0))
            InstanceTraits::fl_events::EventDispatcher(vm, AS3_fl_events_EventDispatcherCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EventDispatcherClass), 0)) EventDispatcherClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142213a60

// @f4 0x1422141c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::MakeClassTraits   as3_obj_events_geolocationevent.cpp:340
namespace f4m_1422141d0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422141d0)

struct Heap_1422141d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422141d0 {
    uint64_t f0[6];
    Heap_1422141d0* MHeap;
};

struct Traits_1422141d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422141d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422141d0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_1422141d0 {
    Traits_1422141d0* p;
    Pickable_1422141d0(Traits_1422141d0* q) : p(q) {}
    Pickable_1422141d0(const Pickable_1422141d0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_GeolocationEventCI;
extern "C" void* DAT_142ed3750;
extern "C" void* DAT_142ed36d0;
extern "C" void* DAT_142ed37b0;
extern "C" void* DAT_142eaf21c;
extern "C" void fl_Object_ctor(Traits_1422141d0* t, VM_1422141d0* vm, void* ci);
extern "C" void fl_Object_ctor_2(InstTraits_1422141d0* t, VM_1422141d0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422141d0* t, InstTraits_1422141d0* it);
extern "C" void AS3_Class_ctor(Ctor_1422141d0* c, Traits_1422141d0* t);

Pickable_1422141d0 fl_events_GeolocationEvent_MakeClassTraits(VM_1422141d0& vm) {
    Heap_1422141d0* heap = vm.MHeap;
    Traits_1422141d0* mem = static_cast<Traits_1422141d0*>(heap->Alloc(0xd0, 0));
    Pickable_1422141d0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_GeolocationEventCI), mem->vftable = &DAT_142ed3750, mem) : nullptr);
    InstTraits_1422141d0* mem2 = static_cast<InstTraits_1422141d0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (fl_Object_ctor_2(mem2, &vm, &AS3_fl_events_GeolocationEventCI), mem2->vftable = &DAT_142ed36d0, mem2) : nullptr);
    Ctor_1422141d0* mem3 = static_cast<Ctor_1422141d0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &DAT_142ed37b0;
        mem3->name = &DAT_142eaf21c;
    }
    return result;
}
}   // namespace f4m_1422141d0

// @f4 0x1422142b0
// Scaleform::GFx::AS3::ClassTraits::fl_events::AppLifecycleEvent::MakeClassTraits   as3_obj_events_applifecycleevent.cpp:194
namespace f4m_1422142c0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_events_AppLifecycleEventCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed4ab0[];
extern const void* const DAT_142ed4a30[];
extern const void* const DAT_142ed4b10[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class AppLifecycleEvent : public Traits
{
public:
    AppLifecycleEvent(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ed4a30;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_events
{
class AppLifecycleEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    AppLifecycleEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed4ab0;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class AppLifecycleEventClass : public Class
{
public:
    __declspec(nothrow) explicit AppLifecycleEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed4b10;
        changeEvent = "onPause";
        changingEvent = "onResume";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422142c0
Pickable<Traits> AppLifecycleEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(AppLifecycleEvent), 0)) AppLifecycleEvent(vm, AS3_fl_events_AppLifecycleEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::AppLifecycleEvent), 0)) InstanceTraits::fl_events::AppLifecycleEvent(vm, AS3_fl_events_AppLifecycleEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(AppLifecycleEventClass), 0)) AppLifecycleEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422142c0

// @f4 0x1422143b0
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::MakeClassTraits   as3_obj_events_ieventdispatcher.cpp:67
namespace f4m_1422143c0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422143c0)

struct Heap_1422143c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422143c0 {
    uint64_t f0[6];
    Heap_1422143c0* MHeap;
};

struct Traits_1422143c0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422143c0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422143c0 {
    uint8_t data[80];
};

struct Pickable_1422143c0 {
    Traits_1422143c0* p;
    Pickable_1422143c0(Traits_1422143c0* q) : p(q) {}
    Pickable_1422143c0(const Pickable_1422143c0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_events_IEventDispatcherCI;
extern "C" void* DAT_142ed3d70;
extern "C" void fl_Object_ctor(Traits_1422143c0* t, VM_1422143c0* vm, void* ci);
extern "C" InstTraits_1422143c0* InstanceTraits_Interface_ctor(InstTraits_1422143c0* t, VM_1422143c0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422143c0* t, InstTraits_1422143c0* it);
extern "C" void AS3_Class_ctor(Ctor_1422143c0* c, Traits_1422143c0* t);

Pickable_1422143c0 fl_events_IEventDispatcher_MakeClassTraits(VM_1422143c0& vm) {
    Heap_1422143c0* heap = vm.MHeap;
    Traits_1422143c0* mem = static_cast<Traits_1422143c0*>(heap->Alloc(0xd0, 0));
    Pickable_1422143c0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_events_IEventDispatcherCI), mem->vftable = &DAT_142ed3d70, mem) : nullptr);
    InstTraits_1422143c0* mem2 = static_cast<InstTraits_1422143c0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_events_IEventDispatcherCI) : nullptr);
    Ctor_1422143c0* mem3 = static_cast<Ctor_1422143c0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422143c0

// @f4 0x142214710
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent>   as3_value.h:712
namespace f4m_142214720 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214720

// @f4 0x142214730
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>   as3_value.h:712
namespace f4m_142214740 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214740

// @f4 0x142214750
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>   as3_value.h:712
namespace f4m_142214760 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_3(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214760

// @f4 0x142214770
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>   as3_value.h:712
namespace f4m_142214780 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214780

// @f4 0x142214790
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::Event>   as3_value.h:712
namespace f4m_1422147a0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_5(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147a0

// @f4 0x1422147b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>   as3_value.h:712
namespace f4m_1422147c0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_6(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147c0

// @f4 0x1422147d0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent>   as3_value.h:712
namespace f4m_1422147e0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_7(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422147e0

// @f4 0x1422147f0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent>   as3_value.h:712
namespace f4m_142214800 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_8(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214800

// @f4 0x142214810
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent>   as3_value.h:712
namespace f4m_142214820 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_9(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214820

// @f4 0x142214830
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>   as3_value.h:712
namespace f4m_142214840 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_10(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214840

// @f4 0x142214850
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent>   as3_value.h:712
namespace f4m_142214860 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_11(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214860

// @f4 0x142214870
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>   as3_value.h:712
namespace f4m_142214880 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_12(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214880

// @f4 0x142214890
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent>   as3_value.h:712
namespace f4m_1422148a0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_13(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148a0

// @f4 0x1422148b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>   as3_value.h:712
namespace f4m_1422148c0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_14(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148c0

// @f4 0x1422148d0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent>   as3_value.h:712
namespace f4m_1422148e0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_15(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422148e0

// @f4 0x1422148f0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>   as3_value.h:712
namespace f4m_142214900 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_16(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214900

// @f4 0x142214910
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>   as3_value.h:712
namespace f4m_142214920 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_17(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214920

// @f4 0x142214930
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent>   as3_value.h:712
namespace f4m_142214940 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_18(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214940

// @f4 0x142214950
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>   as3_value.h:712
namespace f4m_142214960 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_19(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214960

// @f4 0x142214970
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>   as3_value.h:712
namespace f4m_142214980 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_20(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_142214980

// @f4 0x142214990
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent>   as3_value.h:712
namespace f4m_1422149a0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_21(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422149a0

// @f4 0x1422149b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent>   as3_value.h:712
namespace f4m_1422149c0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_22(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422149c0

// @f4 0x1422149d0
// Scaleform::GFx::ASString::operator=<Scaleform::GFx::AS3::Value>   as3_value.h:2553
namespace f4m_1422149e0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    char pad00[8];
    ASStringManager* pManager; // +8
    char pad10[8];
    unsigned int RefCount; // +0x18

    void ReleaseNode();
};

struct ASStringManager {
    char pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {
class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;

    unsigned int GetKind() const { return Flags & 0x1Fu; }
    bool IsNull() const {
        unsigned int k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && VStr == 0;
    }
};
}

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* node) {
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = node;
    }

    void Assign_1422149e0(const AS3::Value& v);
};

void ASString::Assign_1422149e0(const AS3::Value& v) {
    if (v.IsNull()) {
        AssignNode(&pNode->pManager->EmptyStringNode);
    } else {
        AssignNode(v.VStr);
    }
}

}
}
}   // namespace f4m_1422149e0

// @f4 0x1422154f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent>   as3_value.h:675
namespace f4m_142215500 {
// src: PC_PDB_2019 0x142215500
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>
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
namespace fl_events
{

class AsyncErrorEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>);
}   // namespace f4m_142215500

// @f4 0x142215500
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>   as3_value.h:675
namespace f4m_142215510 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class Object {};

namespace Instances {
namespace fl_events {

class AppLifecycleEvent : public Object {};

}  // namespace fl_events
}  // namespace Instances

class Value {
public:
    void Pick(Object* obj);

    template <class T>
    void Pick(Pickable<T> v);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142215510
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent> v) {
    this->Pick(v.pV);
}
}   // namespace f4m_142215510

// @f4 0x142215510
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>   as3_value.h:675
namespace f4m_142215520 {
// src: PC_PDB_2019 0x142215520
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::Event>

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

namespace Instances { namespace fl_events {

class Event : public Object
{
};

} } // namespace Instances::fl_events

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_events::Event>(
    Pickable<GFx::AS3::Instances::fl_events::Event> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_142215520

// @f4 0x142215520
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>   as3_value.h:675
namespace f4m_142215530 {
// src: PC_PDB_2019 0x142215530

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
namespace fl_events
{

class ErrorEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>);
}   // namespace f4m_142215530

// @f4 0x142215530
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::Event>   as3_value.h:675
namespace f4m_142215540 {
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
namespace fl_events
{
class FocusEvent : public Object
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

// src: PC_PDB_2019 0x142215540
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::FocusEvent>(Pickable<Instances::fl_events::FocusEvent>);

}
}
}
}   // namespace f4m_142215540

// @f4 0x142215540
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>   as3_value.h:675
namespace f4m_142215550 {
// src: PC_PDB_2019 0x142215550
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>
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
namespace fl_events
{

class EventDispatcher : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>);
}   // namespace f4m_142215550

// @f4 0x142215550
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent>   as3_value.h:675
namespace f4m_142215560 {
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
namespace fl_events
{
class GestureEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215560
template void Value::Pick<Instances::fl_events::GestureEvent>(Pickable<Instances::fl_events::GestureEvent> p);
}
}
}
}   // namespace f4m_142215560

// @f4 0x142215560
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent>   as3_value.h:675
namespace f4m_142215570 {
// src: PC_PDB_2019 0x142215570

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Pickable<T> p)
    {
        Pick((Object*)p.pObject);
    }
};

namespace Instances
{
namespace fl_events
{
class GeolocationEvent;
}
} // namespace Instances

template void Value::Pick(Pickable<Instances::fl_events::GeolocationEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142215570

// @f4 0x142215570
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent>   as3_value.h:675
namespace f4m_142215580 {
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
namespace fl_events
{
class IOErrorEvent : public Object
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

// src: PC_PDB_2019 0x142215580
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::IOErrorEvent>(Pickable<Instances::fl_events::IOErrorEvent>);

}
}
}
}   // namespace f4m_142215580

// @f4 0x142215580
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>   as3_value.h:675
namespace f4m_142215590 {
// src: PC_PDB_2019 0x142215590

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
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

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl_events
{

// The event the Flash player sends when the input method editor state changes.
class IMEEvent : public Object
{
public:
    unsigned __int64 m_data;      // 0x10
};

}  // namespace fl_events
}  // namespace Instances

template void Value::Pick<Instances::fl_events::IMEEvent>(Pickable<Instances::fl_events::IMEEvent> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142215590

// @f4 0x142215590
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent>   as3_value.h:675
namespace f4m_1422155a0 {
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
namespace fl_events
{
class MouseEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1422155a0
template void Value::Pick<Instances::fl_events::MouseEvent>(Pickable<Instances::fl_events::MouseEvent> p);
}
}
}
}   // namespace f4m_1422155a0

// @f4 0x1422155a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>   as3_value.h:675
namespace f4m_1422155b0 {
// src: PC_PDB_2019 0x1422155b0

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
namespace fl_events
{

class KeyboardEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>);
}   // namespace f4m_1422155b0

// @f4 0x1422155b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent>   as3_value.h:675
namespace f4m_1422155c0 {
// src: PC_PDB_2019 0x1422155c0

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
namespace fl_events
{
class PressAndTapGestureEvent;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_events::PressAndTapGestureEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422155c0

// @f4 0x1422155c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>   as3_value.h:675
namespace f4m_1422155d0 {
// src: PC_PDB_2019 0x1422155d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>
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
namespace fl_events
{

class NetStatusEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>);
}   // namespace f4m_1422155d0

// @f4 0x1422155d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent>   as3_value.h:675
namespace f4m_1422155e0 {
// src: PC_PDB_2019 0x1422155e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>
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
namespace fl_events
{

class StageOrientationEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>);
}   // namespace f4m_1422155e0

// @f4 0x1422155e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>   as3_value.h:675
namespace f4m_1422155f0 {
// src: PC_PDB_2019 0x1422155f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>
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
namespace fl_events
{

class ProgressEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>);
}   // namespace f4m_1422155f0

// @f4 0x1422155f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>   as3_value.h:675
namespace f4m_142215600 {
// src: PC_PDB_2019 0x142215600
//
// Scaleform::GFx::AS3::Value::Pick<fl_events::TextEvent>: a pickable instance is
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
				namespace fl_events
				{
					class TextEvent : public Object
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TextEvent> a_value);
}   // namespace f4m_142215600

// @f4 0x142215600
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent>   as3_value.h:675
namespace f4m_142215610 {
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
namespace fl_events
{
class StatusEvent : public Object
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

// src: PC_PDB_2019 0x142215610
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::StatusEvent>(Pickable<Instances::fl_events::StatusEvent>);

}
}
}
}   // namespace f4m_142215610

// @f4 0x142215610
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>   as3_value.h:675
namespace f4m_142215620 {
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
    namespace fl_events
    {
        class TouchEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215620
template void Value::Pick<Instances::fl_events::TouchEvent>(Pickable<Instances::fl_events::TouchEvent> p);
}
}
}
}   // namespace f4m_142215620

// @f4 0x142215620
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>   as3_value.h:675
namespace f4m_142215630 {
// src: PC_PDB_2019 0x142215630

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
namespace fl_events
{

class TimerEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>);
}   // namespace f4m_142215630

// @f4 0x142215630
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent>   as3_value.h:675
namespace f4m_142215640 {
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
    namespace fl_events
    {
        class TransformGestureEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215640
template void Value::Pick<Instances::fl_events::TransformGestureEvent>(Pickable<Instances::fl_events::TransformGestureEvent> p);
}
}
}
}   // namespace f4m_142215640

// @f4 0x142215640
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent>   as3_value.h:675
namespace f4m_142215650 {
// src: PC_PDB_2019 0x142215650
namespace Scaleform { namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* object);
};

struct Pickable
{
    Object* m_object;
};

}}}

void AS3_Value_Pick_2(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable v)
{
    self->Pick(v.m_object);
}
}   // namespace f4m_142215650

// @f4 0x142216560
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:238
namespace f4m_142216570 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ed0b30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_events_AccelerometerEvent_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ed0b30;
    return object;
}
}   // namespace f4m_142216570

// @f4 0x142216590
// Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:219
namespace f4m_1422165a0 {
extern uint8_t DAT_142ed0b90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AccelerometerEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0b90);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422165a0

// @f4 0x1422165c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:198
namespace f4m_1422165d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0ab0[];
void fl_Object_ctor_2(void*);

void* fl_events_AccelerometerEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed0ab0;
    return apArg1;
}
}   // namespace f4m_1422165d0

// @f4 0x1422165f0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::AccelerometerEvent   as3_obj_events_accelerometerevent.cpp:59
namespace f4m_142216600 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed09f0;

struct Counted_142216600 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_142216600 {
    uint8_t unk00[0x208];
    char* unk208;
};

struct Mid_142216600 {
    uint8_t unk00[0x10];
    Object_142216600* unk10;
};

struct Outer_142216600 {
    uint8_t unk00[0x80];
    Mid_142216600* unk80;
};

struct Target_142216600 {
    const void* vtable;
    uint8_t unk08[0x20];
    Outer_142216600* unk28;
    uint8_t unk30[0x10];
    Counted_142216600* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
};
void fl_Object_ctor_3(Object_142216d30*);

Target_142216600* fl_events_AccelerometerEvent_ctor_4(Target_142216600* object)
{
    fl_Object_ctor_3((Object_142216d30*)object);
    object->vtable = &DAT_142ed0780;

    Outer_142216600* outer = object->unk28;
    Mid_142216600* mid = outer->unk80;
    Object_142216600* buffer = mid->unk10;
    char* bytes = buffer->unk208;
    void* zero = 0;
    Counted_142216600* counted = (Counted_142216600*)(bytes + 0x40);

    object->unk40 = counted;
    ++counted->refCount;
    object->unk48 = zero;
    (&object->unk50)[0] = zero;
    object->unk5c &= 0xc0;
    const void* finalVtable = &DAT_142ed09f0;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace f4m_142216600

// @f4 0x142216660
// Scaleform::GFx::AS3::ClassTraits::fl_events::ActivityEvent::ActivityEvent   as3_obj_events_activityevent.cpp:75
namespace f4m_142216670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0eb0[];
void fl_Object_ctor(void*);

void* fl_events_ActivityEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed0eb0;
    return apArg1;
}
}   // namespace f4m_142216670

// @f4 0x142216690
// Scaleform::GFx::AS3::Classes::fl_events::ActivityEvent::ActivityEvent   as3_obj_events_activityevent.cpp:56
namespace f4m_1422166a0 {
extern uint8_t DAT_142ed0f10[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ActivityEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0f10);
  argument1[10] = (uint64_t)"activity";
  return argument1;
}
}   // namespace f4m_1422166a0

// @f4 0x1422166c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::AppLifecycleEvent::AppLifecycleEvent   as3_obj_events_applifecycleevent.cpp:187
namespace f4m_1422166d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4ab0[];
void fl_Object_ctor(void*);

void* fl_events_AppLifecycleEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4ab0;
    return apArg1;
}
}   // namespace f4m_1422166d0

// @f4 0x1422166f0
// Scaleform::GFx::AS3::Classes::fl_events::AppLifecycleEvent::AppLifecycleEvent   as3_obj_events_applifecycleevent.cpp:167
namespace f4m_142216700 {
extern uint8_t DAT_142ed4b10[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AppLifecycleEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4b10);
  argument1[10] = (uint64_t)"onPause";
  argument1[0xb] = (uint64_t)"onResume";
  return argument1;
}
}   // namespace f4m_142216700

// @f4 0x142216730
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AppLifecycleEvent::AppLifecycleEvent   as3_obj_events_applifecycleevent.cpp:145
namespace f4m_142216740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4a30[];
void fl_Object_ctor_2(void*);

void* fl_events_AppLifecycleEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed4a30;
    return apArg1;
}
}   // namespace f4m_142216740

// @f4 0x142216820
// Scaleform::GFx::AS3::ClassTraits::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:112
namespace f4m_142216830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1610[];
void fl_Object_ctor(void*);

void* fl_events_AsyncErrorEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1610;
    return apArg1;
}
}   // namespace f4m_142216830

// @f4 0x142216850
// Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:93
namespace f4m_142216860 {
extern uint8_t DAT_142ed1670[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_AsyncErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1670);
  argument1[10] = (uint64_t)"asyncError";
  return argument1;
}
}   // namespace f4m_142216860

// @f4 0x142216880
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:72
namespace f4m_142216890 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1590[];
void fl_Object_ctor_2(void*);

void* fl_events_AsyncErrorEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1590;
    return apArg1;
}
}   // namespace f4m_142216890

// @f4 0x1422168b0
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:38
namespace f4m_1422168c0 {
extern uint8_t DAT_142ed14d0[];
extern void fl_events_TextEvent_ctor(void);

uint64_t * fl_events_AsyncErrorEvent_ctor_4(uint64_t *argument1)
{
  fl_events_TextEvent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed14d0);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_1422168c0

// @f4 0x1422168f0
// Scaleform::GFx::AS3::ClassTraits::fl_events::ContextMenuEvent::ContextMenuEvent   as3_obj_events_contextmenuevent.cpp:82
namespace f4m_142216900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1750[];
void fl_Object_ctor(void*);

void* fl_events_ContextMenuEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1750;
    return apArg1;
}
}   // namespace f4m_142216900

// @f4 0x142216920
// Scaleform::GFx::AS3::Classes::fl_events::ContextMenuEvent::ContextMenuEvent   as3_obj_events_contextmenuevent.cpp:62
namespace f4m_142216930 {
extern uint8_t DAT_142ed17b0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ContextMenuEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed17b0);
  argument1[10] = (uint64_t)"menuItemSelect";
  argument1[0xb] = (uint64_t)"menuSelect";
  return argument1;
}
}   // namespace f4m_142216930

// @f4 0x142216960
// Scaleform::GFx::AS3::ClassTraits::fl_events::DataEvent::DataEvent   as3_obj_events_dataevent.cpp:77
namespace f4m_142216970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed18a0[];
void fl_Object_ctor(void*);

void* fl_events_DataEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed18a0;
    return apArg1;
}
}   // namespace f4m_142216970

// @f4 0x142216990
// Scaleform::GFx::AS3::Classes::fl_events::DataEvent::DataEvent   as3_obj_events_dataevent.cpp:57
namespace f4m_1422169a0 {
extern uint8_t DAT_142dcedf8[];
extern uint8_t DAT_142ed1900[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_DataEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1900);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142dcedf8);
  argument1[0xb] = (uint64_t)"uploadCompleteData";
  return argument1;
}
}   // namespace f4m_1422169a0

// @f4 0x1422169d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:169
namespace f4m_1422169e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed13a0[];
void fl_Object_ctor(void*);

void* fl_events_ErrorEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed13a0;
    return apArg1;
}
}   // namespace f4m_1422169e0

// @f4 0x142216a00
// Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:150
namespace f4m_142216a10 {
extern uint8_t DAT_142ed1400[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1400);
  argument1[10] = (uint64_t)"error";
  return argument1;
}
}   // namespace f4m_142216a10

// @f4 0x142216a30
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:129
namespace f4m_142216a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1320[];
void fl_Object_ctor_2(void*);

void* fl_events_ErrorEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1320;
    return apArg1;
}
}   // namespace f4m_142216a40

// @f4 0x142216a60
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::ErrorEvent   as3_obj_events_errorevent.cpp:45
namespace f4m_142216a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1260[];
void fl_events_TextEvent_ctor(void*);

void* fl_events_ErrorEvent_ctor_4(Object* apArg1)
{
    fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = DAT_142ed1260;
    return apArg1;
}
}   // namespace f4m_142216a70

// @f4 0x142216a90
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::Event   as3_obj_events_event.cpp:498
namespace f4m_142216aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed08c0[];
void fl_Object_ctor(void*);

void* fl_events_Event_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed08c0;
    return apArg1;
}
}   // namespace f4m_142216aa0

// @f4 0x142216ac0
// Scaleform::GFx::AS3::Classes::fl_events::Event::Event   as3_obj_events_event.cpp:442
namespace f4m_142216ad0 {
extern uint8_t DAT_142d387cc[];
extern uint8_t DAT_142eaf13c[];
extern uint8_t DAT_142ed0920[];
extern uint8_t DAT_142ed1a94[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_Event_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed0920);
  argument1[10] = (uint64_t)"activate";
  argument1[0xb] = (uint64_t)"added";
  argument1[0xc] = (uint64_t)"addedToStage";
  argument1[0xd] = (uint64_t)"cancel";
  argument1[0xe] = (uint64_t)"change";
  argument1[0xf] = (uint64_t)"close";
  argument1[0x10] = (uint64_t)"closing";
  argument1[0x11] = (uint64_t)"complete";
  argument1[0x12] = (uint64_t)"connect";
  argument1[0x13] = (uint64_t)"deactivate";
  argument1[0x14] = (uint64_t)"displaying";
  argument1[0x15] = (uint64_t)"enterFrame";
  argument1[0x16] = (uint64_t)"exiting";
  argument1[0x17] = (uint64_t)"exitFrame";
  argument1[0x18] = (uint64_t)"frameConstructed";
  argument1[0x19] = (uint64_t)"fullScreen";
  argument1[0x1a] = (uint64_t)"htmlBoundsChange";
  argument1[0x1b] = (uint64_t)"htmlDOMInitialize";
  argument1[0x1c] = (uint64_t)"htmlRender";
  argument1[0x1d] = reinterpret_cast<uint64_t>(DAT_142ed1a94);
  argument1[0x1e] = reinterpret_cast<uint64_t>(DAT_142eaf13c);
  argument1[0x1f] = (uint64_t)"locationChange";
  argument1[0x20] = (uint64_t)"mouseLeave";
  argument1[0x21] = (uint64_t)"networkChange";
  argument1[0x22] = reinterpret_cast<uint64_t>(DAT_142d387cc);
  argument1[0x23] = (uint64_t)"removed";
  argument1[0x24] = (uint64_t)"removedFromStage";
  argument1[0x25] = (uint64_t)"render";
  argument1[0x26] = (uint64_t)"resize";
  argument1[0x27] = (uint64_t)"scroll";
  argument1[0x28] = (uint64_t)"select";
  argument1[0x29] = (uint64_t)"soundComplete";
  argument1[0x2a] = (uint64_t)"tabChildrenChange";
  argument1[0x2b] = (uint64_t)"tabEnabledChange";
  argument1[0x2c] = (uint64_t)"tabIndexChange";
  argument1[0x2d] = (uint64_t)"unload";
  argument1[0x2e] = (uint64_t)"userIdle";
  argument1[0x2f] = (uint64_t)"userPresent";
  return argument1;
}
}   // namespace f4m_142216ad0

// @f4 0x142216cf0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::Event   as3_obj_events_event.cpp:384
namespace f4m_142216d00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0840[];
void fl_Object_ctor_2(void*);

void* fl_events_Event_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed0840;
    return apArg1;
}
}   // namespace f4m_142216d00

// @f4 0x142216d20
// Scaleform::GFx::AS3::Instances::fl_events::Event::Event   as3_obj_events_event.cpp:73
namespace f4m_142216d30 {
struct RefCounted_142216d30 {
    uint8_t unk00[0x18];
    long refCount;   
};

struct Inner_142216d30 {
    uint8_t unk00[0x208];
    uint8_t* ptr208;          
};

struct Mid_142216d30 {
    uint8_t unk00[0x10];
    Inner_142216d30* inner;   
};

struct Outer_142216d30 {
    uint8_t unk00[0x80];
    Mid_142216d30* mid;       
};

struct Object_142216d30 {
    const void* vtable;       
    uint8_t unk08[0x28 - 0x08];
    Outer_142216d30* outer;   
    uint8_t unk30[0x40 - 0x30];
    RefCounted_142216d30* ref; 
    uint64_t unk48;           
    uint64_t unk50;           
    uint32_t unk58;           
    uint8_t flags5c;          
};

void fl_Object_ctor_3(Object_142216d30* object);

extern const char DAT_142ed0780;

Object_142216d30* fl_events_Event_ctor_4(Object_142216d30* object)
{
    fl_Object_ctor_3(object);
    object->vtable = &DAT_142ed0780;
    Outer_142216d30* outer = object->outer;
    Mid_142216d30* mid = outer->mid;
    Inner_142216d30* inner = mid->inner;
    RefCounted_142216d30* ref = (RefCounted_142216d30*)(inner->ptr208 + 0x40);
    object->ref = ref;
    ++ref->refCount;
    uint64_t* qwords = (uint64_t*)object;
    qwords[9] = 0;
    qwords[10] = 0;
    object->flags5c &= 0xc0;
    object->unk58 = 2;
    return object;
}
}   // namespace f4m_142216d30

// @f4 0x142216d80
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1620
namespace f4m_142216d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d80[];
void fl_Object_ctor(void*);

void* fl_events_EventDispatcher_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed0d80;
    return apArg1;
}
}   // namespace f4m_142216d90

// @f4 0x142216db0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1189
namespace f4m_142216dc0 {
// src: PC_PDB_2019 0x142216dc0
extern "C" uint8_t DAT_142ed0de0[];
extern "C" void* AS3_Class_ctor(void* self, void* t);
struct Class { void* vtable; uint8_t pad[0x48]; void* traits1; void* traits2; };
void* fl_events_EventDispatcher_ctor_2(Class* self, void* t)
{
    AS3_Class_ctor(self, t);
    self->vtable = DAT_142ed0de0;
    self->traits1 = nullptr;
    self->traits2 = nullptr;
    return self;
}
}   // namespace f4m_142216dc0

// @f4 0x142216de0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:1169
namespace f4m_142216df0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed0d00[];
void fl_Object_ctor_2(void*);

void* fl_events_EventDispatcher_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed0d00;
    return apArg1;
}
}   // namespace f4m_142216df0

// @f4 0x142216e10
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcher   as3_obj_events_eventdispatcher.cpp:78
namespace f4m_142216e20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char DAT_142ed0c60[];
void fl_Object_ctor_3(void*, void*);

void* fl_events_EventDispatcher_ctor_4(Object* apArg1, Object2* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0c60;
    apArg1->m40 = apArg2->m80;
    apArg1->m48 = 0;
    apArg1->m50 = 1;
    return apArg1;
}
}   // namespace f4m_142216e20

// @f4 0x142216e70
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::EventPhase   as3_obj_events_eventphase.cpp:59
namespace f4m_142216e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3920[];
void fl_Object_ctor(void*);

void* fl_events_EventPhase_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3920;
    return apArg1;
}
}   // namespace f4m_142216e80

// @f4 0x142216ea0
// Scaleform::GFx::AS3::Classes::fl_events::EventPhase::EventPhase   as3_obj_events_eventphase.cpp:38
namespace f4m_142216eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ed3980[];
void AS3_Class_ctor(void*);

void* fl_events_EventPhase_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ed3980;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    apArg1->m58 = 1;
    return apArg1;
}
}   // namespace f4m_142216eb0

// @f4 0x142216ee0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:291
namespace f4m_142216ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d90[];
void fl_Object_ctor(void*);

void* fl_events_FocusEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2d90;
    return apArg1;
}
}   // namespace f4m_142216ef0

// @f4 0x142216f10
// Scaleform::GFx::AS3::Classes::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:269
namespace f4m_142216f20 {
extern uint8_t DAT_142ed2df0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_FocusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2df0);
  argument1[10] = (uint64_t)"focusIn";
  argument1[0xb] = (uint64_t)"focusOut";
  argument1[0xc] = (uint64_t)"keyFocusChange";
  argument1[0xd] = (uint64_t)"mouseFocusChange";
  return argument1;
}
}   // namespace f4m_142216f20

// @f4 0x142216f60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:245
namespace f4m_142216f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2d10[];
void fl_Object_ctor_2(void*);

void* fl_events_FocusEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2d10;
    return apArg1;
}
}   // namespace f4m_142216f70

// @f4 0x142216f90
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::FocusEvent   as3_obj_events_focusevent.cpp:62
namespace f4m_142216fa0 {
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
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    void* m68; // +0x68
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

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed2c50[];
void fl_Object_ctor_3(void*);

void* fl_events_FocusEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed2c50;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    (&apArg1->m64)[0] = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_142216fa0

// @f4 0x142217000
// Scaleform::GFx::AS3::ClassTraits::fl_events::FullScreenEvent::FullScreenEvent   as3_obj_events_fullscreenevent.cpp:73
namespace f4m_142217010 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct ClassInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void fl_Object_ctor(void* self, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::ClassInfo const& ci);
extern const void* DAT_142ed3ad0;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
namespace fl_events {

class FullScreenEvent {
public:
    const void* vtable;
    FullScreenEvent(VM& vm, ClassInfo const& ci);
};

// src: PC_PDB_2019 0x142217010
FullScreenEvent::FullScreenEvent(VM& vm, ClassInfo const& ci) {
    fl_Object_ctor(this, vm, ci);
    vtable = &DAT_142ed3ad0;
}

} // namespace fl_events
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142217010

// @f4 0x142217030
// Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent::FullScreenEvent   as3_obj_events_fullscreenevent.cpp:54
namespace f4m_142217040 {
extern uint8_t DAT_142ed3b30[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_FullScreenEvent_ctor(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3b30);
  argument1[10] = (uint64_t)"fullScreen";
  return argument1;
}
}   // namespace f4m_142217040

// @f4 0x142217060
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:333
namespace f4m_142217070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3750[];
void fl_Object_ctor(void*);

void* fl_events_GeolocationEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3750;
    return apArg1;
}
}   // namespace f4m_142217070

// @f4 0x142217090
// Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:314
namespace f4m_1422170a0 {
extern uint8_t DAT_142ed37b0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GeolocationEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed37b0);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422170a0

// @f4 0x1422170c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:293
namespace f4m_1422170d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed36d0[];
void fl_Object_ctor_2(void*);

void* fl_events_GeolocationEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed36d0;
    return apArg1;
}
}   // namespace f4m_1422170d0

// @f4 0x1422170f0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::GeolocationEvent   as3_obj_events_geolocationevent.cpp:75
namespace f4m_142217100 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed3610;

struct Counted_142216600 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_142216600 {
    uint8_t unk00[0x208];
    char* unk208;
};

struct Mid_142216600 {
    uint8_t unk00[0x10];
    Object_142216600* unk10;
};

struct Outer_142216600 {
    uint8_t unk00[0x80];
    Mid_142216600* unk80;
};

struct Target_142216600 {
    const void* vtable;
    uint8_t unk08[0x20];
    Outer_142216600* unk28;
    uint8_t unk30[0x10];
    Counted_142216600* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
};
void fl_Object_ctor_3(Object_142216d30*);

Target_142216600* fl_events_AccelerometerEvent_ctor_4(Target_142216600* object)
{
    fl_Object_ctor_3((Object_142216d30*)object);
    object->vtable = &DAT_142ed0780;

    Outer_142216600* outer = object->unk28;
    Mid_142216600* mid = outer->unk80;
    Object_142216600* buffer = mid->unk10;
    char* bytes = buffer->unk208;
    void* zero = 0;
    Counted_142216600* counted = (Counted_142216600*)(bytes + 0x40);

    object->unk40 = counted;
    ++counted->refCount;
    object->unk48 = zero;
    (&object->unk50)[0] = zero;
    object->unk5c &= 0xc0;
    const void* finalVtable = &DAT_142ed3610;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace f4m_142217100

// @f4 0x142217160
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:478
namespace f4m_142217170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2160[];
void fl_Object_ctor(void*);

void* fl_events_GestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2160;
    return apArg1;
}
}   // namespace f4m_142217170

// @f4 0x142217190
// Scaleform::GFx::AS3::Classes::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:459
namespace f4m_1422171a0 {
extern uint8_t DAT_142ed21c0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed21c0);
  argument1[10] = (uint64_t)"gestureTwoFingerTap";
  return argument1;
}
}   // namespace f4m_1422171a0

// @f4 0x1422171c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:438
namespace f4m_1422171d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed20e0[];
void fl_Object_ctor_2(void*);

void* fl_events_GestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed20e0;
    return apArg1;
}
}   // namespace f4m_1422171d0

// @f4 0x1422171f0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::GestureEvent   as3_obj_events_gestureevent.cpp:81
namespace f4m_142217200 {
// The virtual function tables of the event classes; the shared symbols do not name them.
extern const void* const DAT_142ed0780[];
extern const void* const DAT_142ed2020[];

namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* nextAllocation;
    uint32_t referenceCount;
};

struct ASStringManager {
    uint8_t internTable[0x208];
    ASStringNode* builtins;
};

struct VM {
    void* heap;
    void* fileLoader;
    ASStringManager* strings;
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t traitData[0x80];
    VM* vm;
};
}

class ASString {
public:
    explicit ASString(ASStringNode& node) : node(&node) { ++this->node->referenceCount; }

private:
    ASStringNode* node;
};

namespace Instances { namespace fl {

class Object {
public:
    virtual ~Object();

protected:
    explicit Object(InstanceTraits::Traits& t);
    InstanceTraits::Traits* GetTraits() const { return traits; }

private:
    void* collector;
    Object* next;
    Object* prev;
    uint32_t referenceCount;
    InstanceTraits::Traits* traits;
    void* dynamicSlots;
    void* weakProxy;
};

} namespace fl_events {

template <class T>
class SPtr {
public:
    SPtr() { ptr = 0; }
private:
    T* ptr;
};

// Stands for Event's own virtual function table, which the shared symbols do not name: sets it where the
// compiler would.
class __declspec(novtable) EventTable : public fl::Object {
protected:
    explicit EventTable(InstanceTraits::Traits& t) : fl::Object(t)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ed0780;
    }
};

class __declspec(novtable) Event : public EventTable {
protected:
    explicit Event(InstanceTraits::Traits& t)
        : EventTable(t), type(GetTraits()->vm->strings->builtins[2])
    {
        bubbles = false;
        cancelable = false;
        defaultPrevented = false;
        needsCloning = false;
        propagationStopped = false;
        immediatePropagationStopped = false;
        eventPhase = 2;
    }

private:
    ASString type;
    SPtr<fl::Object> target;
    SPtr<fl::Object> currentTarget;
    uint32_t eventPhase;
    bool bubbles : 1;
    bool cancelable : 1;
    bool defaultPrevented : 1;
    bool needsCloning : 1;
    bool propagationStopped : 1;
    bool immediatePropagationStopped : 1;
};

// Stands for GestureEvent's own virtual function table in the same way.
class __declspec(novtable) GestureEventTable : public Event {
protected:
    explicit GestureEventTable(InstanceTraits::Traits& t) : Event(t)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ed2020;
    }
};

class __declspec(novtable) GestureEvent : public GestureEventTable {
protected:
    explicit GestureEvent(InstanceTraits::Traits& t);

private:
    enum PhaseType { kAll, kBegin };

    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    double LocalX;
    double LocalY;
    double StageX;
    double StageY;
    PhaseType Phase;
    bool LocalInitialized;
};

// src: PC_PDB_2019 0x142217200
GestureEvent::GestureEvent(InstanceTraits::Traits& t) : GestureEventTable(t)
{
    CtrlKey = ShiftKey = CommandKey = ControlKey = false;
    AltKey = false;
    LocalY = 0.0;
    LocalX = 0.0;
    StageY = 0.0;
    StageX = 0.0;
    Phase = kBegin;
    LocalInitialized = false;
}

} } } } }
}   // namespace f4m_142217200

// @f4 0x142217280
// Scaleform::GFx::AS3::ClassTraits::fl_events::GesturePhase::GesturePhase   as3_obj_events_gesturephase.cpp:61
namespace f4m_142217290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4840[];
void fl_Object_ctor(void*);

void* fl_events_GesturePhase_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4840;
    return apArg1;
}
}   // namespace f4m_142217290

// @f4 0x1422172b0
// Scaleform::GFx::AS3::Classes::fl_events::GesturePhase::GesturePhase   as3_obj_events_gesturephase.cpp:39
namespace f4m_1422172c0 {
extern uint8_t DAT_142c9c95c[];
extern uint8_t DAT_142d8f0bc[];
extern uint8_t DAT_142ed48a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_GesturePhase_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed48a0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9c95c);
  argument1[0xb] = (uint64_t)"begin";
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142d8f0bc);
  argument1[0xd] = (uint64_t)"update";
  return argument1;
}
}   // namespace f4m_1422172c0

// @f4 0x142217300
// Scaleform::GFx::AS3::ClassTraits::fl_events::HTTPStatusEvent::HTTPStatusEvent   as3_obj_events_httpstatusevent.cpp:84
namespace f4m_142217310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3c20[];
void fl_Object_ctor(void*);

void* fl_events_HTTPStatusEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3c20;
    return apArg1;
}
}   // namespace f4m_142217310

// @f4 0x142217330
// Scaleform::GFx::AS3::Classes::fl_events::HTTPStatusEvent::HTTPStatusEvent   as3_obj_events_httpstatusevent.cpp:64
namespace f4m_142217340 {
extern uint8_t DAT_142ed3c80[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_HTTPStatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3c80);
  argument1[10] = (uint64_t)"httpResponseStatus";
  argument1[0xb] = (uint64_t)"httpStatus";
  return argument1;
}
}   // namespace f4m_142217340

// @f4 0x142217370
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::IEventDispatcher   as3_obj_events_ieventdispatcher.cpp:60
namespace f4m_142217380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3d70[];
void fl_Object_ctor(void*);

void* fl_events_IEventDispatcher_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3d70;
    return apArg1;
}
}   // namespace f4m_142217380

// @f4 0x1422173a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:129
namespace f4m_1422173b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3f10[];
void fl_Object_ctor(void*);

void* fl_events_IMEEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3f10;
    return apArg1;
}
}   // namespace f4m_1422173b0

// @f4 0x1422173d0
// Scaleform::GFx::AS3::Classes::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:110
namespace f4m_1422173e0 {
extern uint8_t DAT_142ed3f70[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_IMEEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3f70);
  argument1[10] = (uint64_t)"imeComposition";
  return argument1;
}
}   // namespace f4m_1422173e0

// @f4 0x142217400
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:89
namespace f4m_142217410 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3e90[];
void fl_Object_ctor_2(void*);

void* fl_events_IMEEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed3e90;
    return apArg1;
}
}   // namespace f4m_142217410

// @f4 0x142217430
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::IMEEvent   as3_obj_events_imeevent.cpp:42
namespace f4m_142217440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3dd0[];
void fl_events_TextEvent_ctor(void*);

void* fl_events_IMEEvent_ctor_4(Object* apArg1)
{
    fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = DAT_142ed3dd0;
    return apArg1;
}
}   // namespace f4m_142217440

// @f4 0x142217460
// Scaleform::GFx::AS3::ClassTraits::fl_events::IOErrorEvent::IOErrorEvent   as3_obj_events_ioerrorevent.cpp:185
namespace f4m_142217470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3000[];
void fl_Object_ctor(void*);

void* fl_events_IOErrorEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3000;
    return apArg1;
}
}   // namespace f4m_142217470

// @f4 0x142217490
// Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent::IOErrorEvent   as3_obj_events_ioerrorevent.cpp:166
namespace f4m_1422174a0 {
extern uint8_t DAT_142ed3060[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_IOErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3060);
  argument1[10] = (uint64_t)"ioError";
  return argument1;
}
}   // namespace f4m_1422174a0

// @f4 0x1422174c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent::IOErrorEvent   as3_obj_events_ioerrorevent.cpp:145
namespace f4m_1422174d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2f80[];
void fl_Object_ctor_2(void*);

void* fl_events_IOErrorEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2f80;
    return apArg1;
}
}   // namespace f4m_1422174d0

// @f4 0x1422174f0
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::IOErrorEvent   as3_obj_events_ioerrorevent.cpp:48
namespace f4m_142217500 {
extern uint8_t DAT_142ed2ec0[];
extern void fl_events_TextEvent_ctor(void);

uint64_t * fl_events_IOErrorEvent_ctor_4(uint64_t *argument1)
{
  int *value1;
  int64_t value2;

  fl_events_TextEvent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2ec0);
  value2 = **(int64_t **)(*(int64_t *)(argument1[5] + 0x80) + 0x10);
  argument1[0xe] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument1;
}
}   // namespace f4m_142217500

// @f4 0x142217540
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:360
namespace f4m_142217550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed28b0[];
void fl_Object_ctor(void*);

void* fl_events_KeyboardEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed28b0;
    return apArg1;
}
}   // namespace f4m_142217550

// @f4 0x142217570
// Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:340
namespace f4m_142217580 {
extern uint8_t DAT_142ed2910[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_KeyboardEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2910);
  argument1[10] = (uint64_t)"keyDown";
  argument1[0xb] = (uint64_t)"keyUp";
  return argument1;
}
}   // namespace f4m_142217580

// @f4 0x1422175b0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:318
namespace f4m_1422175c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2830[];
void fl_Object_ctor_2(void*);

void* fl_events_KeyboardEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2830;
    return apArg1;
}
}   // namespace f4m_1422175c0

// @f4 0x1422175e0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:78
namespace f4m_1422175f0 {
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
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    int m70; // +0x70
    unsigned int m74; // +0x74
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

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed2770[];
void fl_Object_ctor_3(void*);

void* fl_events_KeyboardEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed2770;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0xff00;
    (&apArg1->m74)[0] = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_1422175f0

// @f4 0x1422176c0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener::Listener   as3_obj_events_eventdispatcher.h:141
namespace f4m_1422176d0 {
struct Source_1422176d0
{
    uint32_t flags;               
    uint32_t unk04;               
    uint64_t field08;             
    uint64_t field10;             
    uint64_t field18;             
};

struct Destination_1422176d0
{
    uint32_t value;               
    uint32_t unk04;               
    uint32_t flags;               
    uint32_t unk0c;               
    uint64_t field10;             
    uint64_t field18;             
    uint64_t field20;             
};

void AS3_Value_AddRefInternal(Source_1422176d0* source);
void AS3_Value_AddRefWeakRef(Source_1422176d0* source);

Destination_1422176d0* EventDispatcher_Listener_ctor_2(Destination_1422176d0* destination, uint32_t value, Source_1422176d0* source)
{
    destination->value = value;
    destination->flags = source->flags;
    destination->field10 = source->field08;
    destination->field18 = source->field10;
    destination->field20 = source->field18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9) {
        uint8_t high = (uint8_t)(flags >> 9);
        if (high & 1) {
            AS3_Value_AddRefWeakRef(source);
            return destination;
        }
        AS3_Value_AddRefInternal(source);
    }
    return destination;
}
}   // namespace f4m_1422176d0

// @f4 0x142217740
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:593
namespace f4m_142217750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c80[];
void fl_Object_ctor(void*);

void* fl_events_MouseEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1c80;
    return apArg1;
}
}   // namespace f4m_142217750

// @f4 0x142217770
// Scaleform::GFx::AS3::Classes::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:558
namespace f4m_142217780 {
extern uint8_t DAT_142ed1ce0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_MouseEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1ce0);
  argument1[10] = (uint64_t)"click";
  argument1[0xb] = (uint64_t)"contextMenu";
  argument1[0xc] = (uint64_t)"doubleClick";
  argument1[0xd] = (uint64_t)"middleClick";
  argument1[0xe] = (uint64_t)"middleMouseDown";
  argument1[0xf] = (uint64_t)"middleMouseUp";
  argument1[0x10] = (uint64_t)"mouseDown";
  argument1[0x11] = (uint64_t)"mouseMove";
  argument1[0x12] = (uint64_t)"mouseOut";
  argument1[0x13] = (uint64_t)"mouseOver";
  argument1[0x14] = (uint64_t)"mouseUp";
  argument1[0x15] = (uint64_t)"mouseWheel";
  argument1[0x16] = (uint64_t)"rightClick";
  argument1[0x17] = (uint64_t)"rightMouseDown";
  argument1[0x18] = (uint64_t)"rightMouseUp";
  argument1[0x19] = (uint64_t)"rollOut";
  argument1[0x1a] = (uint64_t)"rollOver";
  return argument1;
}
}   // namespace f4m_142217780

// @f4 0x142217870
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:521
namespace f4m_142217880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1c00[];
void fl_Object_ctor_2(void*);

void* fl_events_MouseEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1c00;
    return apArg1;
}
}   // namespace f4m_142217880

// @f4 0x1422178a0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::MouseEvent   as3_obj_events_mouseevent.cpp:92
namespace f4m_1422178b0 {
extern "C" {
void fl_Object_ctor_3(void* object);
extern char DAT_142ed0780;
extern uint32_t DAT_142ed1b40;
}

struct SubObject_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Container_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject_1422178b0 sub;
};

struct LevelC_1422178b0 {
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
    Container_1422178b0* unk208;
};

struct LevelB_1422178b0 {
    uint64_t unk00;
    uint64_t unk08;
    LevelC_1422178b0* unk10;
};

struct LevelA_1422178b0 {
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
    LevelB_1422178b0* unk80;
};

struct Object_1422178b0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    LevelA_1422178b0* unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject_1422178b0* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
    uint32_t unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t unk80;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
};

// src: placeholder name; the PDB names this Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::MouseEvent
Object_1422178b0* fl_events_MouseEvent_ctor_4(Object_1422178b0* object)
{
    fl_Object_ctor_3(object);

    object->unk00 = &DAT_142ed0780;

    LevelA_1422178b0* __restrict levelA = object->unk28;
    LevelB_1422178b0* __restrict levelB;
    levelB = (&levelA->unk80)[0];
    LevelC_1422178b0* levelC = levelB->unk10;
    SubObject_1422178b0* sub = &levelC->unk208->sub;

    object->unk40 = sub;
    ++sub->refCount;
    object->unk48 = 0;
    (&object->unk50)[0] = 0;
    object->unk5c &= 0xc0;
    object->unk00 = &DAT_142ed1b40;
    object->unk58 = 2;
    (&object->unk68)[0] = 0;
    object->unk86 = 0;
    object->unk85 = 0;
    object->unk84 = 0;
    object->unk60 = 0;
    object->unk78 = 0;
    object->unk70 = 0;
    object->unk80 = 0;

    return object;
}
}   // namespace f4m_1422178b0

// @f4 0x142217930
// Scaleform::GFx::AS3::ClassTraits::fl_events::NetStatusEvent::NetStatusEvent   as3_obj_events_netstatusevent.cpp:202
namespace f4m_142217940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3270[];
void fl_Object_ctor(void*);

void* fl_events_NetStatusEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed3270;
    return apArg1;
}
}   // namespace f4m_142217940

// @f4 0x142217960
// Scaleform::GFx::AS3::Classes::fl_events::NetStatusEvent::NetStatusEvent   as3_obj_events_netstatusevent.cpp:183
namespace f4m_142217970 {
extern uint8_t DAT_142ed32d0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_NetStatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed32d0);
  argument1[10] = (uint64_t)"netStatus";
  return argument1;
}
}   // namespace f4m_142217970

// @f4 0x142217990
// Scaleform::GFx::AS3::InstanceTraits::fl_events::NetStatusEvent::NetStatusEvent   as3_obj_events_netstatusevent.cpp:162
namespace f4m_1422179a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed31f0[];
void fl_Object_ctor_2(void*);

void* fl_events_NetStatusEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed31f0;
    return apArg1;
}
}   // namespace f4m_1422179a0

// @f4 0x1422179c0
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::NetStatusEvent   as3_obj_events_netstatusevent.cpp:48
namespace f4m_1422179d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

extern "C" unsigned char DAT_142ed0780[];
extern "C" unsigned char DAT_142ed3130[];
void fl_Object_ctor_3(Object*, void*);

Object* fl_events_NetStatusEvent_ctor_4(Object* apArg1, void* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0780;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = DAT_142ed3130;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    void* temp3 = apArg1->m28->m80->m10->m208;
    temp3 = (uint8_t*)temp3 + 0x40;
    apArg1->m68 = temp3;
    ++*(int32_t*)((uint8_t*)temp3 + 0x18);
    return apArg1;
}
}   // namespace f4m_1422179d0

// @f4 0x142217a80
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:319
namespace f4m_142217a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2640[];
void fl_Object_ctor(void*);

void* fl_events_PressAndTapGestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2640;
    return apArg1;
}
}   // namespace f4m_142217a90

// @f4 0x142217ab0
// Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:300
namespace f4m_142217ac0 {
extern uint8_t DAT_142ed26a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_PressAndTapGestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed26a0);
  argument1[10] = (uint64_t)"gesturePressAndTap";
  return argument1;
}
}   // namespace f4m_142217ac0

// @f4 0x142217ae0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:279
namespace f4m_142217af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed25c0[];
void fl_Object_ctor_2(void*);

void* fl_events_PressAndTapGestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed25c0;
    return apArg1;
}
}   // namespace f4m_142217af0

// @f4 0x142217b10
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::PressAndTapGestureEvent   as3_obj_events_pressandtapgestureevent.cpp:55
namespace f4m_142217b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned short mb0; // +0xb0
};

extern unsigned char DAT_142ed2500[];
void fl_events_GestureEvent_ctor_4(void*);

void* fl_events_PressAndTapGestureEvent_ctor_4(Object* apArg1)
{
    fl_events_GestureEvent_ctor_4(apArg1);
    apArg1->m0 = DAT_142ed2500;
    apArg1->m98 = 0;
    apArg1->m90 = 0;
    apArg1->ma8 = 0;
    apArg1->ma0 = 0;
    apArg1->mb0 = 0;
    return apArg1;
}
}   // namespace f4m_142217b20

// @f4 0x142217b60
// Scaleform::GFx::AS3::ClassTraits::fl_events::ProgressEvent::ProgressEvent   as3_obj_events_progressevent.cpp:202
namespace f4m_142217b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2b20[];
void fl_Object_ctor(void*);

void* fl_events_ProgressEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed2b20;
    return apArg1;
}
}   // namespace f4m_142217b70

// @f4 0x142217b90
// Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent::ProgressEvent   as3_obj_events_progressevent.cpp:182
namespace f4m_142217ba0 {
extern uint8_t DAT_142ed2b80[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_ProgressEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2b80);
  argument1[10] = (uint64_t)"progress";
  argument1[0xb] = (uint64_t)"socketData";
  return argument1;
}
}   // namespace f4m_142217ba0

// @f4 0x142217bd0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent::ProgressEvent   as3_obj_events_progressevent.cpp:160
namespace f4m_142217be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2aa0[];
void fl_Object_ctor_2(void*);

void* fl_events_ProgressEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2aa0;
    return apArg1;
}
}   // namespace f4m_142217be0

// @f4 0x142217c00
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::ProgressEvent   as3_obj_events_progressevent.cpp:51
namespace f4m_142217c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x20];
    Object2* m28; // +0x28
    char pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    bool pad5d[0x3];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[16];
    Object4* m10; // +0x10
};

struct Object4
{
    int8_t pad0[0x208];
    Object5* __restrict m208; // +0x208
};

struct Object5
{
    bool pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed29e0[];
void fl_Object_ctor_3(void*) throw();
void* fl_events_ProgressEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ed0780;
    uint8_t* hoist0;
    hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((((((Object6*)hoist0)))))->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m0)[0] = DAT_142ed29e0;
    (&apArg1->m5c)[0] &= -0x40;
    (&apArg1->m58)[0] = 2;
    (&apArg1->m68)[0] = 0;
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142217c10

// @f4 0x142217c70
// Scaleform::GFx::AS3::ClassTraits::fl_events::SecurityErrorEvent::SecurityErrorEvent   as3_obj_events_securityerrorevent.cpp:71
namespace f4m_142217c80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4190[];
void fl_Object_ctor(void*);

void* fl_events_SecurityErrorEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4190;
    return apArg1;
}
}   // namespace f4m_142217c80

// @f4 0x142217ca0
// Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent::SecurityErrorEvent   as3_obj_events_securityerrorevent.cpp:52
namespace f4m_142217cb0 {
extern uint8_t DAT_142ed41f0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_SecurityErrorEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed41f0);
  argument1[10] = (uint64_t)"securityError";
  return argument1;
}
}   // namespace f4m_142217cb0

// @f4 0x142217cd0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::StageOrientation   as3_obj_events_stageorientation.cpp:63
namespace f4m_142217ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4e90[];
void fl_Object_ctor(void*);

void* fl_events_StageOrientation_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4e90;
    return apArg1;
}
}   // namespace f4m_142217ce0

// @f4 0x142217d00
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientation::StageOrientation   as3_obj_events_stageorientation.cpp:40
namespace f4m_142217d10 {
extern uint8_t DAT_142ed4ef0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StageOrientation_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4ef0);
  argument1[10] = (uint64_t)"default";
  argument1[0xb] = (uint64_t)"rotatedLeft";
  argument1[0xc] = (uint64_t)"rotatedRight";
  argument1[0xd] = (uint64_t)"unknown";
  argument1[0xe] = (uint64_t)"upsideDown";
  return argument1;
}
}   // namespace f4m_142217d10

// @f4 0x142217d60
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientationEvent::StageOrientationEvent   as3_obj_events_stageorientationevent.cpp:210
namespace f4m_142217d70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4d30[];
void fl_Object_ctor(void*);

void* fl_events_StageOrientationEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4d30;
    return apArg1;
}
}   // namespace f4m_142217d70

// @f4 0x142217d90
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent::StageOrientationEvent   as3_obj_events_stageorientationevent.cpp:190
namespace f4m_142217da0 {
extern uint8_t DAT_142ed4d90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StageOrientationEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4d90);
  argument1[10] = (uint64_t)"orientationChange";
  argument1[0xb] = (uint64_t)"orientationChanging";
  return argument1;
}
}   // namespace f4m_142217da0

// @f4 0x142217dd0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent::StageOrientationEvent   as3_obj_events_stageorientationevent.cpp:168
namespace f4m_142217de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4cb0[];
void fl_Object_ctor_2(void*);

void* fl_events_StageOrientationEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed4cb0;
    return apArg1;
}
}   // namespace f4m_142217de0

// @f4 0x142217f00
// Scaleform::GFx::AS3::ClassTraits::fl_events::StatusEvent::StatusEvent   as3_obj_events_statusevent.cpp:221
namespace f4m_142217f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed34e0[];
void fl_Object_ctor(void*);

void* fl_events_StatusEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed34e0;
    return apArg1;
}
}   // namespace f4m_142217f10

// @f4 0x142217f30
// Scaleform::GFx::AS3::Classes::fl_events::StatusEvent::StatusEvent   as3_obj_events_statusevent.cpp:202
namespace f4m_142217f40 {
extern uint8_t DAT_142ed3540[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_StatusEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed3540);
  argument1[10] = (uint64_t)"status";
  return argument1;
}
}   // namespace f4m_142217f40

// @f4 0x142217f60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent::StatusEvent   as3_obj_events_statusevent.cpp:181
namespace f4m_142217f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3460[];
void fl_Object_ctor_2(void*);

void* fl_events_StatusEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed3460;
    return apArg1;
}
}   // namespace f4m_142217f70

// @f4 0x142217f90
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::StatusEvent   as3_obj_events_statusevent.cpp:53
namespace f4m_142217fa0 {
// src: PC_PDB_2019 0x142217fa0
extern void* DAT_142ed0780; // Instances::fl_events::Event vtable
extern void* DAT_142ed33a0; // Instances::fl_events::StatusEvent vtable

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void AddRef() { ++RefCount; }
};

struct ASStringManager_142217fa0
{
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40 (builtin)
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringHolder_142217fa0 { char pad[0x208]; ASStringManager_142217fa0* pStringManager; };
class VM { public: char pad[0x10]; StringHolder_142217fa0* pHolder; ASStringManager_142217fa0& GetStringManager() const { return *pHolder->pStringManager; } };

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
    VM& GetVM() const { return *pVM; }
    void* Alloc() const;
};

class Object;

class Value
{
public:
    void Pick(Object* v);
};

template <class T> class SPtr { public: SPtr() : pObject(0) {} T* pObject; };

namespace InstanceTraits { class Traits : public AS3::Traits {}; }

namespace Instances {
namespace fl {
class Object
{
protected:
    Object(InstanceTraits::Traits& t);
public:
    void* vtbl;
    char pad08[0x20];
    AS3::Traits* pTraits; // +0x28
    char pad30[0x10];
    AS3::Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
}
namespace fl_events {
// installs the Event vtable right after the base constructor
class EventVTable_142217fa0 : public fl::Object
{
public:
    EventVTable_142217fa0(InstanceTraits::Traits& t) : fl::Object(t) { vtbl = &DAT_142ed0780; }
};
class Event : public EventVTable_142217fa0
{
public:
    Event(InstanceTraits::Traits& t)
        : EventVTable_142217fa0(t), Type(&GetVM().GetStringManager().EmptyStringNode)
    {
        Bubbles = 0;
        Cancelable = 0;
        NoDefault = 0;
        StopProcessing = 0;
        StopImmediately = 0;
        Removed = 0;
        Phase = 2;
    }
    ASString Type;                   // +0x40
    SPtr<fl::Object> Target;         // +0x48
    SPtr<fl::Object> CurrentTarget;  // +0x50
    int Phase;                       // +0x58
    unsigned char Bubbles : 1;       // +0x5c
    unsigned char Cancelable : 1;
    unsigned char NoDefault : 1;
    unsigned char StopProcessing : 1;
    unsigned char StopImmediately : 1;
    unsigned char Removed : 1;
};
class StatusEventVTable_142217fa0 : public Event
{
public:
    StatusEventVTable_142217fa0(InstanceTraits::Traits& t) : Event(t) { vtbl = &DAT_142ed33a0; }
};
class StatusEvent : public StatusEventVTable_142217fa0
{
public:
    StatusEvent(InstanceTraits::Traits& t);
    ASString Code;  // +0x60
    ASString Level; // +0x68
};

StatusEvent::StatusEvent(InstanceTraits::Traits& t)
    : StatusEventVTable_142217fa0(t)
    , Code(&GetVM().GetStringManager().EmptyStringNode)
    , Level(&GetVM().GetStringManager().EmptyStringNode)
{
}
}
}

} } }
}   // namespace f4m_142217fa0

// @f4 0x142218040
// Scaleform::GFx::AS3::ClassTraits::fl_events::SyncEvent::SyncEvent   as3_obj_events_syncevent.cpp:76
namespace f4m_142218050 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed42d0[];
void fl_Object_ctor(void*);

void* fl_events_SyncEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed42d0;
    return apArg1;
}
}   // namespace f4m_142218050

// @f4 0x142218070
// Scaleform::GFx::AS3::Classes::fl_events::SyncEvent::SyncEvent   as3_obj_events_syncevent.cpp:57
namespace f4m_142218080 {
extern uint8_t DAT_142ed4330[];
extern uint8_t DAT_142ed43f8[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_SyncEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed4330);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142ed43f8);
  return argument1;
}
}   // namespace f4m_142218080

// @f4 0x1422180a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent::TextEvent   as3_obj_events_textevent.cpp:186
namespace f4m_1422180b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1130[];
void fl_Object_ctor(void*);

void* fl_events_TextEvent_ctor_2(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1130;
    return apArg1;
}
}   // namespace f4m_1422180b0

// @f4 0x1422180d0
// Scaleform::GFx::AS3::Classes::fl_events::TextEvent::TextEvent   as3_obj_events_textevent.cpp:166
namespace f4m_1422180e0 {
extern uint8_t DAT_142cadf98[];
extern uint8_t DAT_142ed1190[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TextEvent_ctor_3(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1190);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142cadf98);
  argument1[0xb] = (uint64_t)"textInput";
  return argument1;
}
}   // namespace f4m_1422180e0

// @f4 0x142218110
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent::TextEvent   as3_obj_events_textevent.cpp:144
namespace f4m_142218120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed10b0[];
void fl_Object_ctor_2(void*);

void* fl_events_TextEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed10b0;
    return apArg1;
}
}   // namespace f4m_142218120

// @f4 0x142218140
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::TextEvent   as3_obj_events_textevent.cpp:48
namespace f4m_142218150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" unsigned char DAT_142ed0780[];
extern "C" unsigned char DAT_142ed0ff0[];
void fl_Object_ctor_3(Object*, void*);

Object* fl_events_TextEvent_ctor(Object* apArg1, void* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ed0780;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = DAT_142ed0ff0;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    return apArg1;
}
}   // namespace f4m_142218150

// @f4 0x1422181d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TimerEvent::TimerEvent   as3_obj_events_timerevent.cpp:149
namespace f4m_1422181e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed4540[];
void fl_Object_ctor(void*);

void* fl_events_TimerEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed4540;
    return apArg1;
}
}   // namespace f4m_1422181e0

// @f4 0x142218200
// Scaleform::GFx::AS3::Classes::fl_events::TimerEvent::TimerEvent   as3_obj_events_timerevent.cpp:129
namespace f4m_142218210 {
extern uint8_t DAT_142ed45a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TimerEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed45a0);
  argument1[10] = (uint64_t)"timer";
  argument1[0xb] = (uint64_t)"timerComplete";
  return argument1;
}
}   // namespace f4m_142218210

// @f4 0x142218240
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent::TimerEvent   as3_obj_events_timerevent.cpp:107
namespace f4m_142218250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed44c0[];
void fl_Object_ctor_2(void*);

void* fl_events_TimerEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed44c0;
    return apArg1;
}
}   // namespace f4m_142218250

// @f4 0x142218270
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::TimerEvent   as3_obj_events_timerevent.cpp:45
namespace f4m_142218280 {
struct Object_142216d30;

extern const char DAT_142ed0780;
extern const char DAT_142ed4400;
void fl_Object_ctor_3(Object_142216d30*);

struct RefCounted_142218280 {
    uint8_t unk00[0x18];                
    uint32_t refCount;                  
};

struct ObjD_142218280 {
    uint8_t unk00[0x40];                
    RefCounted_142218280 refData;       
};

struct NodeC_142218280 {
    uint8_t unk00[0x208];               
    ObjD_142218280* objD;               
};

struct NodeB_142218280 {
    uint8_t unk00[0x10];                
    NodeC_142218280* nodeC;             
};

struct NodeA_142218280 {
    uint8_t unk00[0x80];                
    NodeB_142218280* nodeB;             
};

struct Context_142218280 {
    const void* vtable;                 
    uint8_t unk08[0x20];                
    NodeA_142218280* nodeA;             
    uint8_t unk30[0x10];                
    RefCounted_142218280* refData;      
    void* unk48;                        
    void* unk50;                        
    uint32_t count;                     
    uint8_t flags;                      
};

Context_142218280* fl_events_TimerEvent_ctor_4(Context_142218280* context)
{
    fl_Object_ctor_3((Object_142216d30*)context);
    context->vtable = &DAT_142ed0780;

    NodeC_142218280* nodeC = context->nodeA->nodeB->nodeC;
    RefCounted_142218280* refData = &nodeC->objD->refData;
    context->refData = refData;
    ++refData->refCount;
    context->unk48 = 0;
    (&context->unk50)[0] = 0;
    context->flags &= 0xc0;
    context->count = 2;
    context->vtable = &DAT_142ed4400;
    return context;
}
}   // namespace f4m_142218280

// @f4 0x1422182e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:675
namespace f4m_1422182f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1ef0[];
void fl_Object_ctor(void*);

void* fl_events_TouchEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed1ef0;
    return apArg1;
}
}   // namespace f4m_1422182f0

// @f4 0x142218310
// Scaleform::GFx::AS3::Classes::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:649
namespace f4m_142218320 {
extern uint8_t DAT_142ed1f50[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TouchEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed1f50);
  argument1[10] = (uint64_t)"touchBegin";
  argument1[0xb] = (uint64_t)"touchEnd";
  argument1[0xc] = (uint64_t)"touchMove";
  argument1[0xd] = (uint64_t)"touchOut";
  argument1[0xe] = (uint64_t)"touchOver";
  argument1[0xf] = (uint64_t)"touchRollOut";
  argument1[0x10] = (uint64_t)"touchRollOver";
  argument1[0x11] = (uint64_t)"touchTap";
  return argument1;
}
}   // namespace f4m_142218320

// @f4 0x142218390
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:621
namespace f4m_1422183a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1e70[];
void fl_Object_ctor_2(void*);

void* fl_events_TouchEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed1e70;
    return apArg1;
}
}   // namespace f4m_1422183a0

// @f4 0x1422183c0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::TouchEvent   as3_obj_events_touchevent.cpp:106
namespace f4m_1422183d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    uint8_t AltKey;
    uint8_t CtrlKey;
    uint8_t ShiftKey;
    uint8_t CommandKey;
    uint8_t ControlKey;
    uint8_t pad65[0x3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    int TouchPointID;
    uint16_t FlagsAC;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed1db0[];
void fl_Object_ctor_3(void*);

void* fl_events_TouchEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((Object6*)hoist0)->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed1db0;
    apArg1->m58 = 2;
    (&apArg1->RelatedObj)[0] = 0;
    *(uint32_t*)&apArg1->CtrlKey = 0;
    apArg1->AltKey = 0;
    apArg1->SizeY = 0.0;
    apArg1->SizeX = 0.0;
    apArg1->LocalY = 0.0;
    apArg1->LocalX = 0.0;
    apArg1->StageY = 0.0;
    apArg1->StageX = 0.0;
    *(uint64_t*)&apArg1->Pressure = 0x3ff0000000000000ULL;
    apArg1->TouchPointID = 0;
    apArg1->FlagsAC = 0;
    return apArg1;
}
}   // namespace f4m_1422183d0

// @f4 0x142218470
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:402
namespace f4m_142218480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed23d0[];
void fl_Object_ctor(void*);

void* fl_events_TransformGestureEvent_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ed23d0;
    return apArg1;
}
}   // namespace f4m_142218480

// @f4 0x1422184a0
// Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:380
namespace f4m_1422184b0 {
extern uint8_t DAT_142ed2430[];
extern void AS3_Class_ctor(void);

uint64_t * fl_events_TransformGestureEvent_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2430);
  argument1[10] = (uint64_t)"gesturePan";
  argument1[0xb] = (uint64_t)"gestureRotate";
  argument1[0xc] = (uint64_t)"gestureSwipe";
  argument1[0xd] = (uint64_t)"gestureZoom";
  return argument1;
}
}   // namespace f4m_1422184b0

// @f4 0x1422184f0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:356
namespace f4m_142218500 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed2350[];
void fl_Object_ctor_2(void*);

void* fl_events_TransformGestureEvent_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ed2350;
    return apArg1;
}
}   // namespace f4m_142218500

// @f4 0x142218520
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::TransformGestureEvent   as3_obj_events_transformgestureevent.cpp:63
namespace f4m_142218530 {
extern uint8_t DAT_142ed2290[];
extern void fl_events_GestureEvent_ctor_4(void);

uint64_t * fl_events_TransformGestureEvent_ctor_4(uint64_t *argument1)
{
  fl_events_GestureEvent_ctor_4();
  argument1[0x15] = 0;
  argument1[0x14] = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ed2290);
  argument1[0x13] = 0;
  argument1[0x17] = 0x3ff0000000000000;
  argument1[0x16] = 0x3ff0000000000000;
  argument1[0x12] = 0;
  argument1[0x18] = 0;
  *(uint8_t *)(argument1 + 0x19) = 0;
  return argument1;
}
}   // namespace f4m_142218530

// @f4 0x1422185d0
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,2>,Scaleform::   sf_array.h:94
namespace f4m_1422185e0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    void* VObj1;
    void* VObj2;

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

    ~Value() { Release(); }
};

struct Elem40 {
    void* Key;
    Value Val;
};

struct ElemArray {
    Elem40* Data;
    unsigned __int64 Size;

    ~ElemArray();
};

ElemArray::~ElemArray() {
    unsigned __int64 n = Size;
    Elem40* p = Data + n - 1;
    for (; n; --n, --p) {
        p->~Elem40();
    }
    Scaleform_Memory_pGlobalHeap->Free(Data);
}

}
}
}
}   // namespace f4m_1422185e0

// @f4 0x1422189f0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >   as3_marshalling.h:2156
namespace f4m_142218a00 {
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

void target_142218a00(UnboxArgV0* self) {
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
}   // namespace f4m_142218a00

// @f4 0x142218a90
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_dis   as3_marshalling.h:2156
namespace f4m_142218aa0 {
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

void target_142218aa0(UnboxArgV0* self) {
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
}   // namespace f4m_142218aa0

// @f4 0x142218b80
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::~AccelerometerEvent
namespace f4m_142218b90 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218b90 : public Traits {
    virtual ~TraitsSub_142218b90();
};

TraitsSub_142218b90::~TraitsSub_142218b90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218b90

// @f4 0x142218c10
// Scaleform::GFx::AS3::ClassTraits::fl_events::ActivityEvent::~ActivityEvent
namespace f4m_142218c20 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218c20 : public Traits {
    virtual ~TraitsSub_142218c20();
};

TraitsSub_142218c20::~TraitsSub_142218c20() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218c20

// @f4 0x142218c80
// Scaleform::GFx::AS3::ClassTraits::fl_events::AppLifecycleEvent::~AppLifecycleEvent
namespace f4m_142218c90 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218c90 : public Traits {
    virtual ~TraitsSub_142218c90();
};

TraitsSub_142218c90::~TraitsSub_142218c90() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218c90

// @f4 0x142218d00
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::~AppLifecycleEvent
namespace f4m_142218d10 {
struct Holder_142218d10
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
    uint32_t flags;   
};

void AS3_Value_ReleaseWeakRef(uint32_t* field);
void AS3_Value_ReleaseInternal(uint32_t* field);
void fl_events_Event_dtor(Holder_142218d10* holder);

void fl_events_AppLifecycleEvent_dtor(Holder_142218d10* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef(&holder->flags);
        else
            AS3_Value_ReleaseInternal(&holder->flags);
    }
    fl_events_Event_dtor(holder);
}
}   // namespace f4m_142218d10

// @f4 0x142218d50
// Scaleform::GFx::AS3::ClassTraits::fl_events::AsyncErrorEvent::~AsyncErrorEvent
namespace f4m_142218d60 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218d60 : public Traits {
    virtual ~TraitsSub_142218d60();
};

TraitsSub_142218d60::~TraitsSub_142218d60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218d60

// @f4 0x142218dd0
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::~AsyncErrorEvent   as3_obj_events_asyncerrorevent.cpp:46
namespace f4m_142218de0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    Object3* m60; // +0x60
    uint8_t pad68[0x8];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed14d0[];
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);
void fl_events_Event_dtor(void*);

void fl_events_AsyncErrorEvent_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ed14d0;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m60;
    if (--apArg1->m60->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    fl_events_Event_dtor(apArg1);
}
}   // namespace f4m_142218de0

// @f4 0x142218e30
// Scaleform::GFx::AS3::ClassTraits::fl_events::ContextMenuEvent::~ContextMenuEvent
namespace f4m_142218e40 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218e40 : public Traits {
    virtual ~TraitsSub_142218e40();
};

TraitsSub_142218e40::~TraitsSub_142218e40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218e40

// @f4 0x142218ea0
// Scaleform::GFx::AS3::ClassTraits::fl_events::DataEvent::~DataEvent
namespace f4m_142218eb0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218eb0 : public Traits {
    virtual ~TraitsSub_142218eb0();
};

TraitsSub_142218eb0::~TraitsSub_142218eb0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218eb0

// @f4 0x142218f90
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::~ErrorEvent
namespace f4m_142218fa0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ErrorEvent;
struct Object2;

struct ErrorEvent
{
    ~ErrorEvent();
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void GFx_ASStringNode_ReleaseNode(void*);
void fl_events_Event_dtor(void*);

// src: PC_PDB_2019 0x142218fa0
ErrorEvent::~ErrorEvent()
{
    void* value = this->m60;
    if (--this->m60->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    fl_events_Event_dtor(this);
}
}   // namespace f4m_142218fa0

// @f4 0x142218fc0
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::~Event
namespace f4m_142218fd0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142218fd0 : public Traits {
    virtual ~TraitsSub_142218fd0();
};

TraitsSub_142218fd0::~TraitsSub_142218fd0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142218fd0

// @f4 0x142219040
// Scaleform::GFx::AS3::Instances::fl_events::Event::~Event   as3_obj_events_event.cpp:230
namespace f4m_142219050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_events_Event_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ed0780;
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object2*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value5);
            }
        }
    }
    void* value7 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value7);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_142219050

// @f4 0x1422190d0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::~EventDispatcher
namespace f4m_1422190e0 {
struct RefCounted_1422190e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;          
    uint32_t unk24;
};

struct Holder_1422190e0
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
    void* ptr50;                
    void* ptr58;                
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1422190e0* object);
void AS3_Class_dtor(Holder_1422190e0* holder);

static inline void Release_1422190e0(void** slot, RefCounted_1422190e0* object)
{
    if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
    {
        *slot = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(object) - 1);
    }
    else
    {
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0)
        {
            object->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

void fl_events_EventDispatcher_dtor(Holder_1422190e0* holder)
{
    RefCounted_1422190e0* first = static_cast<RefCounted_1422190e0*>(holder->ptr58);
    if (first != 0)
        Release_1422190e0(&holder->ptr58, first);

    RefCounted_1422190e0* second = static_cast<RefCounted_1422190e0*>(holder->ptr50);
    if (second != 0)
        Release_1422190e0(&holder->ptr50, second);

    AS3_Class_dtor(holder);
}
}   // namespace f4m_1422190e0

// @f4 0x142219150
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::~EventDispatcher   as3_obj_events_eventdispatcher.cpp:374
namespace f4m_142219160 {
// src: PC_PDB_2019 0x142219160

// EventDispatcher's destructor restores this class's vftable, releases the
// EventDispatcherImpl held at 0x48, then lets the base class destructor free
// the rest of the object.

extern char DAT_142ed0c60;                  // EventDispatcher vftable
extern void AS3_Instance_dtor(void* pobject);   // base class destructor

namespace Scaleform
{
    template <class T>
    class AutoPtr
    {
    public:
        ~AutoPtr();

        T* pObject;
    };

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
    {
        class EventDispatcher
        {
        public:
            struct EventDispatcherImpl;

            char* m_vtable;     // 0x00
            void* unk08;        // 0x08
            void* unk10;        // 0x10
            void* unk18;        // 0x18
            void* unk20;        // 0x20
            void* unk28;        // 0x28
            void* unk30;        // 0x30
            void* unk38;        // 0x38
            void* m_vm;         // 0x40
            AutoPtr<EventDispatcherImpl> pImpl;   // 0x48
        };
    } } } }
}

using namespace Scaleform::GFx::AS3::Instances::fl_events;

void fl_events_EventDispatcher_dtor_2(EventDispatcher* pthis)
{
    pthis->m_vtable = &DAT_142ed0c60;
    pthis->pImpl.~AutoPtr();
    AS3_Instance_dtor(pthis);
}
}   // namespace f4m_142219160

// @f4 0x1422191a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::~EventPhase
namespace f4m_1422191b0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422191b0 : public Traits {
    virtual ~TraitsSub_1422191b0();
};

TraitsSub_1422191b0::~TraitsSub_1422191b0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422191b0

// @f4 0x142219210
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::~FocusEvent
namespace f4m_142219220 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219220 : public Traits {
    virtual ~TraitsSub_142219220();
};

TraitsSub_142219220::~TraitsSub_142219220() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219220

// @f4 0x142219290
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::~FocusEvent
namespace f4m_1422192a0 {
// src: PC_PDB_2019 0x1422192a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) FocusEvent : public Event
					{
					public:
						~FocusEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422192a0
Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::~FocusEvent()
{
}
}   // namespace f4m_1422192a0

// @f4 0x1422192e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FullScreenEvent::~FullScreenEvent
namespace f4m_1422192f0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422192f0 : public Traits {
    virtual ~TraitsSub_1422192f0();
};

TraitsSub_1422192f0::~TraitsSub_1422192f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422192f0

// @f4 0x142219350
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::~GeolocationEvent
namespace f4m_142219360 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219360 : public Traits {
    virtual ~TraitsSub_142219360();
};

TraitsSub_142219360::~TraitsSub_142219360() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219360

// @f4 0x1422193e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::~GestureEvent
namespace f4m_1422193f0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422193f0 : public Traits {
    virtual ~TraitsSub_1422193f0();
};

TraitsSub_1422193f0::~TraitsSub_1422193f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422193f0

// @f4 0x1422194e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::HTTPStatusEvent::~HTTPStatusEvent
namespace f4m_1422194f0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422194f0 : public Traits {
    virtual ~TraitsSub_1422194f0();
};

TraitsSub_1422194f0::~TraitsSub_1422194f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422194f0

// @f4 0x142219550
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::~IEventDispatcher
namespace f4m_142219560 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219560 : public Traits {
    virtual ~TraitsSub_142219560();
};

TraitsSub_142219560::~TraitsSub_142219560() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219560

// @f4 0x1422195b0
// Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent::~IMEEvent
namespace f4m_1422195c0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422195c0 : public Traits {
    virtual ~TraitsSub_1422195c0();
};

TraitsSub_1422195c0::~TraitsSub_1422195c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422195c0

// @f4 0x142219630
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::~IMEEvent
namespace f4m_142219640 {
extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct IMEStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// An IME event: the string node pointer at +0x60.
struct IMEEvent {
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
    IMEStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void fl_events_IMEEvent_dtor(IMEEvent* self) {
    IMEStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        GFx_ASStringNode_ReleaseNode(node);
    }
    fl_events_Event_dtor(self);
}
}   // namespace f4m_142219640

// @f4 0x142219660
// Scaleform::GFx::AS3::ClassTraits::fl_events::IOErrorEvent::~IOErrorEvent
namespace f4m_142219670 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219670 : public Traits {
    virtual ~TraitsSub_142219670();
};

TraitsSub_142219670::~TraitsSub_142219670() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219670

// @f4 0x1422196e0
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::~IOErrorEvent
namespace f4m_1422196f0 {
// addr: 0x1422196f0
// src: reasoned name

struct Node_1422196f0
{
    char pad000[0x18];
    int refCount;
};

struct Owner_1422196f0
{
    char pad000[0x60];
    Node_1422196f0* second;
    char pad068[8];
    Node_1422196f0* first;
};

extern void GFx_ASStringNode_ReleaseNode(Node_1422196f0* node);
extern void fl_events_Event_dtor(Owner_1422196f0* owner);

void fl_events_IOErrorEvent_dtor(Owner_1422196f0* owner)
{
    Node_1422196f0* node = owner->first;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);

    node = owner->second;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);

    fl_events_Event_dtor(owner);
}
}   // namespace f4m_1422196f0

// @f4 0x142219720
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::~KeyboardEvent
namespace f4m_142219730 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219730 : public Traits {
    virtual ~TraitsSub_142219730();
};

TraitsSub_142219730::~TraitsSub_142219730() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219730

// @f4 0x1422197e0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash::~ListenersHash   as3_obj_events_eventdispatcher.h:149
namespace f4m_1422197f0 {
// Scaleform SDK shapes (Kernel/SF_Hash.h, SF_Array.h), reduced to what this destructor needs.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

typedef long long SPInt;
typedef unsigned long long UPInt;

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform SDK (ArrayDataBase, reduced)
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    ~ArrayDataBase();

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayLH, reduced)
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy>
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (HashNode / HashsetEntry, reduced)
template <class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template <class C>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

// src: Scaleform SDK (ASStringHash<U>, reduced: HashSetBase storage and iteration)
template <class U>
class ASStringHash
{
public:
    typedef HashNode<ASString, U> Node;
    typedef HashsetEntry<Node> Entry;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    ~ASStringHash() { Clear(); }

    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    struct Iterator
    {
        Iterator(const ASStringHash* h, SPInt index) : pHash(h), Index(index) {}

        Node* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask;
        }

        const ASStringHash* pHash;
        SPInt Index;
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        UPInt n = pTable->SizeMask;
        while (i0 <= n && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }

    TableType* pTable;
};

namespace AS3 { namespace Instances { namespace fl_events {

// src: PC_PDB_2019 (EventDispatcher, reduced)
class EventDispatcher
{
public:
    struct Listener;

    struct ListenersHash : public ASStringHash<ArrayLH<Listener, 2, ArrayDefaultPolicy>*>
    {
        ~ListenersHash() throw();
    };
};

// src: PC_PDB_2019 0x1422197f0
EventDispatcher::ListenersHash::~ListenersHash() throw()
{
    for (Iterator it = Begin(); !it.IsEnd(); ++it)
        delete it->Second;
}

}}} // AS3::Instances::fl_events
} // GFx
} // Scaleform
}   // namespace f4m_1422197f0

// @f4 0x142219910
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::~MouseEvent
namespace f4m_142219920 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219920 : public Traits {
    virtual ~TraitsSub_142219920();
};

TraitsSub_142219920::~TraitsSub_142219920() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219920

// @f4 0x142219990
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::~MouseEvent
namespace f4m_1422199a0 {
// src: PC_PDB_2019 0x1422199a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) MouseEvent : public Event
					{
					public:
						~MouseEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422199a0
Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::~MouseEvent()
{
}
}   // namespace f4m_1422199a0

// @f4 0x1422199e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::NetStatusEvent::~NetStatusEvent
namespace f4m_1422199f0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422199f0 : public Traits {
    virtual ~TraitsSub_1422199f0();
};

TraitsSub_1422199f0::~TraitsSub_1422199f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422199f0

// @f4 0x142219a60
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::~NetStatusEvent
namespace f4m_142219a70 {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner_142219a70
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder_142219a70
{
    uint64_t pad00[12];
    Owner_142219a70* second;
    Owner_142219a70* first;
};

extern void GFx_ASStringNode_ReleaseNode(Owner_142219a70* owner);
extern void fl_events_Event_dtor(Holder_142219a70* holder);

void fl_events_NetStatusEvent_dtor(Holder_142219a70* holder)
{
    Owner_142219a70* owner = holder->first;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(owner);

    fl_events_Event_dtor(holder);
}
}   // namespace f4m_142219a70

// @f4 0x142219aa0
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::~PressAndTapGestureEvent
namespace f4m_142219ab0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219ab0 : public Traits {
    virtual ~TraitsSub_142219ab0();
};

TraitsSub_142219ab0::~TraitsSub_142219ab0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219ab0

// @f4 0x142219b30
// Scaleform::GFx::AS3::ClassTraits::fl_events::ProgressEvent::~ProgressEvent
namespace f4m_142219b40 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219b40 : public Traits {
    virtual ~TraitsSub_142219b40();
};

TraitsSub_142219b40::~TraitsSub_142219b40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219b40

// @f4 0x142219bc0
// Scaleform::GFx::AS3::ClassTraits::fl_events::SecurityErrorEvent::~SecurityErrorEvent
namespace f4m_142219bd0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219bd0 : public Traits {
    virtual ~TraitsSub_142219bd0();
};

TraitsSub_142219bd0::~TraitsSub_142219bd0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219bd0

// @f4 0x142219c30
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::~StageOrientation
namespace f4m_142219c40 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219c40 : public Traits {
    virtual ~TraitsSub_142219c40();
};

TraitsSub_142219c40::~TraitsSub_142219c40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219c40

// @f4 0x142219ca0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientationEvent::~StageOrientationEvent
namespace f4m_142219cb0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219cb0 : public Traits {
    virtual ~TraitsSub_142219cb0();
};

TraitsSub_142219cb0::~TraitsSub_142219cb0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219cb0

// @f4 0x142219d20
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::~StageOrientationEvent
namespace f4m_142219d30 {
struct Holder_142218d10;
void AS3_Value_ReleaseWeakRef(uint32_t*);
void AS3_Value_ReleaseInternal(uint32_t*);
void fl_events_Event_dtor(Holder_142218d10*);

struct ValueHolder_142219d30 {
    uint32_t flags;
};

struct Object_142219d30 {
    uint8_t unk00[0x60];
    ValueHolder_142219d30 field60;
    uint8_t unk64[0x1c];
    ValueHolder_142219d30 field80;
};

static inline void ReleaseValue_142219d30(ValueHolder_142219d30* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef((uint32_t*)holder);
        else
            AS3_Value_ReleaseInternal((uint32_t*)holder);
    }
}

void fl_events_StageOrientationEvent_dtor(Object_142219d30* object)
{
    ReleaseValue_142219d30(&object->field80);
    ReleaseValue_142219d30(&object->field60);
    fl_events_Event_dtor((Holder_142218d10*)object);
}
}   // namespace f4m_142219d30

// @f4 0x142219d90
// Scaleform::GFx::AS3::ClassTraits::fl_events::StatusEvent::~StatusEvent
namespace f4m_142219da0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219da0 : public Traits {
    virtual ~TraitsSub_142219da0();
};

TraitsSub_142219da0::~TraitsSub_142219da0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219da0

// @f4 0x142219e10
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::~StatusEvent
namespace f4m_142219e20 {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner_142219a70
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder_142219a70
{
    uint64_t pad00[12];
    Owner_142219a70* second;
    Owner_142219a70* first;
};

extern void GFx_ASStringNode_ReleaseNode(Owner_142219a70* owner);
extern void fl_events_Event_dtor(Holder_142219a70* holder);

void fl_events_StatusEvent_dtor(Holder_142219a70* holder)
{
    Owner_142219a70* owner = holder->first;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(owner);

    fl_events_Event_dtor(holder);
}
}   // namespace f4m_142219e20

// @f4 0x142219e50
// Scaleform::GFx::AS3::ClassTraits::fl_events::SyncEvent::~SyncEvent
namespace f4m_142219e60 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219e60 : public Traits {
    virtual ~TraitsSub_142219e60();
};

TraitsSub_142219e60::~TraitsSub_142219e60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219e60

// @f4 0x142219ec0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent::~TextEvent
namespace f4m_142219ed0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219ed0 : public Traits {
    virtual ~TraitsSub_142219ed0();
};

TraitsSub_142219ed0::~TraitsSub_142219ed0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219ed0

// @f4 0x142219f40
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::~TextEvent
namespace f4m_142219f50 {
extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct TextEventStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// A text event: the string node pointer at +0x60.
struct TextEventBody {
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
    TextEventStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void fl_events_TextEvent_dtor(TextEventBody* self) {
    TextEventStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        GFx_ASStringNode_ReleaseNode(node);
    }
    fl_events_Event_dtor(self);
}
}   // namespace f4m_142219f50

// @f4 0x142219f70
// Scaleform::GFx::AS3::ClassTraits::fl_events::TimerEvent::~TimerEvent
namespace f4m_142219f80 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_142219f80 : public Traits {
    virtual ~TraitsSub_142219f80();
};

TraitsSub_142219f80::~TraitsSub_142219f80() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142219f80

// @f4 0x14221a000
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::~TouchEvent
namespace f4m_14221a010 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14221a010 : public Traits {
    virtual ~TraitsSub_14221a010();
};

TraitsSub_14221a010::~TraitsSub_14221a010() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14221a010

// @f4 0x14221a080
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::~TouchEvent
namespace f4m_14221a090 {
// src: PC_PDB_2019 0x14221a090
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) TouchEvent : public Event
					{
					public:
						~TouchEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14221a090
Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::~TouchEvent()
{
}
}   // namespace f4m_14221a090

// @f4 0x14221a0d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::~TransformGestureEvent
namespace f4m_14221a0e0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14221a0e0 : public Traits {
    virtual ~TraitsSub_14221a0e0();
};

TraitsSub_14221a0e0::~TraitsSub_14221a0e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14221a0e0

// @f4 0x14221a1a0
// Scaleform::AutoPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl>::operator=   sf_autoptr.h:57
namespace f4m_14221a1b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void EventDispatcher_ListenersHash_dtor(uint64_t);

int64_t * Scaleform_AutoPtr_op_assign(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *argument1;
  if (value1 != argument2) {
    if ((value1 != 0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      EventDispatcher_ListenersHash_dtor((uint64_t)(value1 + 8));
      EventDispatcher_ListenersHash_dtor((uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *argument1 = argument2;
  }
  *(bool *)(argument1 + 1) = argument2 != 0;
  return argument1;
}
}   // namespace f4m_14221a1b0

// @f4 0x14221a600
// Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,2,Scaleform::ArrayDefaultPolicy>::`scalar deleting destructor'
namespace f4m_14221a610 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*, int);

void* Scaleform_ArrayLH_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a610

// @f4 0x14221a6e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a6f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221a6f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221a6f0

// @f4 0x14221a750
// Scaleform::GFx::AS3::Classes::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a760 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AccelerometerEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a760

// @f4 0x14221a790
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a7a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_AccelerometerEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a7a0

// @f4 0x14221a7d0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::`scalar deleting destructor'
namespace f4m_14221a7e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_AccelerometerEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a7e0

// @f4 0x14221a810
// Scaleform::GFx::AS3::ClassTraits::fl_events::ActivityEvent::`scalar deleting destructor'
namespace f4m_14221a820 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221a820(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221a820

// @f4 0x14221a880
// Scaleform::GFx::AS3::Classes::fl_events::ActivityEvent::`scalar deleting destructor'
namespace f4m_14221a890 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ActivityEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a890

// @f4 0x14221a8c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::AppLifecycleEvent::`scalar deleting destructor'
namespace f4m_14221a8d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221a8d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221a8d0

// @f4 0x14221a930
// Scaleform::GFx::AS3::Classes::fl_events::AppLifecycleEvent::`scalar deleting destructor'
namespace f4m_14221a940 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AppLifecycleEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a940

// @f4 0x14221a970
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AppLifecycleEvent::`scalar deleting destructor'
namespace f4m_14221a980 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_AppLifecycleEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221a980

// @f4 0x14221a9b0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::`scalar deleting destructor'
namespace f4m_14221a9c0 {
struct Holder_142218d10;
struct Manager_14221b0b0;

struct Object_14221a9c0
{
    uint8_t unk00[0x60];       
    uint32_t flags;            
};

struct Manager_14221a9c0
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
    virtual void unk60(Object_14221a9c0* object);
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

void AS3_Value_ReleaseWeakRef(uint32_t* flags);
void AS3_Value_ReleaseInternal(uint32_t* flags);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221a9c0* fl_events_AppLifecycleEvent_scalar_deleting_destructor_3(Object_14221a9c0* object, int destroy)
{
    uint32_t flags = object->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef(&object->flags);
        else
            AS3_Value_ReleaseInternal(&object->flags);
    }

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if (destroy & 1)
    {
        Manager_14221a9c0* manager = (*reinterpret_cast<Manager_14221a9c0**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_14221a9c0

// @f4 0x14221aa20
// Scaleform::GFx::AS3::ClassTraits::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221aa30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221aa30(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221aa30

// @f4 0x14221aa90
// Scaleform::GFx::AS3::Classes::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221aaa0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_AsyncErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aaa0

// @f4 0x14221aad0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221aae0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_AsyncErrorEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aae0

// @f4 0x14221ab10
// Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent::`scalar deleting destructor'
namespace f4m_14221ab20 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_1422190e0;
struct RefCounted_14221eb10;

struct Object_14221ab20;

struct RefCounted_14221ab20
{
    uint8_t unk00[0x20];
    uint32_t flags;              
};

struct Owner_14221ab20
{
    uint8_t unk00[0x18];
    int refCount;                
};

struct Allocator_14221ab20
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
    virtual void Free(Object_14221ab20* object);
};

struct Object_14221ab20
{
    void* vtable;                
    uint8_t unk08[0x58];
    Owner_14221ab20* owner;      
    uint8_t unk68[0x08];
    RefCounted_14221ab20* ref;   
};

extern void* DAT_142ed14d0;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1422190e0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221ab20* fl_events_AsyncErrorEvent_scalar_deleting_destructor_3(Object_14221ab20* object, int deleteFlag)
{
    object->vtable = &DAT_142ed14d0;

    RefCounted_14221ab20* ref = object->ref;
    if (ref != 0)
    {
        if ((reinterpret_cast<uintptr_t>(ref) & 1) != 0)
        {
            object->ref = reinterpret_cast<RefCounted_14221ab20*>(reinterpret_cast<uintptr_t>(ref) - 1);
        }
        else
        {
            uint32_t flags = ref->flags;
            if ((flags & 0x3fffff) != 0)
            {
                ref->flags = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal(reinterpret_cast<RefCounted_1422190e0*>(ref));
            }
        }
    }

    Owner_14221ab20* owner = object->owner;
    if (--owner->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(owner));

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if ((deleteFlag & 1) != 0)
    {
        Allocator_14221ab20* allocator = (*reinterpret_cast<Allocator_14221ab20**>(&Scaleform_Memory_pGlobalHeap));
        allocator->Free(object);
    }

    return object;
}
}   // namespace f4m_14221ab20

// @f4 0x14221ab90
// Scaleform::GFx::AS3::ClassTraits::fl_events::ContextMenuEvent::`scalar deleting destructor'
namespace f4m_14221aba0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221aba0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221aba0

// @f4 0x14221ac00
// Scaleform::GFx::AS3::Classes::fl_events::ContextMenuEvent::`scalar deleting destructor'
namespace f4m_14221ac10 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ContextMenuEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ac10

// @f4 0x14221ac40
// Scaleform::GFx::AS3::ClassTraits::fl_events::DataEvent::`scalar deleting destructor'
namespace f4m_14221ac50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ac50(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ac50

// @f4 0x14221acb0
// Scaleform::GFx::AS3::Classes::fl_events::DataEvent::`scalar deleting destructor'
namespace f4m_14221acc0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_DataEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221acc0

// @f4 0x14221acf0
// Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221ad00 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ad00(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ad00

// @f4 0x14221ad60
// Scaleform::GFx::AS3::Classes::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221ad70 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ad70

// @f4 0x14221ada0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221adb0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_ErrorEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221adb0

// @f4 0x14221ade0
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::`scalar deleting destructor'
namespace f4m_14221adf0 {
struct Heap_14221adf0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode_14221adf0 {
    char pad[0x18];
    int RefCount;
    void GFx_ASStringNode_ReleaseNode();   // ReleaseNode  src: PDB
};

struct ErrorEvent_14221adf0 {
    char pad[0x60];
    ASStringNode_14221adf0* pText;   // src: reasoned
    void fl_events_Event_dtor();   // Event::~Event  src: PDB
};

extern Heap_14221adf0* Scaleform_Memory_pGlobalHeap;   // src: reasoned

// src: PC_PDB_2019 0x14221adf0
ErrorEvent_14221adf0* fl_events_ErrorEvent_scalar_deleting_destructor_3(ErrorEvent_14221adf0* self, unsigned flags) {
    ASStringNode_14221adf0* node = self->pText;
    if (--node->RefCount == 0) {
        node->GFx_ASStringNode_ReleaseNode();
    }
    self->fl_events_Event_dtor();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221adf0

// @f4 0x14221ae30
// Scaleform::GFx::AS3::ClassTraits::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221ae40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ae40(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ae40

// @f4 0x14221aea0
// Scaleform::GFx::AS3::Classes::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221aeb0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_Event_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aeb0

// @f4 0x14221aee0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221aef0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_Event_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221aef0

// @f4 0x14221af20
// Scaleform::GFx::AS3::Instances::fl_events::Event::`scalar deleting destructor'
namespace f4m_14221af30 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_Event_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221af30

// @f4 0x14221af60
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221af70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221af70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221af70

// @f4 0x14221afd0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221afe0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_EventDispatcher_dtor(void*, int);

void* fl_events_EventDispatcher_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221afe0

// @f4 0x14221b010
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221b020 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_EventDispatcher_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b020

// @f4 0x14221b050
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::`scalar deleting destructor'
namespace f4m_14221b060 {
struct Manager_14221b0b0;

extern void* DAT_142ed0c60;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor(void* object);
void AS3_Instance_dtor(void* object);

struct Object_14221b060
{
    void* vtable;              
    char unk08[0x40];
    void* unk48;               
};

Object_14221b060* fl_events_EventDispatcher_scalar_deleting_destructor_3(Object_14221b060* self, int flags)
{
    self->vtable = &DAT_142ed0c60;
    Scaleform_AutoPtr_dtor(&self->unk48);
    AS3_Instance_dtor(self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        typedef void (*FreeFn_14221b060)(void*, void*);
        ((FreeFn_14221b060)vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_14221b060

// @f4 0x14221b0f0
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventPhase::`scalar deleting destructor'
namespace f4m_14221b100 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b100(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b100

// @f4 0x14221b160
// Scaleform::GFx::AS3::Classes::fl_events::EventPhase::`scalar deleting destructor'
namespace f4m_14221b170 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_EventPhase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b170

// @f4 0x14221b1a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b1b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b1b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b1b0

// @f4 0x14221b210
// Scaleform::GFx::AS3::Classes::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b220 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_FocusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b220

// @f4 0x14221b250
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b260 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_FocusEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b260

// @f4 0x14221b290
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::`scalar deleting destructor'
namespace f4m_14221b2a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_events_Event_dtor(void*);

void* fl_events_FocusEvent_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_events_Event_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b2a0

// @f4 0x14221b300
// Scaleform::GFx::AS3::ClassTraits::fl_events::FullScreenEvent::`scalar deleting destructor'
namespace f4m_14221b310 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b310(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b310

// @f4 0x14221b370
// Scaleform::GFx::AS3::Classes::fl_events::FullScreenEvent::`scalar deleting destructor'
namespace f4m_14221b380 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_FullScreenEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b380

// @f4 0x14221b3b0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b3c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b3c0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b3c0

// @f4 0x14221b420
// Scaleform::GFx::AS3::Classes::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b430 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GeolocationEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b430

// @f4 0x14221b460
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b470 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_GeolocationEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b470

// @f4 0x14221b4a0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::`scalar deleting destructor'
namespace f4m_14221b4b0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_GeolocationEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b4b0

// @f4 0x14221b4e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b4f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b4f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b4f0

// @f4 0x14221b550
// Scaleform::GFx::AS3::Classes::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b560 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b560

// @f4 0x14221b590
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b5a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_GestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b5a0

// @f4 0x14221b5d0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::`scalar deleting destructor'
namespace f4m_14221b5e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_GestureEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b5e0

// @f4 0x14221b610
// Scaleform::GFx::AS3::ClassTraits::fl_events::GesturePhase::`scalar deleting destructor'
namespace f4m_14221b620 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b620(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b620

// @f4 0x14221b680
// Scaleform::GFx::AS3::Classes::fl_events::GesturePhase::`scalar deleting destructor'
namespace f4m_14221b690 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_GesturePhase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b690

// @f4 0x14221b6c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::HTTPStatusEvent::`scalar deleting destructor'
namespace f4m_14221b6d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b6d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b6d0

// @f4 0x14221b730
// Scaleform::GFx::AS3::Classes::fl_events::HTTPStatusEvent::`scalar deleting destructor'
namespace f4m_14221b740 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_HTTPStatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b740

// @f4 0x14221b770
// Scaleform::GFx::AS3::ClassTraits::fl_events::IEventDispatcher::`scalar deleting destructor'
namespace f4m_14221b780 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b780(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b780

// @f4 0x14221b850
// Scaleform::GFx::AS3::Classes::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b860 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_IMEEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b860

// @f4 0x14221b890
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b8a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_IMEEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b8a0

// @f4 0x14221b8d0
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b8e0 {
class Allocator_14221b8e0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14221b8e0* Scaleform_Memory_pGlobalHeap;
inline Allocator_14221b8e0& GetAllocator_14221b8e0() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 { namespace Instances { namespace fl {

class Object_FUN_142219050
{
public:
    virtual ~Object_FUN_142219050() throw();
    char pad08[0x60 - 8];
};

class __declspec(novtable) IMEEvent : public Object_FUN_142219050
{
public:
    virtual ~IMEEvent() throw() {}

    static void operator delete(void* p) { GetAllocator_14221b8e0().Free(p); }

    void* fl_events_IMEEvent_scalar_deleting_destructor_3(uint32_t flags);

    ASString text;      // 0x60
};

// src: PC_PDB_2019 0x14221b8e0
void* IMEEvent::fl_events_IMEEvent_scalar_deleting_destructor_3(uint32_t flags)
{
    this->IMEEvent::~IMEEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}

}}}}}
}   // namespace f4m_14221b8e0

// @f4 0x14221b920
// Scaleform::GFx::AS3::ClassTraits::fl_events::IOErrorEvent::`scalar deleting destructor'
namespace f4m_14221b930 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221b930(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221b930

// @f4 0x14221b990
// Scaleform::GFx::AS3::Classes::fl_events::IOErrorEvent::`scalar deleting destructor'
namespace f4m_14221b9a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_IOErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b9a0

// @f4 0x14221b9d0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent::`scalar deleting destructor'
namespace f4m_14221b9e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_IOErrorEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221b9e0

// @f4 0x14221ba10
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::`scalar deleting destructor'
namespace f4m_14221ba20 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

struct RefCounted_14221ba20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;              
};

struct Object_14221ba20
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
    RefCounted_14221ba20* field60;
    uint64_t unk68;
    RefCounted_14221ba20* field70;
};

struct Manager_14221ba20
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
    virtual void unk60(Object_14221ba20* object);
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221ba20* fl_events_IOErrorEvent_scalar_deleting_destructor_3(Object_14221ba20* object, int flags)
{
    RefCounted_14221ba20* r70 = object->field70;
    if (--r70->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(r70));

    RefCounted_14221ba20* r60 = object->field60;
    if (--r60->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(r60));

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if (flags & 1)
        (*reinterpret_cast<Manager_14221ba20**>(&Scaleform_Memory_pGlobalHeap))->unk60(object);

    return object;
}
}   // namespace f4m_14221ba20

// @f4 0x14221ba70
// Scaleform::GFx::AS3::ClassTraits::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221ba80 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221ba80(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221ba80

// @f4 0x14221bae0
// Scaleform::GFx::AS3::Classes::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221baf0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_KeyboardEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221baf0

// @f4 0x14221bb20
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221bb30 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_KeyboardEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bb30

// @f4 0x14221bb60
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::`scalar deleting destructor'
namespace f4m_14221bb70 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_KeyboardEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bb70

// @f4 0x14221bba0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener::`scalar deleting destructor'
namespace f4m_14221bbb0 {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value
			{
			public:
				~Value()
				{
					uint32_t f = Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (IsWeakFlag(f))
							ReleaseWeakRef();
						else
							AS3_Value_ReleaseInternal();
					}
				}

				static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }

				uint32_t Flags;  // 00
				uint32_t pad04;  // 04
				void* Bonus;     // 08
				void* pObject;   // 10
				uint64_t unk18;  // 18

			private:
				void ReleaseWeakRef();
				void AS3_Value_ReleaseInternal();  // ReleaseInternal
			};

			namespace Instances
			{
				namespace fl_events
				{
					class EventDispatcher
					{
					public:
						struct Listener
						{
							static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
							void* EventDispatcher_Listener_scalar_deleting_destructor(unsigned int flags);

							int32_t Priority;  // 00
							uint32_t pad04;    // 04
							Value mFunction;   // 08
						};
					};

					// src: PC_PDB_2019 0x14221bbb0 (scalar deleting destructor)
					void* EventDispatcher::Listener::EventDispatcher_Listener_scalar_deleting_destructor(unsigned int flags)
					{
						this->~Listener();
						if (flags & 1)
							operator delete(this);
						return this;
					}
				}
			}
		}
	}
}
}   // namespace f4m_14221bbb0

// @f4 0x14221bc00
// Scaleform::GFx::AS3::ClassTraits::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bc10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bc10(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bc10

// @f4 0x14221bc70
// Scaleform::GFx::AS3::Classes::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bc80 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_MouseEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bc80

// @f4 0x14221bcb0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bcc0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_MouseEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bcc0

// @f4 0x14221bcf0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::`scalar deleting destructor'
namespace f4m_14221bd00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_events_Event_dtor(void*);

void* fl_events_MouseEvent_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_events_Event_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bd00

// @f4 0x14221bd60
// Scaleform::GFx::AS3::ClassTraits::fl_events::NetStatusEvent::`scalar deleting destructor'
namespace f4m_14221bd70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bd70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bd70

// @f4 0x14221bdd0
// Scaleform::GFx::AS3::Classes::fl_events::NetStatusEvent::`scalar deleting destructor'
namespace f4m_14221bde0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_NetStatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bde0

// @f4 0x14221be10
// Scaleform::GFx::AS3::InstanceTraits::fl_events::NetStatusEvent::`scalar deleting destructor'
namespace f4m_14221be20 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_NetStatusEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221be20

// @f4 0x14221be50
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::`scalar deleting destructor'
namespace f4m_14221be60 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

struct RefCounted_14221be60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct Object_14221be60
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
    RefCounted_14221be60* unk60;   
    RefCounted_14221be60* unk68;   
};

struct Allocator_14221be60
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
    virtual void Free(void* object);   
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221be60* fl_events_NetStatusEvent_scalar_deleting_destructor_3(Object_14221be60* object, int flags)
{
    RefCounted_14221be60* a = object->unk68;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(a));

    RefCounted_14221be60* b = object->unk60;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(b));

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_14221be60**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace f4m_14221be60

// @f4 0x14221beb0
// Scaleform::GFx::AS3::ClassTraits::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bec0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bec0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bec0

// @f4 0x14221bf20
// Scaleform::GFx::AS3::Classes::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bf30 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_PressAndTapGestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bf30

// @f4 0x14221bf60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bf70 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_PressAndTapGestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bf70

// @f4 0x14221bfa0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::`scalar deleting destructor'
namespace f4m_14221bfb0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_PressAndTapGestureEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221bfb0

// @f4 0x14221bfe0
// Scaleform::GFx::AS3::ClassTraits::fl_events::ProgressEvent::`scalar deleting destructor'
namespace f4m_14221bff0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221bff0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221bff0

// @f4 0x14221c050
// Scaleform::GFx::AS3::Classes::fl_events::ProgressEvent::`scalar deleting destructor'
namespace f4m_14221c060 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_ProgressEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c060

// @f4 0x14221c090
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent::`scalar deleting destructor'
namespace f4m_14221c0a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_ProgressEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c0a0

// @f4 0x14221c0d0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::`scalar deleting destructor'
namespace f4m_14221c0e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_ProgressEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c0e0

// @f4 0x14221c110
// Scaleform::GFx::AS3::ClassTraits::fl_events::SecurityErrorEvent::`scalar deleting destructor'
namespace f4m_14221c120 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c120(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c120

// @f4 0x14221c180
// Scaleform::GFx::AS3::Classes::fl_events::SecurityErrorEvent::`scalar deleting destructor'
namespace f4m_14221c190 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_SecurityErrorEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c190

// @f4 0x14221c1c0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientation::`scalar deleting destructor'
namespace f4m_14221c1d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c1d0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c1d0

// @f4 0x14221c230
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientation::`scalar deleting destructor'
namespace f4m_14221c240 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StageOrientation_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c240

// @f4 0x14221c270
// Scaleform::GFx::AS3::ClassTraits::fl_events::StageOrientationEvent::`scalar deleting destructor'
namespace f4m_14221c280 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c280(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c280

// @f4 0x14221c2e0
// Scaleform::GFx::AS3::Classes::fl_events::StageOrientationEvent::`scalar deleting destructor'
namespace f4m_14221c2f0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StageOrientationEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c2f0

// @f4 0x14221c320
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent::`scalar deleting destructor'
namespace f4m_14221c330 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_StageOrientationEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c330

// @f4 0x14221c360
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::`scalar deleting destructor'
namespace f4m_14221c370 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_StageOrientationEvent_dtor(void*, int);

void* fl_events_StageOrientationEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_StageOrientationEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c370

// @f4 0x14221c3a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::StatusEvent::`scalar deleting destructor'
namespace f4m_14221c3b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c3b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c3b0

// @f4 0x14221c410
// Scaleform::GFx::AS3::Classes::fl_events::StatusEvent::`scalar deleting destructor'
namespace f4m_14221c420 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_StatusEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c420

// @f4 0x14221c450
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent::`scalar deleting destructor'
namespace f4m_14221c460 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_StatusEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c460

// @f4 0x14221c490
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::`scalar deleting destructor'
namespace f4m_14221c4a0 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

struct RefCounted_14221c4a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct Object_14221c4a0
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
    RefCounted_14221c4a0* unk60;   
    RefCounted_14221c4a0* unk68;   
};

struct Allocator_14221c4a0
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
    virtual void Free(void* object);   
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void fl_events_Event_dtor(Holder_142218d10*);

Object_14221c4a0* fl_events_StatusEvent_scalar_deleting_destructor_3(Object_14221c4a0* object, int flags)
{
    RefCounted_14221c4a0* a = object->unk68;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(a));

    RefCounted_14221c4a0* b = object->unk60;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(b));

    fl_events_Event_dtor(reinterpret_cast<Holder_142218d10*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_14221c4a0**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace f4m_14221c4a0

// @f4 0x14221c4f0
// Scaleform::GFx::AS3::ClassTraits::fl_events::SyncEvent::`scalar deleting destructor'
namespace f4m_14221c500 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c500(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c500

// @f4 0x14221c560
// Scaleform::GFx::AS3::Classes::fl_events::SyncEvent::`scalar deleting destructor'
namespace f4m_14221c570 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_SyncEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c570

// @f4 0x14221c5a0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TextEvent::`scalar deleting destructor'
namespace f4m_14221c5b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c5b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c5b0

// @f4 0x14221c610
// Scaleform::GFx::AS3::Classes::fl_events::TextEvent::`scalar deleting destructor'
namespace f4m_14221c620 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TextEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c620

// @f4 0x14221c650
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent::`scalar deleting destructor'
namespace f4m_14221c660 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TextEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c660

// @f4 0x14221c690
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::`scalar deleting destructor'
namespace f4m_14221c6a0 {
struct Heap_14221c6a0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode_14221c6a0 {
    char pad[0x18];
    int RefCount;
    void GFx_ASStringNode_ReleaseNode();   // ReleaseNode  src: PDB
};

struct ErrorEvent_14221c6a0 {
    char pad[0x60];
    ASStringNode_14221c6a0* pText;   // src: reasoned
    void fl_events_Event_dtor();   // Event::~Event  src: PDB
};

extern Heap_14221c6a0* Scaleform_Memory_pGlobalHeap;   // src: reasoned

// src: PC_PDB_2019 0x14221c6a0
ErrorEvent_14221c6a0* fl_events_TextEvent_scalar_deleting_destructor_3(ErrorEvent_14221c6a0* self, unsigned flags) {
    ASStringNode_14221c6a0* node = self->pText;
    if (--node->RefCount == 0) {
        node->GFx_ASStringNode_ReleaseNode();
    }
    self->fl_events_Event_dtor();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c6a0

// @f4 0x14221c6e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::TimerEvent::`scalar deleting destructor'
namespace f4m_14221c6f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c6f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c6f0

// @f4 0x14221c750
// Scaleform::GFx::AS3::Classes::fl_events::TimerEvent::`scalar deleting destructor'
namespace f4m_14221c760 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TimerEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c760

// @f4 0x14221c790
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent::`scalar deleting destructor'
namespace f4m_14221c7a0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TimerEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c7a0

// @f4 0x14221c7d0
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::`scalar deleting destructor'
namespace f4m_14221c7e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_TimerEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c7e0

// @f4 0x14221c810
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c820 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c820(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c820

// @f4 0x14221c880
// Scaleform::GFx::AS3::Classes::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c890 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TouchEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c890

// @f4 0x14221c8c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c8d0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TouchEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c8d0

// @f4 0x14221c970
// Scaleform::GFx::AS3::ClassTraits::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221c980 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14221c980(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c980

// @f4 0x14221c9e0
// Scaleform::GFx::AS3::Classes::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221c9f0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_events_TransformGestureEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c9f0

// @f4 0x14221ca20
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221ca30 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_events_TransformGestureEvent_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ca30

// @f4 0x14221ca60
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::`scalar deleting destructor'
namespace f4m_14221ca70 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_events_Event_dtor(void*, int);

void* fl_events_TransformGestureEvent_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ca70

// @f4 0x14221caa0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::AS3Constructor   as3_obj_events_applifecycleevent.cpp:99
namespace f4m_14221cab0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool Result;
};

class StringManager;

class Value
{
public:
    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    int GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && pObject == 0;
    }

    unsigned long Flags;        // 0x00
    char pad04[4];
    void* Bonus;                // 0x08
    void* pObject;              // 0x10
    void* pExtra;               // 0x18
};

struct VM_14221cab0
{
    char pad00[0x10];
    StringManager* pStringManager;      // 0x10
};

struct Traits_14221cab0
{
    char pad00[0x80];
    VM_14221cab0* pVM;                  // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits_14221cab0* pTraits;          // 0x28
    char pad30[0x10];
};
}
namespace fl_events {

class Event : public fl::Object
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    char pad40[0x20];
};

class AppLifecycleEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
public:
    Value Status;                       // 0x60
};

// src: PC_PDB_2019 0x14221cab0
void AppLifecycleEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);
    VM_14221cab0* vm = pTraits->pVM;
    if (argc >= 4)
    {
        Status.Assign(argv[3]);
        if (!argv[3].IsNullObject())
            Status.ToStringValue(*vm->pStringManager);
    }
}

}}}}}
}   // namespace f4m_14221cab0

// @f4 0x14221cb20
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::AS3Constructor   as3_obj_events_errorevent.cpp:89
namespace f4m_14221cb30 {
struct SourceObject_14221cea0;
struct TargetObject_14221cea0;

struct SourceData_14221cb30
{
    uint8_t unk00[0x60];
    uint32_t flags;          
    uint8_t unk64[0x0c];
    uint64_t value;          
};

struct TargetData_14221cb30
{
    uint8_t unk00[0x68];
    uint32_t field68;        
};
void fl_events_Event_AS3Constructor(SourceObject_14221cea0*,uint32_t,TargetObject_14221cea0*);

void fl_events_ErrorEvent_AS3Constructor(TargetData_14221cb30* target, uint32_t count, SourceData_14221cb30* source)
{
    fl_events_Event_AS3Constructor((SourceObject_14221cea0*)target, count, (TargetObject_14221cea0*)source);

    if (count < 4)
        return;

    uint32_t kind = source->flags & 0x1f;

    if (kind - 0xc <= 3 || kind == 0xa)
    {
        if (source->value == 0)
            return;
    }

    if (kind - 2 <= 1)
        target->field68 = (uint32_t)source->value;
}
}   // namespace f4m_14221cb30

// @f4 0x14221cb80
// Scaleform::GFx::AS3::Instances::fl_events::Event::AS3Constructor   as3_obj_events_event.cpp:235
namespace f4m_14221cb90 {
struct Shared_14221cb90 {
    char pad[0x18];
    int refCount;
};

struct Temp_14221cb90 {
    void* pad0;
    Shared_14221cb90* shared;
};

Temp_14221cb90* VM_Error_ctor(Temp_14221cb90* out, int id, void* arg);
void AS3_VM_ThrowArgumentError(void* arg, Temp_14221cb90* text);
void GFx_ASStringNode_ReleaseNode(Shared_14221cb90* shared);

namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

struct Services_14221cb90 {
    char pad[0x80];
    void* settings;
};

namespace Instances { namespace fl {

class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Services_14221cb90* services;   // 0x28
    char pad30[0x10];
};

}

namespace fl_events {

class Event : public fl::Object
{
protected:
    // src: PC_PDB_2019 0x14221cb90
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    ASString Type;          // 0x40
    void* CurrentTarget;    // 0x48
    void* Target;           // 0x50
    unsigned int Phase;     // 0x58
    bool Bubbles : 1;       // 0x5c
    bool Cancelable : 1;
};

void Event::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
    {
        void* settings = services->settings;
        Temp_14221cb90 temp;
        AS3_VM_ThrowArgumentError(settings, VM_Error_ctor(&temp, 0x427, settings));
        Shared_14221cb90* shared = temp.shared;
        if (--shared->refCount == 0)
            GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    argv[0].Convert2String(Type);
    if (argc >= 2)
        Bubbles = argv[1].Convert2Boolean();
    if (argc >= 3)
        Cancelable = argv[2].Convert2Boolean();
}

}}}}}
}   // namespace f4m_14221cb90

// @f4 0x14221cc40
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::AS3Constructor   as3_obj_events_focusevent.cpp:184
namespace f4m_14221cc50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    uint8_t pad78[0x8];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj48
{
};

unsigned char AS3_Value_Convert2Boolean(void*);
void* AS3_Value_Convert2UInt32(void*, void*, void*);
unsigned char AS3_VM_IsOfType(void*, void*, const char*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);
void* AS3_SPtr_SetPtr(void*, void*);

void fl_events_FocusEvent_AS3Constructor(Object* apArg1, int apArg2, Object3* apArg3)
{
    int tmp;
    StackObj48 tmp2;
    fl_events_Event_AS3Constructor(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value3);
                }
            }
            apArg1->m68 = 0;
        }
        void* value8 = apArg3->m70;
        if (apArg3->m70 != 0)
        {
            void* value5 = apArg3->m70;
            unsigned char result3 = AS3_VM_IsOfType(apArg1->m28->m80, &apArg3->m60, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result3 != 0)
            {
                AS3_SPtr_SetPtr(&apArg1->m68, value5);
            }
            value8 = value5;
        }
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result5 = AS3_Value_Convert2Boolean(&apArg3->m80);
        apArg1->m60 = result5;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        AS3_Value_Convert2UInt32(&apArg3->ma0, &tmp2, &tmp);
        apArg1->m64 = tmp;
    }
}
}   // namespace f4m_14221cc50

// @f4 0x14221ce90
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::AS3Constructor   as3_obj_events_ioerrorevent.cpp:114
namespace f4m_14221cea0 {
struct SourceObject_14221cea0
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
};

struct TargetObject_14221cea0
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
};

void fl_events_Event_AS3Constructor(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target);
void AS3_Value_Convert2String(void* targetData, uint32_t* result, void* sourceData);

void fl_events_IOErrorEvent_AS3Constructor(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target)
{
    fl_events_Event_AS3Constructor(source, count, target);

    if (count >= 4)
    {
        uint32_t result;
        AS3_Value_Convert2String(&target->unk60, &result, &source->unk70);
    }
}
}   // namespace f4m_14221cea0

// @f4 0x14221cee0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::AS3Constructor   as3_obj_events_mouseevent.cpp:357
namespace f4m_14221cef0 {
// src: PC_PDB_2019 0x14221cef0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (header helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline double PixelsToTwips<double>(double value)
        {
            return value * 20.0;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class VMAppDomain;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, Number, GetObject, conversions)
            class Value
            {
            public:
                typedef double Number;

                Object* GetObject() const { return VObj; }

                CheckResult Convert2Number(Number& result) const;
                CheckResult Convert2Int32(long& result) const;
                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, IsOfType, GetCurrentAppDomain)
            class VM
            {
            public:
                bool IsOfType(const Value& value, const char* typeName, VMAppDomain& domain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void AS3Constructor(unsigned int argc, const Value* argv);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class InteractiveObject : public fl::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release)
            template <>
            class SPtr<Instances::fl_display::InteractiveObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::InteractiveObject* p) { return SetPtr(p); }

                SPtr& SetPtr(Instances::fl_display::InteractiveObject* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        // a tagged pointer holds no reference
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_display::InteractiveObject*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Instances::fl_display::InteractiveObject* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Event : public fl::Object
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        uint8_t unknown040[0x1c];
                        bool Bubbles : 1;
                    };

                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class MouseEvent : public Event
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                        double LocalX;
                        double LocalY;
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };

                    void MouseEvent::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc < 2)
                        {
                            // a mouse event bubbles by default
                            Bubbles = true;
                        }
                        if (argc >= 4)
                        {
                            Value::Number v;
                            argv[3].Convert2Number(v).DoNotCheck();
                            LocalX = Render::PixelsToTwips(v);
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v).DoNotCheck();
                            LocalY = Render::PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            RelatedObj = 0;
                            AS3::Object* related = argv[5].GetObject();
                            if (related)
                            {
                                if (GetVM().IsOfType(argv[5], "flash.display.InteractiveObject", GetVM().GetCurrentAppDomain()))
                                {
                                    RelatedObj = static_cast<fl_display::InteractiveObject*>(related);
                                }
                            }
                        }
                        if (argc >= 7)
                        {
                            CtrlKey = argv[6].Convert2Boolean();
                        }
                        if (argc >= 8)
                        {
                            AltKey = argv[7].Convert2Boolean();
                        }
                        if (argc >= 9)
                        {
                            ShiftKey = argv[8].Convert2Boolean();
                        }
                        if (argc >= 10)
                        {
                            // the left button
                            if (argv[9].Convert2Boolean())
                            {
                                ButtonsMask |= 1;
                            }
                            else
                            {
                                ButtonsMask &= ~1;
                            }
                        }
                        if (argc >= 11)
                        {
                            long v;
                            argv[10].Convert2Int32(v).DoNotCheck();
                            Delta = v;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221cef0

// @f4 0x14221d090
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::AS3Constructor   as3_obj_events_netstatusevent.cpp:112
namespace f4m_14221d0a0 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* node;
};

namespace AS3 {

class CheckResult {
public:
    CheckResult(const CheckResult& other);
    bool result;
};

class Value {
public:
    class Extra {
    public:
        uint64_t bits;
    };

    class VU {
    public:
        uint64_t bits[2];
    };

    CheckResult Convert2String(ASString& out) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances {
namespace fl_events {

class Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

class NetStatusEvent : public Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x14221d0a0
void NetStatusEvent::AS3Constructor(unsigned int argc, Value const* argv)
{
    Event::AS3Constructor(argc, argv);
    if (argc >= 4) {
        argv[3].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x60));
    }
    if (argc >= 5) {
        argv[4].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x68));
    }
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14221d0a0

// @f4 0x14221d350
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::AS3Constructor   as3_obj_events_stageorientationevent.cpp:111
namespace f4m_14221d360 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;
class VM;

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kString = 10,
        kObject = 12,
        kThunkClosure = 15
    };

    unsigned GetKind() const { return Flags & 0x1F; }
    bool IsObject() const { return static_cast<unsigned>(GetKind() - kObject) <= static_cast<unsigned>(kThunkClosure - kObject); }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && pObject == NULL; }

    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    unsigned long Flags;
    void* Bonus;
    void* pObject;
    void* pObject2;
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    void* pMovieRoot;
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual ~Event();
    VM& GetVM() const { return pTraits->GetVM(); }

protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    unsigned int RefCount;
    Traits* pTraits;
    char unk30[0x60 - 0x30];
};

// src: PC_PDB_2019 0x14221d360
class StageOrientationEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    Value BeforeOrientation;
    Value AfterOrientation;
};

} } // namespace Instances::fl_events
} } } // namespace Scaleform::GFx::AS3


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void StageOrientationEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);

    VM& vm = GetVM();
    if (argc >= 4)
    {
        BeforeOrientation.Assign(argv[3]);
        if (!argv[3].IsNull())
            BeforeOrientation.ToStringValue(vm.GetStringManager());
    }
    if (argc >= 5)
    {
        AfterOrientation.Assign(argv[4]);
        if (!argv[3].IsNull())
            AfterOrientation.ToStringValue(vm.GetStringManager());
    }
}

} } } } }
}   // namespace f4m_14221d360

// @f4 0x14221d420
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::AS3Constructor   as3_obj_events_touchevent.cpp:405
namespace f4m_14221d430 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    Object3* m68; // +0x68
    double m70; // +0x70
    double m78; // +0x78
    double m80; // +0x80
    double m88; // +0x88
    uint8_t pad90[0x10];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x3];
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0xf];
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x1f];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x1f];
    unsigned char m120; // +0x120
    uint8_t pad121[0x1f];
    unsigned char m140; // +0x140
    uint8_t pad141[0x1f];
    unsigned char m160; // +0x160
    uint8_t pad161[0x1f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x1f];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x1f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x1f];
    unsigned char m1e0; // +0x1e0
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj58
{
};

unsigned char AS3_Value_Convert2Boolean(void*);
void* AS3_Value_Convert2Int32(void*, void*, void*);
void* AS3_Value_Convert2Number(void*, void*, void*);
unsigned char AS3_VM_IsOfType(void*, void*, const char*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);
void* AS3_SPtr_SetPtr(void*, void*);

void fl_events_TouchEvent_AS3Constructor(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj58 tmp;
    double tmp2;
    fl_events_Event_AS3Constructor(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        AS3_Value_Convert2Int32(&apArg3->m60, &tmp, &apArg1->ma8);
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result3 = AS3_Value_Convert2Boolean(&apArg3->m80);
        apArg1->mac = result3;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        AS3_Value_Convert2Number(&apArg3->ma0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m70 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 7)
    {
        AS3_Value_Convert2Number(&apArg3->mc0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m78 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 8)
    {
        AS3_Value_Convert2Number(&apArg3->me0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m80 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 9)
    {
        AS3_Value_Convert2Number(&apArg3->m100, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m88 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 0xa)
    {
        AS3_Value_Convert2Number(&apArg3->m120, &tmp, &apArg1->ma0);
    }
    if ((unsigned int)apArg2 >= 0xb)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value10 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value10);
                }
            }
            apArg1->m68 = 0;
        }
        void* value15 = apArg3->mb0;
        if (apArg3->mb0 != 0)
        {
            void* value12 = apArg3->mb0;
            unsigned char result10 = AS3_VM_IsOfType(apArg1->m28->m80, &apArg3->m140, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result10 != 0)
            {
                AS3_SPtr_SetPtr(&apArg1->m68, value12);
            }
            value15 = value12;
        }
    }
    if ((unsigned int)apArg2 >= 0xc)
    {
        unsigned char result12 = AS3_Value_Convert2Boolean(&apArg3->m160);
        apArg1->m61 = result12;
    }
    if ((unsigned int)apArg2 >= 0xd)
    {
        unsigned char result13 = AS3_Value_Convert2Boolean(&apArg3->m180);
        apArg1->m60 = result13;
    }
    if ((unsigned int)apArg2 >= 0xe)
    {
        unsigned char result14 = AS3_Value_Convert2Boolean(&apArg3->m1a0);
        apArg1->m62 = result14;
    }
    if ((unsigned int)apArg2 >= 0xf)
    {
        unsigned char result15 = AS3_Value_Convert2Boolean(&apArg3->m1c0);
        apArg1->m63 = result15;
    }
    if ((unsigned int)apArg2 >= 0x10)
    {
        unsigned char result16 = AS3_Value_Convert2Boolean(&apArg3->m1e0);
        apArg1->m64 = result16;
    }
}
}   // namespace f4m_14221d430

// @f4 0x14221dce0
// Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,32,2>::Clear   sf_arraystaticbuff.h:119
namespace f4m_14221dcf0 {
struct RefCounted_14221dcf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refAndFlags;           
};

struct Allocator_14221dcf0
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
    virtual void Free(void* memory);
};

struct Container_14221dcf0
{
    uint64_t unk00;
    uint64_t count;                 
    uint64_t unk10;
    uint64_t inlineBuffer;          
    uint8_t unk20[0xf8];
    RefCounted_14221dcf0** items;   
};

extern Allocator_14221dcf0* Scaleform_Memory_pGlobalHeap;

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_14221dcf0* object);

void Scaleform_ArrayStaticBuff_Clear(Container_14221dcf0* container)
{
    RefCounted_14221dcf0** items = container->items;
    RefCounted_14221dcf0** inlineBuffer = (RefCounted_14221dcf0**)&container->inlineBuffer;

    if (items != inlineBuffer) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            do {
                RefCounted_14221dcf0* object = *items;
                if (object != 0) {
                    if ((uintptr_t)object & 1) {
                        *items = (RefCounted_14221dcf0*)((uintptr_t)object - 1);
                    } else {
                        uint32_t refAndFlags = object->refAndFlags;
                        if ((refAndFlags & 0x3fffff) != 0) {
                            object->refAndFlags = refAndFlags - 1;
                            AS3_RefCountBaseGC_ReleaseInternal(object);
                        }
                    }
                }
                ++items;
                --remaining;
            } while (remaining != 0);
        }
        Allocator_14221dcf0* allocator = Scaleform_Memory_pGlobalHeap;
        allocator->Free(container->items);
        container->items = inlineBuffer;
        container->count = 0;
    } else {
        container->items = inlineBuffer;
        container->count = 0;
    }
}
}   // namespace f4m_14221dcf0

// @f4 0x14221de60
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::Clone   as3_obj_events_applifecycleevent.cpp:117
namespace f4m_14221de70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void AS3_Value_Assign(void*, void*);
void fl_events_Event_Clone(void*, void*);

void* fl_events_AppLifecycleEvent_Clone(Object2* apArg1, Object* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    AS3_Value_Assign(&apArg2->m0->m60, &apArg1->m60);
    return apArg2;
}
}   // namespace f4m_14221de70

// @f4 0x14221dea0
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::Clone   as3_obj_events_errorevent.cpp:101
namespace f4m_14221deb0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad0[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString& operator=(const ASString& rhs) {
        ASStringNode* p = rhs.pNode;
        ++p->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = p;
        return *this;
    }
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(const SPtr& other);
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad0[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event {
public:
    ASString Text;

    virtual SPtr<Event> Clone() const {
        SPtr<Event> p = Event::Clone();
        static_cast<TextEvent*>(p.pObject)->Text = Text;
        return p;
    }
};

class ErrorEvent : public TextEvent {
public:
    int errorID;

protected:
    virtual SPtr<Event> Clone() const;
};

SPtr<Event> ErrorEvent::Clone() const {
    SPtr<Event> p = TextEvent::Clone();
    static_cast<ErrorEvent*>(p.pObject)->errorID = errorID;
    return p;
}

}
}
}
}
}
}   // namespace f4m_14221deb0

// @f4 0x14221e810
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::Clone   as3_obj_events_focusevent.cpp:175
namespace f4m_14221e820 {
// src: PC_PDB_2019 0x14221e820
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    char pad08[0x18];
    unsigned int RefCount; // +0x20
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
};

template <class T> class SPtr
{
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_display { class InteractiveObject : public RefCountBaseGC<328> {}; }
namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual SPtr<Event> Clone() const;
    char pad24[0x58 - 0x24];
};

class FocusEvent : public Event
{
public:
    virtual SPtr<Event> Clone() const;
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

SPtr<Event> FocusEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    FocusEvent* pe = (FocusEvent*)result.pObject;
    pe->RelatedObj = RelatedObj;
    pe->ShiftKey = ShiftKey;
    pe->KeyCode = KeyCode;
    return result;
}

}}}}}
}   // namespace f4m_14221e820

// @f4 0x14221e8c0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::Clone   as3_obj_events_gestureevent.cpp:341
namespace f4m_14221e8d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

void fl_events_Event_Clone(void*, void*);

void* fl_events_GestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m61 = apArg1->m61;
    value->m62 = apArg1->m62;
    value->m63 = apArg1->m63;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m70 = apArg1->m70;
    value->m78 = apArg1->m78;
    value->m80 = apArg1->m80;
    value->m88 = apArg1->m88;
    value->m8c = apArg1->m8c;
    return apArg2;
}
}   // namespace f4m_14221e8d0

// @f4 0x14221e950
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::Clone   as3_obj_events_ioerrorevent.cpp:107
namespace f4m_14221e960 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class ErrorEvent : public Event
{
public:
    char pad60[0x10];       // 0x60
};

class IOErrorEvent : public ErrorEvent
{
protected:
    virtual SPtr<Event> Clone() const;

public:
    ASString Text;          // 0x70
};

// src: PC_PDB_2019 0x14221e960
SPtr<Event> IOErrorEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    IOErrorEvent* clone = static_cast<IOErrorEvent*>(result.pObject);
    clone->Text = Text;
    return result;
}

}
}
}
}
}
}   // namespace f4m_14221e960

// @f4 0x14221e9a0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::Clone   as3_obj_events_keyboardevent.cpp:256
namespace f4m_14221e9b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

void fl_events_Event_Clone(void*, void*);

void* fl_events_KeyboardEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m6c = apArg1->m6c;
    value->m70 = apArg1->m70;
    value->m71 = apArg1->m71;
    value->m72 = apArg1->m72;
    value->m73 = apArg1->m73;
    value->m74 = apArg1->m74;
    return apArg2;
}
}   // namespace f4m_14221e9b0

// @f4 0x14221ea10
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::Clone   as3_obj_events_mouseevent.cpp:421
namespace f4m_14221ea20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* fl_events_Event_Clone(void*, void*);

void* fl_events_MouseEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    Object3* value2 = apArg2->m0;
    apArg2->m0->m84 = apArg1->m84;
    value2->m85 = apArg1->m85;
    value2->m86 = apArg1->m86;
    value2->m60 = apArg1->m60;
    Object4* value9 = (Object4*)&apArg1->m68;
    Object6* value10 = (Object6*)&value2->m68;
    if ((void*)&apArg1->m68 != (void*)&value2->m68)
    {
        Object4* sub = (Object4*)&apArg1->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6* sub2 = (Object6*)&value2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value7);
                }
            }
        }
        sub2->m0 = (Object7*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    value2->m70 = apArg1->m70;
    value2->m78 = apArg1->m78;
    value2->m80 = apArg1->m80;
    return apArg2;
}
}   // namespace f4m_14221ea20

// @f4 0x14221eb00
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::Clone   as3_obj_events_netstatusevent.cpp:121
namespace f4m_14221eb10 {
struct RefCounted_14221eb10
{
    uint8_t unk00[0x18];
    int refCount;              
};

struct Holder_14221eb10
{
    uint8_t unk00[0x60];
    RefCounted_14221eb10* first;   
    RefCounted_14221eb10* second;  
};

void fl_events_Event_Clone(Holder_14221eb10* dest, Holder_14221eb10* source);
void GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10* object);

Holder_14221eb10* fl_events_NetStatusEvent_Clone(Holder_14221eb10* dest, Holder_14221eb10* source)
{
    fl_events_Event_Clone(dest, source);

    Holder_14221eb10* src = *(Holder_14221eb10**)source;

    RefCounted_14221eb10* first = dest->first;
    ++first->refCount;
    RefCounted_14221eb10* oldFirst = src->first;
    if (--oldFirst->refCount == 0)
        GFx_ASStringNode_ReleaseNode(oldFirst);
    src->first = first;

    RefCounted_14221eb10* second = dest->second;
    ++second->refCount;
    RefCounted_14221eb10* oldSecond = src->second;
    if (--oldSecond->refCount == 0)
        GFx_ASStringNode_ReleaseNode(oldSecond);
    src->second = second;

    return source;
}
}   // namespace f4m_14221eb10

// @f4 0x14221eb70
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::Clone   as3_obj_events_pressandtapgestureevent.cpp:213
namespace f4m_14221eb80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

void fl_events_GestureEvent_Clone(void*, void*);

void* fl_events_PressAndTapGestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_GestureEvent_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->ma0 = apArg1->ma0;
    value->ma8 = apArg1->ma8;
    value->mb0 = apArg1->mb0;
    value->mb1 = apArg1->mb1;
    return apArg2;
}
}   // namespace f4m_14221eb80

// @f4 0x14221ebf0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::Clone   as3_obj_events_progressevent.cpp:125
namespace f4m_14221ec00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

void fl_events_Event_Clone(void*, void*);

void* fl_events_ProgressEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m68 = apArg1->m68;
    return apArg2;
}
}   // namespace f4m_14221ec00

// @f4 0x14221ec30
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::Clone   as3_obj_events_stageorientationevent.cpp:137
namespace f4m_14221ec40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

void AS3_Value_Assign(void*, void*);
void fl_events_Event_Clone(void*, void*);

void* fl_events_StageOrientationEvent_Clone(Object2* apArg1, Object* apArg2)
{
    fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    AS3_Value_Assign(&apArg2->m0->m60, &apArg1->m60);
    AS3_Value_Assign(&value->m80, &apArg1->m80);
    return apArg2;
}
}   // namespace f4m_14221ec40

// @f4 0x14221ec80
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::Clone   as3_obj_events_statusevent.cpp:128
namespace f4m_14221ec90 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class StatusEvent : public Event
{
public:
    virtual SPtr<Event> fl_events_StatusEvent_Clone() const;

    ASString Code;      // 0x60
    ASString Level;     // 0x68
};

// src: PC_PDB_2019 0x14221ec90
SPtr<Event> StatusEvent::fl_events_StatusEvent_Clone() const
{
    SPtr<Event> result = Event::Clone();
    StatusEvent* clone = static_cast<StatusEvent*>(result.pObject);
    clone->Code = Code;
    clone->Level = Level;
    return result;
}

}
}
}
}
}
}   // namespace f4m_14221ec90

// @f4 0x14221ecf0
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::Clone   as3_obj_events_textevent.cpp:106
namespace f4m_14221ed00 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char unk00[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString& operator=(const ASString& src)
    {
        ASStringNode* n = src.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
};

namespace AS3 {

template <class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void v0();
    char unk08[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event
{
public:
    ASString Text;
    virtual SPtr<Event> fl_events_TextEvent_Clone() const;
};

SPtr<Event> TextEvent::fl_events_TextEvent_Clone() const
{
    SPtr<Event> r = Event::Clone();
    static_cast<TextEvent*>(r.pObject)->Text = Text;
    return r;
}

}}}}}
}   // namespace f4m_14221ed00

// @f4 0x14221ed40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::Clone   as3_obj_events_touchevent.cpp:490
namespace f4m_14221ed50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class SPtr_Event;
struct TouchEvent;
struct Object4_14221ed50;
struct Object5_14221ed50;
struct Object6_14221ed50;
struct Object7_14221ed50;


class SPtr_Event
{
public:
    SPtr_Event() {}
    TouchEvent* pObject; // +0x0
};

struct TouchEvent
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
    SPtr_Event fl_events_Event_Clone() const;
    SPtr_Event Clone() const;
};

struct Object4_14221ed50
{
    Object5_14221ed50* m0; // +0x0
};

struct Object5_14221ed50
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6_14221ed50
{
    Object7_14221ed50* m0; // +0x0
};

struct Object7_14221ed50
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* AS3_RefCountBaseGC_ReleaseInternal(void*);

// src: PC_PDB_2019 0x14221ed50 (the base Event::Clone call is still a placeholder)
SPtr_Event TouchEvent::Clone() const
{
    SPtr_Event result = fl_events_Event_Clone();
    TouchEvent* value2 = result.pObject;
    result.pObject->m60 = this->m60;
    value2->m61 = this->m61;
    value2->m62 = this->m62;
    value2->m63 = this->m63;
    value2->m64 = this->m64;
    value2->ma0 = this->ma0;
    Object4_14221ed50* value9 = (Object4_14221ed50*)&this->m68;
    Object6_14221ed50* value10 = (Object6_14221ed50*)&value2->m68;
    if ((void*)&this->m68 != (void*)&value2->m68)
    {
        Object4_14221ed50* sub = (Object4_14221ed50*)&this->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6_14221ed50* sub2 = (Object6_14221ed50*)&value2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7_14221ed50*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value7);
                }
            }
        }
        sub2->m0 = (Object7_14221ed50*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    value2->m70 = this->m70;
    value2->m78 = this->m78;
    value2->m90 = this->m90;
    value2->m98 = this->m98;
    value2->m80 = this->m80;
    value2->m88 = this->m88;
    value2->ma8 = this->ma8;
    value2->mac = this->mac;
    value2->mad = this->mad;
    return result;
}
}   // namespace f4m_14221ed50

// @f4 0x14221ee80
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::Clone   as3_obj_events_transformgestureevent.cpp:278
namespace f4m_14221ee90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

void fl_events_GestureEvent_Clone(void*, void*);

void* fl_events_TransformGestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    fl_events_GestureEvent_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->mb0 = apArg1->mb0;
    value->mb8 = apArg1->mb8;
    value->mc0 = apArg1->mc0;
    return apArg2;
}
}   // namespace f4m_14221ee90

// @f4 0x14221efa0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateAccelerometerEventObject   as3_obj_events_eventdispatcher.cpp:1360
namespace f4m_14221efb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x380];
    void* m380;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

extern "C" void AS3_Value_ctor(void*, void*, void*, void*);
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
extern "C" void AS3_SPtr_SetPtr_2(void*, void*);
extern "C" void AS3_ASVM_constructInstance(void*, void*, void*, int, void*);

void* fl_events_EventDispatcher_CreateAccelerometerEventObject(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    struct { uint32_t m0; uint8_t pad[0x1c]; } tmp_o;
    uint32_t& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m380, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    apArg2->m0->m78 = apArg3->m18;
    apArg2->m0->m60 = apArg3->m20;
    apArg2->m0->m68 = apArg3->m28;
    apArg2->m0->m70 = apArg3->m30;
    uint32_t value = tmp;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
            return apArg2;
        }
        AS3_Value_ReleaseInternal(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221efb0

// @f4 0x14221f190
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateEventObject   as3_obj_events_eventdispatcher.cpp:447
namespace f4m_14221f1a0 {
struct Holder_14221f1a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* inner;
};

void* AS3_Traits_GetConstructor(void* inner);
void* fl_events_EventDispatcher_CreateEventObject(void* target, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5);

void* fl_events_EventDispatcher_CreateEventObject_2(Holder_14221f1a0* holder, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5)
{
    void* inner = AS3_Traits_GetConstructor(holder->inner);
    fl_events_EventDispatcher_CreateEventObject(inner, arg2, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_14221f1a0

// @f4 0x14221f350
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateFocusEventObject   as3_obj_events_eventdispatcher.cpp:469
namespace f4m_14221f360 {
struct Owner_14221f360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* AS3_Traits_GetConstructor(void* obj);
void fl_events_EventDispatcher_CreateFocusEventObject(void* target, void* arg2, void* arg3, void* arg4, uint32_t stack20, uint8_t stack28, uint32_t stack30);

void* fl_events_EventDispatcher_CreateFocusEventObject_2(Owner_14221f360* owner, void* arg2, void* arg3, void* arg4,
                    uint32_t a5, uint8_t a6, uint32_t a7)
{
    void* result = AS3_Traits_GetConstructor(owner->unk28);
    fl_events_EventDispatcher_CreateFocusEventObject(result, arg2, arg3, arg4, a5, a6, a7);
    return arg2;
}
}   // namespace f4m_14221f360

// @f4 0x14221f3c0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateGamePadAnalogEventObject   as3_obj_events_eventdispatcher.cpp:1322
namespace f4m_14221f3d0 {
struct Variant_14221f3d0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};
void AS3_Value_ReleaseWeakRef(uint32_t*);
void AS3_Value_ReleaseInternal(uint32_t*);

inline void Variant_14221f3d0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((uint32_t*)this);
        else
            AS3_Value_ReleaseInternal((uint32_t*)this);
    }
}

struct Args_14221f3d0
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint8_t unk10;       
    int8_t unk11;        
    uint16_t unk12;      
    float flt14;         
    float flt18;         
};

struct Object_14221f3d0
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
    uint32_t unk58;      
    uint8_t flag5c;      
    uint8_t unk5d;       
    uint16_t unk5e;      
    uint32_t unk60;      
    int32_t unk64;       
    double dbl68;        
    double dbl70;        
};

struct Provider_14221f3d0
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
    uint64_t unk0a0;     
    uint64_t unk0a8;     
    uint64_t unk0b0;     
    uint64_t unk0b8;     
    uint64_t unk0c0;     
    uint64_t unk0c8;     
    uint64_t unk0d0;     
    uint64_t unk0d8;     
    uint64_t unk0e0;     
    uint64_t unk0e8;     
    uint64_t unk0f0;     
    uint64_t unk0f8;     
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
    uint64_t unk248;     
    uint64_t unk250;     
    uint64_t unk258;     
    uint64_t unk260;     
    uint64_t unk268;     
    uint64_t unk270;     
    uint64_t unk278;     
    uint64_t unk280;     
    uint64_t unk288;     
    uint64_t unk290;     
    uint64_t unk298;     
    uint64_t unk2a0;     
    uint64_t unk2a8;     
    uint64_t unk2b0;     
    uint64_t unk2b8;     
    uint64_t unk2c0;     
    uint64_t unk2c8;     
    uint64_t unk2d0;     
    uint64_t unk2d8;     
    uint64_t unk2e0;     
    uint64_t unk2e8;     
    uint64_t unk2f0;     
    uint64_t unk2f8;     
    uint64_t unk300;     
    uint64_t unk308;     
    uint64_t unk310;     
    uint64_t unk318;     
    uint64_t unk320;     
    uint64_t unk328;     
    void* unk330;        
};

struct Source_14221f3d0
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
    Provider_14221f3d0* provider80; 
};

struct State_14221f3d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    Source_14221f3d0* source28; 
};

void AS3_Value_ctor(Variant_14221f3d0* variant, void* handle, Args_14221f3d0* args);
void AS3_ASVM_constructInstance(Provider_14221f3d0* provider, Object_14221f3d0** result, void* data, int flags, Variant_14221f3d0* variant);
void AS3_SPtr_SetPtr_2(uint64_t* slot, void* value);

Object_14221f3d0** fl_events_EventDispatcher_CreateGamePadAnalogEventObject(State_14221f3d0* state, Object_14221f3d0** result, Args_14221f3d0* args, void* handle, void* extra)
{
    *result = 0;

    Variant_14221f3d0 variant;
    AS3_Value_ctor(&variant, handle, args);

    Provider_14221f3d0* provider = state->source28->provider80;
    AS3_ASVM_constructInstance(provider, result, provider->unk330, 1, &variant);

    AS3_SPtr_SetPtr_2(&(*result)->unk50, extra);

    (*result)->flag5c |= 1;
    (*result)->flag5c &= 0xfd;
    (*result)->unk60 = args->unk08;
    (*result)->unk64 = args->unk11;
    (*result)->dbl68 = (double)args->flt14;
    (*result)->dbl70 = (double)args->flt18;

    variant.Release();
    return result;
}
}   // namespace f4m_14221f3d0

// @f4 0x14221f7a0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateIOErrorEventObject   as3_obj_events_eventdispatcher.cpp:475
namespace f4m_14221f7b0 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateIOErrorEventObject(uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateIOErrorEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateIOErrorEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221f7b0

// @f4 0x14221f7e0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateKeyboardEventObject   as3_obj_events_eventdispatcher.cpp:1300
namespace f4m_14221f7f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object6* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x320];
    unsigned char m320;
    uint8_t pad321[0x7];
    unsigned char m328;
    uint8_t pad329[0x97];
    unsigned char m3c0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0xb];
    unsigned char m6c;
    uint8_t pad6d[0xb];
    int m78;
};

struct Object7
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

struct Object8
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

extern "C" void* AS3_Value_ctor(void*, void*, void*, void*);
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
extern "C" void* AS3_SPtr_SetPtr_2(void*, void*);
extern "C" void* AS3_ASVM_constructInstance(void*, void*, void*, int, void*);
extern "C" unsigned char GFx_EventId_ConvertKeyCodeToAscii(Object8*);

void* fl_events_EventDispatcher_CreateKeyboardEventObject(Object2* apArg1, Object* apArg2, Object7* apArg3, void* apArg4, void* apArg5)
{
    struct { int m0; uint8_t pad[0x1c]; } tmp_o;
    int& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    Object5* value2 = (Object5*)&apArg1->m28->m80->m328;
    if (apArg1->m28->m80->m3c0 == 0)
    {
        value2 = (Object5*)&apArg1->m28->m80->m320;
    }
    Object4* value3 = apArg1->m28->m80;
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, value2->m0, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    Object8* sub = (Object8*)&apArg2->m0->m60;
    Object6* value7 = apArg2->m0;
    sub->m0 = apArg3->m0;
    sub->m4 = apArg3->m4;
    sub->m8 = apArg3->m8;
    sub->mc = apArg3->mc;
    sub->m10 = apArg3->m10;
    sub->m11 = apArg3->m11;
    sub->m12 = apArg3->m12;
    sub->m13 = apArg3->m13;
    if (value7->m6c == 0)
    {
        unsigned char result4 = GFx_EventId_ConvertKeyCodeToAscii(sub);
        value7->m6c = result4;
    }
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    if (value3->m3c0 != 0)
    {
        apArg2->m0->m78 = apArg3->m11;
    }
    uint32_t value = (uint32_t)tmp;
    if ((int)(value & 0x1f) > 9)
    {
        uint32_t shifted = value >> 9;
        if ((uint8_t)shifted & 1)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            AS3_Value_ReleaseInternal(&tmp);
        }
    }
    return apArg2;
}
}   // namespace f4m_14221f7f0

// @f4 0x14221fa70
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateMouseCursorEventObject   as3_obj_events_eventdispatcher.cpp:507
namespace f4m_14221fa80 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateMouseCursorEventObject(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateMouseCursorEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateMouseCursorEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fa80

// @f4 0x14221fe20
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateNetStatusEvent   as3_obj_events_eventdispatcher.cpp:500
namespace f4m_14221fe30 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateNetStatusEvent(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateNetStatusEvent_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateNetStatusEvent((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fe30

// @f4 0x14221ff50
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateProgressEventObject   as3_obj_events_eventdispatcher.cpp:453
namespace f4m_14221ff60 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateProgressEventObject(uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateProgressEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateProgressEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221ff60

// @f4 0x14221ff90
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateStatusEventObject   as3_obj_events_eventdispatcher.cpp:1342
namespace f4m_14221ffa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x378];
    void* m378;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0x7];
    unsigned char m68;
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18;
    Object8* m20;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    void* m0;
};

extern "C" void AS3_Value_ReleaseInternal();
extern "C" void AS3_Value_ReleaseWeakRef();
void* AS3_Value_ctor(void*, void*, void*, void*);
void* AS3_SPtr_SetPtr_2(void*, void*);
bool AS3_ASVM_constructInstance(void*, void*, void*, uint32_t, void*);
void GFx_ASString_op_assign(void*, unsigned __int64);

struct Value
{
    uint32_t m0;
    uint8_t pad[0x1c];
};

void AS3_Value_ReleaseWeakRef(Value*);
void AS3_Value_ReleaseInternal(Value*);

void* fl_events_EventDispatcher_CreateStatusEventObject(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    Value tmp;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m378, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    (&apArg2->m0->m5c)[0] |= 1;
    (&apArg2->m0->m5c)[0] &= 0xfd;
    GFx_ASString_op_assign(&apArg2->m0->m60, (((unsigned __int64)apArg3->m18->m0) & 0xfffffffffffffffc) + 0xc);
    GFx_ASString_op_assign(&apArg2->m0->m68, (((unsigned __int64)apArg3->m20->m0) & 0xfffffffffffffffc) + 0xc);
    uint32_t flags = (&tmp.m0)[0];
    if ((int)(flags & 0x1f) > 9)
    {
        if ((((uint8_t)(flags >> 9)) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
            return apArg2;
        }
        AS3_Value_ReleaseInternal(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221ffa0

// @f4 0x1422200c0
// Scaleform::ConstructorMov<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray   sf_allocator.h:365
namespace f4m_1422200d0 {
// src: PC_PDB_2019 0x1422200d0
// Scaleform ConstructorMov<AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray: destroys count
// listeners (releasing their handler values), last first.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
    struct Listener
    {
        int Priority;
        bool UseWeakRef;
        Value mFunction;
    };
};
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray(GFx::AS3::Instances::fl_events::EventDispatcher::Listener* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Listener();
}
}
}   // namespace f4m_1422200d0

// @f4 0x142220b60
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Dispatch   as3_obj_events_eventdispatcher.cpp:719
namespace f4m_142220b70 {
extern void AS3_SPtr_SetPtr_2(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_DoDispatchEvent(uint64_t, uint64_t, uint64_t);

uint8_t fl_events_EventDispatcher_Dispatch(uint64_t argument1,int64_t argument2,uint64_t argument3)
{
  AS3_SPtr_SetPtr_2((uint64_t)(argument2 + 0x50), (uint64_t)(argument1));
  fl_events_EventDispatcher_DoDispatchEvent((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return ~(*(uint8_t *)(argument2 + 0x5c) >> 2) & 1;
}
}   // namespace f4m_142220b70

// @f4 0x142221680
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ExecuteBubblePhase   as3_obj_events_eventdispatcher.cpp:790
namespace f4m_142221690 {
struct State_142221690 {
    uint8_t unk00[0x58];
    uint32_t status;
};

struct Sub_142221690 {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Context_142221690 {
    uint8_t unk00[0x08];
    uint64_t count;
    uint8_t unk10[0x108];
    Sub_142221690** items;
};

bool fl_events_EventDispatcher_DispatchSingleEvent(Sub_142221690* item, State_142221690* state, int zero);
bool fl_events_Event_IsPropagationStopped(State_142221690* state);

bool fl_events_EventDispatcher_ExecuteBubblePhase(void* unused, State_142221690* state, Context_142221690* context)
{
    state->status = 3;
    uint64_t count = context->count;
    for (uint64_t i = 0; i < count; i++)
    {
        Sub_142221690* item = context->items[i];
        if (!fl_events_EventDispatcher_DispatchSingleEvent(item, state, 0))
        {
            void* flag = context->items[i]->unk60;
            if (flag != 0)
                *(uint16_t*)((uint8_t*)flag + 0x88) |= 0x20;
            return false;
        }
        if (fl_events_Event_IsPropagationStopped(state))
            return false;
    }
    return true;
}
}   // namespace f4m_142221690

// @f4 0x142221720
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ExecuteCapturePhase   as3_obj_events_eventdispatcher.cpp:769
namespace f4m_142221730 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (Scaleform::ArrayStaticBuff<T, SS, SID>)
template <class T, int SS, int SID> class ArrayStaticBuff
{
public:
    uint64_t GetSize() const { return Size; }
    T& operator[](uint64_t i) { return Data[i]; }

    MemoryHeap* pHeap;     // 000
    uint64_t Size;         // 008
    uint64_t Reserved;     // 010
    T Static[SS];          // 018
    T* Data;               // 118
};

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::DisplayObject, reduced: the flags word at +0x88)
class DisplayObject
{
public:
    enum { Mask_ExecutionAborted = 0x20 };
    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }

    char Unk00[0x88];
    uint16_t Flags;   // 88
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::SPtr<T>)
template <class T> class SPtr
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_display { class DisplayObject; }

namespace fl_events {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::Event)
class Event
{
public:
    enum { Phase_Capture = 1 };
    bool IsPropagationStopped() const;

    char Unk00[0x58];
    unsigned int Phase;   // 58
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher)
class EventDispatcher
{
protected:
    bool ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);
    bool DispatchSingleEvent(Event* evtObj, bool capture);
};

}  // namespace fl_events

namespace fl_display {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::DisplayObject, reduced)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    char Unk00[0x60];
    GFx::DisplayObject* pDispObj;   // 60
};

}  // namespace fl_display

namespace fl_events {

// src: PC_PDB_2019 0x142221730
bool EventDispatcher::ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
{
    evtObj->Phase = Event::Phase_Capture;
    for (int64_t i = (int64_t)evtFlowArray.GetSize() - 1; i >= 0; --i)
    {
        if (!evtFlowArray[i]->DispatchSingleEvent(evtObj, true))
        {
            if (evtFlowArray[i]->pDispObj)
                evtFlowArray[i]->pDispObj->SetExecutionAborted();
            return false;
        }
        if (evtObj->IsPropagationStopped())
            return false;
    }
    return true;
}

}  // namespace fl_events
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142221730

// @f4 0x1422217c0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::ForEachChild_GC   as3_obj_events_applifecycleevent.cpp:92
namespace f4m_1422217d0 {
// src: PC_PDB_2019 0x1422217d0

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
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class AppLifecycleEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;      // +0x48
                        const RefCountBaseGC<328>* m_pChild50;      // +0x50
                        char                       m_pad58[0x08];   // +0x58
                        Value                      Status;          // +0x60
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (Status.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, Status, pfnForEach);
}
}   // namespace f4m_1422217d0

// @f4 0x142221830
// Scaleform::GFx::AS3::Instances::fl_events::Event::ForEachChild_GC   as3_obj_events_event.cpp:330
namespace f4m_142221840 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void AS3_Object_ForEachChild_GC(void);

void fl_events_Event_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  return;
}
}   // namespace f4m_142221840

// @f4 0x142221880
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::ForEachChild_GC   as3_obj_events_eventdispatcher.cpp:1195
namespace f4m_142221890 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void AS3_Class_ForEachChild_GC(void);

void fl_events_EventDispatcher_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  AS3_Class_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_142221890

// @f4 0x1422218d0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ForEachChild_GC   as3_obj_events_eventdispatcher.cpp:435
namespace f4m_1422218e0 {
struct Context_1422218e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

void AS3_Object_ForEachChild_GC(Context_1422218e0* context);
void EventDispatcher_ListenersHash_ForEachChild_GC(void* list, void* a, void* b, void* c, Context_1422218e0* context, bool flag);

void fl_events_EventDispatcher_ForEachChild_GC_2(Context_1422218e0* context, void* a, void* b)
{
    AS3_Object_ForEachChild_GC(context);

    if (context->unk48 != 0)
    {
        EventDispatcher_ListenersHash_ForEachChild_GC(context->unk48, a, b, context->unk40, context, true);
        EventDispatcher_ListenersHash_ForEachChild_GC((char*)context->unk48 + 8, a, b, context->unk40, context, false);
    }
}
}   // namespace f4m_1422218e0

// @f4 0x142221940
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::ForEachChild_GC   as3_obj_events_focusevent.cpp:165
namespace f4m_142221950 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

typedef void (*ForEachChildGCCallback)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Object
{
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

namespace Instances {
namespace fl_events {

class FocusEvent : public Object
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

}
}
}
}
}

// src: PC_PDB_2019 0x142221950
void Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328>* prcc, void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*, Scaleform::GFx::AS3::RefCountBaseGC<328> const**)) const
{
    Scaleform::GFx::AS3::Object::ForEachChild_GC(prcc, op);

    if (*(void**)((uint8_t*)this + 0x48) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x48));
    }

    if (*(void**)((uint8_t*)this + 0x50) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x50));
    }

    if (*(void**)((uint8_t*)this + 0x68) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x68));
    }
}
}   // namespace f4m_142221950

// @f4 0x1422219a0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash::ForEachChild_GC   as3_obj_events_eventdispatcher.cpp:391
namespace f4m_1422219b0 {
namespace Scaleform { namespace GFx {
class ASString { public: void *pNode; };
namespace AS3 {
template<int> class RefCountCollector;
template<int> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*ChildOp)(Collector *, const RefCountBaseGC<328> **);
class VM {
public:
    void *pVTable;
    bool Initialized, InDestructor;
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    unsigned __int64 value[2];
    bool IsValidWeakRef() const;
};
void ForEachChild_GC_Internal(Collector *, const Value &, ChildOp);
inline void ForEachChild_GC(Collector *prcc, const Value &value, ChildOp op) {
    enum { KindMask = 31 };
    unsigned long flags = value.Flags;
    if (static_cast<int>(flags & KindMask) > 10 && !(static_cast<unsigned char>(flags >> 9) & 1))
        ForEachChild_GC_Internal(prcc, value, op);
}
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    struct Listener { unsigned Priority; Value mFunction; };
    struct ListenerArray {
        Listener *Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };
    class ListenersHash {
    public:
        struct Entry { __int64 NextInChain; ASString Key; ListenerArray *Value; };
        struct Table { unsigned __int64 EntryCount, SizeMask; Entry Entries[1]; };
        Table *pTable;
        struct ConstIterator {
            const ListenersHash *pHash;
            __int64 Index;
            ConstIterator(const ListenersHash *hash, __int64 index) : pHash(hash), Index(index) {}
            bool IsEnd() const { return !pHash || !pHash->pTable || Index > (__int64)pHash->pTable->SizeMask; }
            const Entry &operator*() const { return pHash->pTable->Entries[Index]; }
            void operator++() {
                const Table *table = pHash->pTable;
                if (Index <= (__int64)table->SizeMask) { ++Index; while ((unsigned __int64)Index <= table->SizeMask && table->Entries[Index].NextInChain == -2) ++Index; }
            }
        };
        struct Iterator : ConstIterator { Iterator(const ConstIterator &it) : ConstIterator(it) {} };
        ConstIterator Begin() const {
            if (!pTable) return ConstIterator(0,0);
            unsigned __int64 i=0;
            while (i <= pTable->SizeMask && pTable->Entries[i].NextInChain == -2) ++i;
            return ConstIterator(this,i);
        }
        void ForEachChild_GC(Collector *, ChildOp, const VM &, const EventDispatcher &, bool) const;
    };
protected:
    void OnRemoveEventListener(const ASString &, bool, unsigned __int64);
};
extern void Scaleform_ArrayBase_RemoveAt(EventDispatcher::ListenerArray *, unsigned __int64);

// src: PC_PDB_2019 0x1422219b0
void EventDispatcher::ListenersHash::ForEachChild_GC(Collector *prcc, ChildOp op, const VM &vm, const EventDispatcher &ed, bool useCapture) const {
    for (Iterator it = Begin(); !it.IsEnd(); ++it) {
        ListenerArray *listeners = (*it).Value;
        if (!listeners) continue;
        if (vm.InDestructor) {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size; ++i) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) AS3::ForEachChild_GC(prcc,v,op);
            }
        } else {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size;) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) {
                    AS3::ForEachChild_GC(prcc,v,op);
                    ++i;
                } else {
                    Scaleform_ArrayBase_RemoveAt(listeners,i);
                    const_cast<EventDispatcher &>(ed).OnRemoveEventListener((*it).Key,useCapture,--size);
                }
            }
        }
    }
}
} } } } }
}   // namespace f4m_1422219b0

// @f4 0x142221bf0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::ForEachChild_GC   as3_obj_events_mouseevent.cpp:352
namespace f4m_142221c00 {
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
template <int Stat> class RefCountCollector;
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);
class Object : public RefCountBaseGC<328> {
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
};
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
template <class T>
inline void ForEachChild_GC(RefCountCollector<328>* prcc, const SPtr<T>& v, GcOp op) {
    if (v.GetPtr())
        (*op)(prcc, const_cast<const RefCountBaseGC<328>**>(reinterpret_cast<RefCountBaseGC<328>* const*>(&v.pObject)));
}
class InteractiveObjectAS : public Object {};
namespace Instances { namespace fl_events {
class MouseEvent : public Object {
protected:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
public:
    uint8_t m_eventData[0x48 - sizeof(Object)];
    SPtr<InteractiveObjectAS> RelatedObj;   // 48
    SPtr<InteractiveObjectAS> Target;       // 50
    uint64_t unk58;
    uint64_t unk60;
    SPtr<InteractiveObjectAS> CurrentTarget;   // 68
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142221c00
void Instances::fl_events::MouseEvent::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
}
}   // namespace f4m_142221c00

// @f4 0x142221c50
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::ForEachChild_GC   as3_obj_events_stageorientationevent.cpp:103
namespace f4m_142221c60 {
// src: PC_PDB_2019 0x142221c60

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
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class StageOrientationEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;          // +0x48
                        const RefCountBaseGC<328>* m_pChild50;          // +0x50
                        char                       m_pad58[0x08];       // +0x58
                        Value                      BeforeOrientation;   // +0x60
                        Value                      AfterOrientation;    // +0x80
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (BeforeOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, BeforeOrientation, pfnForEach);

    if (AfterOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, AfterOrientation, pfnForEach);
}
}   // namespace f4m_142221c60

// @f4 0x142221cf0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ForEachChild_GC   as3_obj_events_touchevent.cpp:400
namespace f4m_142221d00 {
// src: PC_PDB_2019 0x142221d00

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

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;   // +0x48
                        const RefCountBaseGC<328>* m_pChild50;   // +0x50
                        char                       m_pad58[0x10]; // +0x58
                        const RefCountBaseGC<328>* m_pChild68;   // +0x68
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild48)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (m_pChild68)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild68);
}
}   // namespace f4m_142221d00

// @f4 0x142221e10
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::GetEventClass   as3_obj_events_applifecycleevent.cpp:112
namespace f4m_142221e20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x370];
    void* m370; // +0x370
};


void* fl_events_AppLifecycleEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m370;
}
}   // namespace f4m_142221e20

// @f4 0x142221e30
// Scaleform::GFx::AS3::Instances::fl_events::Event::GetEventClass   as3_obj_events_event.cpp:338
namespace f4m_142221e40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x308];
    void* m308; // +0x308
};


void* fl_events_Event_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m308;
}
}   // namespace f4m_142221e40

// @f4 0x142221e50
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::GetEventClass   as3_obj_events_focusevent.cpp:170
namespace f4m_142221e60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x338];
    void* m338; // +0x338
};


void* fl_events_FocusEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m338;
}
}   // namespace f4m_142221e60

// @f4 0x142221e70
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::GetEventClass   as3_obj_events_gestureevent.cpp:332
namespace f4m_142221e80 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_GestureEvent_GetEventClass();
};

int BGSActionData::fl_events_GestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142221e80

// @f4 0x142221e80
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::GetEventClass   as3_obj_events_ioerrorevent.cpp:99
namespace f4m_142221e90 {
struct NetStatusEventDispatcher_142221f10;
struct Object_142221f10;

extern char DAT_142ed38b0[];

struct Object2_142221e90 {
    const char* data;
    uint64_t length;
};

struct Object_142221e90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

struct Inner_142221e90 {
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

struct Target_142221e90 {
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
    void* unk1a0;
};
void AS3_VM_GetClass(NetStatusEventDispatcher_142221f10*,Object_142221f10*,void*);

void fl_events_IOErrorEvent_GetEventClass(Object_142221e90* object)
{
    Object2_142221e90 name;
    name.data = DAT_142ed38b0;
    name.length = 0x19;

    Inner_142221e90* inner = (Inner_142221e90*)object->unk28;
    Target_142221e90* target = (Target_142221e90*)inner->unk80;
    AS3_VM_GetClass((NetStatusEventDispatcher_142221f10*)target, (Object_142221f10*)&name, target->unk1a0);
}
}   // namespace f4m_142221e90

// @f4 0x142221ec0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::GetEventClass   as3_obj_events_keyboardevent.cpp:251
namespace f4m_142221ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x320];
    void* m320; // +0x320
};


void* fl_events_KeyboardEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m320;
}
}   // namespace f4m_142221ed0

// @f4 0x142221ee0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::GetEventClass   as3_obj_events_mouseevent.cpp:416
namespace f4m_142221ef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x310];
    void* m310; // +0x310
};


void* fl_events_MouseEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m310;
}
}   // namespace f4m_142221ef0

// @f4 0x142221f00
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::GetEventClass   as3_obj_events_netstatusevent.cpp:133
namespace f4m_142221f10 {
struct Object_142221f10 {
    const char* data;
    uint64_t length;
};

struct NetStatusEventTarget_142221f10 {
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

struct NetStatusEventOwner_142221f10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NetStatusEventTarget_142221f10* target;
};

struct NetStatusEventDispatcher_142221f10 {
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
    void* unk1a0;
};

void AS3_VM_GetClass(NetStatusEventDispatcher_142221f10* dispatcher, Object_142221f10* type, void* target);

void fl_events_NetStatusEvent_GetEventClass(NetStatusEventOwner_142221f10* owner)
{
    Object_142221f10 type;
    type.data = "flash.events.NetStatusEvent";
    type.length = 0x1b;

    NetStatusEventTarget_142221f10* target = owner->target;
    NetStatusEventDispatcher_142221f10* dispatcher = (NetStatusEventDispatcher_142221f10*)target->unk80;
    AS3_VM_GetClass(dispatcher, &type, dispatcher->unk1a0);
}
}   // namespace f4m_142221f10

// @f4 0x142221f40
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::GetEventClass   as3_obj_events_pressandtapgestureevent.cpp:204
namespace f4m_142221f50 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_PressAndTapGestureEvent_GetEventClass();
};

int BGSActionData::fl_events_PressAndTapGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142221f50

// @f4 0x142221f50
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::GetEventClass   as3_obj_events_progressevent.cpp:120
namespace f4m_142221f60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x360];
    void* m360; // +0x360
};


void* fl_events_ProgressEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m360;
}
}   // namespace f4m_142221f60

// @f4 0x142221f70
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::GetEventClass   as3_obj_events_stageorientationevent.cpp:132
namespace f4m_142221f80 {
struct FUN_142221f80_struct368
{
    uint8_t unknown000[0x368];
    uint64_t field368;
};

struct FUN_142221f80_struct80
{
    uint8_t unknown000[0x80];
    FUN_142221f80_struct368* field80;
};

struct FUN_142221f80_struct28
{
    uint8_t unknown000[0x28];
    FUN_142221f80_struct80* field28;
};

uint64_t fl_events_StageOrientationEvent_GetEventClass(FUN_142221f80_struct28* object)
{
    return object->field28->field80->field368;
}
}   // namespace f4m_142221f80

// @f4 0x142221f90
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::GetEventClass   as3_obj_events_statusevent.cpp:123
namespace f4m_142221fa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* fl_events_StatusEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace f4m_142221fa0

// @f4 0x142221fb0
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::GetEventClass   as3_obj_events_textevent.cpp:101
namespace f4m_142221fc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* fl_events_TextEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace f4m_142221fc0

// @f4 0x142221fd0
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::GetEventClass   as3_obj_events_timerevent.cpp:82
namespace f4m_142221fe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x358];
    void* m358; // +0x358
};


void* fl_events_TimerEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m358;
}
}   // namespace f4m_142221fe0

// @f4 0x142221ff0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::GetEventClass   as3_obj_events_touchevent.cpp:481
namespace f4m_142222000 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_TouchEvent_GetEventClass();
};

int BGSActionData::fl_events_TouchEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142222000

// @f4 0x142222000
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::GetEventClass   as3_obj_events_transformgestureevent.cpp:269
namespace f4m_142222010 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_events_TransformGestureEvent_GetEventClass();
};

int BGSActionData::fl_events_TransformGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace f4m_142222010

// @f4 0x142222010
// Scaleform::GFx::AS3::Instances::fl_events::Event::GetEventName   as3_obj_events_event.h:94
namespace f4m_142222020 {
const char* fl_events_Event_GetEventName()
{
    return "Event";
}
}   // namespace f4m_142222020

// @f4 0x142222020
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::GetEventName   as3_obj_events_netstatusevent.cpp:129
namespace f4m_142222030 {
const char* fl_events_NetStatusEvent_GetEventName()
{
    return "NetStatusEvent";
}
}   // namespace f4m_142222030

// @f4 0x142222030
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::GetEventName   as3_obj_events_timerevent.h:89
namespace f4m_142222040 {
const char* fl_events_TimerEvent_GetEventName()
{
    return "TimerEvent";
}
}   // namespace f4m_142222040

// @f4 0x142222060
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222070 {
struct Obj_142222070
{
    void* f;
    void* Scaleform_Pickable_GetPtr();
};

void* Obj_142222070::Scaleform_Pickable_GetPtr()
{
    return f;
}
}   // namespace f4m_142222070

// @f4 0x142222070
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222080 {
struct Obj_142222080
{
    void* f;
    void* Scaleform_Pickable_GetPtr_2();
};

void* Obj_142222080::Scaleform_Pickable_GetPtr_2()
{
    return f;
}
}   // namespace f4m_142222080

// @f4 0x142222080
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222090 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class Event;
}
}
}
}
}

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    T* GetPtr() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142222090
Scaleform::GFx::AS3::Instances::fl_events::Event*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::Event>::GetPtr() const
{
    return pV;
}
}   // namespace f4m_142222090

// @f4 0x142222090
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422220a0 {
struct Obj_1422220a0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_3();
};

void* Obj_1422220a0::Scaleform_Pickable_GetPtr_3()
{
    return f;
}
}   // namespace f4m_1422220a0

// @f4 0x1422220a0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::Event>::GetPtr   sf_refcount.h:339
namespace f4m_1422220b0 {
struct Obj_1422220b0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_4();
};

void* Obj_1422220b0::Scaleform_Pickable_GetPtr_4()
{
    return f;
}
}   // namespace f4m_1422220b0

// @f4 0x1422220b0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>::GetPtr   sf_refcount.h:339
namespace f4m_1422220c0 {
struct Obj_1422220c0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_5();
};

void* Obj_1422220c0::Scaleform_Pickable_GetPtr_5()
{
    return f;
}
}   // namespace f4m_1422220c0

// @f4 0x1422220c0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422220d0 {
struct Obj_1422220d0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_6();
};

void* Obj_1422220d0::Scaleform_Pickable_GetPtr_6()
{
    return f;
}
}   // namespace f4m_1422220d0

// @f4 0x1422220d0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422220e0 {
struct Obj_1422220e0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_7();
};

void* Obj_1422220e0::Scaleform_Pickable_GetPtr_7()
{
    return f;
}
}   // namespace f4m_1422220e0

// @f4 0x1422220e0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422220f0 {
struct Obj_1422220f0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_8();
};

void* Obj_1422220f0::Scaleform_Pickable_GetPtr_8()
{
    return f;
}
}   // namespace f4m_1422220f0

// @f4 0x1422220f0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222100 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class IMEEvent;

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx

template <typename T>
class Pickable
{
public:
    T* GetPtr() const;

private:
    T* pV;
};

} // namespace Scaleform

Scaleform::GFx::AS3::Instances::fl_events::IMEEvent*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>::GetPtr() const // src: PC_PDB_2019 0x142222100
{
    return pV;
}
}   // namespace f4m_142222100

// @f4 0x142222100
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222110 {
struct Obj_142222110
{
    void* f;
    void* Scaleform_Pickable_GetPtr_9();
};

void* Obj_142222110::Scaleform_Pickable_GetPtr_9()
{
    return f;
}
}   // namespace f4m_142222110

// @f4 0x142222110
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222120 {
// src: PC_PDB_2019 0x142222120

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class Event;

class KeyboardEvent
{
public:
    Event* pEvent;
    int EvtId;
    int KeyLocation;
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

template <typename T>
class Pickable
{
public:
    T* pV;

    T* GetPtr() const;
};

template <typename T>
T* Pickable<T>::GetPtr() const
{
    return pV;
}

} // namespace Scaleform

template class Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>;
}   // namespace f4m_142222120

// @f4 0x142222120
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222130 {
struct Obj_142222130
{
    void* f;
    void* Scaleform_Pickable_GetPtr_10();
};

void* Obj_142222130::Scaleform_Pickable_GetPtr_10()
{
    return f;
}
}   // namespace f4m_142222130

// @f4 0x142222130
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222140 {
struct Obj_142222140
{
    void* f;
    void* Scaleform_Pickable_GetPtr_11();
};

void* Obj_142222140::Scaleform_Pickable_GetPtr_11()
{
    return f;
}
}   // namespace f4m_142222140

// @f4 0x142222140
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222150 {
struct Obj_142222150
{
    void* f;
    void* Scaleform_Pickable_GetPtr_12();
};

void* Obj_142222150::Scaleform_Pickable_GetPtr_12()
{
    return f;
}
}   // namespace f4m_142222150

// @f4 0x142222150
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222160 {
struct Obj_142222160
{
    void* f;
    void* Scaleform_Pickable_GetPtr_13();
};

void* Obj_142222160::Scaleform_Pickable_GetPtr_13()
{
    return f;
}
}   // namespace f4m_142222160

// @f4 0x142222160
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222170 {
struct Obj_142222170
{
    void* f;
    void* Scaleform_Pickable_GetPtr_14();
};

void* Obj_142222170::Scaleform_Pickable_GetPtr_14()
{
    return f;
}
}   // namespace f4m_142222170

// @f4 0x142222170
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222180 {
struct Obj_142222180
{
    void* f;
    void* Scaleform_Pickable_GetPtr_15();
};

void* Obj_142222180::Scaleform_Pickable_GetPtr_15()
{
    return f;
}
}   // namespace f4m_142222180

// @f4 0x142222180
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>::GetPtr   sf_refcount.h:339
namespace f4m_142222190 {
struct Obj_142222190
{
    void* f;
    void* Scaleform_Pickable_GetPtr_16();
};

void* Obj_142222190::Scaleform_Pickable_GetPtr_16()
{
    return f;
}
}   // namespace f4m_142222190

// @f4 0x142222190
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422221a0 {
struct Obj_1422221a0
{
    void* f;
    void* Scaleform_Pickable_GetPtr_17();
};

void* Obj_1422221a0::Scaleform_Pickable_GetPtr_17()
{
    return f;
}
}   // namespace f4m_1422221a0

// @f4 0x1422221a0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422221b0 {
// src: PC_PDB_2019 0x1422221b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class AccelerometerEvent {
};

} // namespace fl_events
} // namespace Instances

template <class T>
class SPtr {
    T* pObject;

public:
    T* GetPtr() const;
};

template <class T>
T* SPtr<T>::GetPtr() const { return pObject; }

template class SPtr<Instances::fl_events::AccelerometerEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422221b0

// @f4 0x1422221b0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent>::GetPtr   sf_refcount.h:339
namespace f4m_1422221c0 {
__int64 Scaleform_Pickable_GetPtr_18(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1422221c0

// @f4 0x1422222c0
// Scaleform::GFx::AS3::Object::GetVMSafe   as3_traits.h:935
namespace f4m_1422222d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct SPtrTraits
{
    uint8_t unknown000[0x80];
    VM* vm;
};

class Object
{
public:
    uint8_t unknown000[0x28];
    SPtrTraits* pTraits;

    VM& AS3_Object_GetVMSafe() const;
};

}
}
}

Scaleform::GFx::AS3::VM& Scaleform::GFx::AS3::Object::AS3_Object_GetVMSafe() const
{
    return *((SPtrTraits*)((uintptr_t)pTraits & ~(uintptr_t)1))->vm;
}
}   // namespace f4m_1422222d0

// @f4 0x1422222d0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::HasButtonHandlers   as3_obj_events_eventdispatcher.cpp:378
namespace f4m_1422222e0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class EventDispatcherImpl
{
public:
    unsigned char m_unused_0000[0x12];      // +0x00
    unsigned char m_buttonHandlerCount;     // +0x12
    unsigned char m_buttonHandlerState;     // +0x13
};

class EventDispatcher
{
public:
    bool HasButtonHandlers() const;

    unsigned char m_base_0000[0x48];        // +0x00
    EventDispatcherImpl* pImpl;             // +0x48
};

// src: PC_PDB_2019 0x1422222e0
bool EventDispatcher::HasButtonHandlers() const
{
    if (pImpl)
        return pImpl->m_buttonHandlerCount > 0 || pImpl->m_buttonHandlerState > 0;
    return false;
}
}
}
}
}
}
}   // namespace f4m_1422222e0

// @f4 0x1422222f0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::HasEventHandler   as3_obj_events_eventdispatcher.cpp:981
namespace f4m_142222300 {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
public:
    size_t GetSize() const { return Size; }
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

template<class K, class V, class H> struct HashNode {
    struct NodeHashF {
        size_t operator()(const HashNode& node) const { return H()(node.First); }
    };
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return H()(key); }
    };
    K First;
    V Second;
    bool operator==(const K& key) const { return First == key; }
};
template<class N, class H> class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    N Value;
    size_t GetCachedHash(size_t mask) const { return H()(Value) & mask; }
};
template<class N, class H> class HashsetCachedNodeEntry;
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == key)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> T* GetAlt(const K& key) {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};
template<class T, class H, class A, class Alloc, class Entry> class HashSet : public HashSetBase<T, H, A, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K,V,H>,
         class Entry = HashsetCachedNodeEntry<Node, typename Node::NodeHashF>,
         class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash {
    Set Nodes;
public:
    V* Get(const K& key) {
        Node* node = Nodes.GetAlt(key);
        return node ? &node->Second : 0;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
    ASStringNode* pNode;
public:
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};
struct ASStringHashFunctor {
    size_t operator()(const ASString& string) const { return string.GetHashFlags(); }
};
namespace AS3 {
class VM;
class Traits;
class WeakProxy;
class GASRefCountBase;
struct ThunkInfo;
class Value {
    unsigned Flags;
    WeakProxy* pWeakProxy;
    union { GASRefCountBase* object; const ThunkInfo* thunk; unsigned index; } first;
    union { GASRefCountBase* receiver; const Traits* traits; } second;
};
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
protected:
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    struct DynAttrsKey {
        struct HashFunctor;
        unsigned Attributes;
        ASString Name;
    };
    struct UserDataHolder;
    SPtr<Traits> pTraits;
    Hash<DynAttrsKey, Value, DynAttrsKey::HashFunctor, AllocatorLH<DynAttrsKey, 2> > DynAttrs;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    struct Listener;
    typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerArray;
    typedef HashNode<ASString, ListenerArray*, ASStringHashFunctor> ListenerNode;
    struct ListenersHash : Hash<ASString, ListenerArray*, ASStringHashFunctor,
                                AllocatorLH<ASString, 324>, ListenerNode,
                                HashsetNodeEntry<ListenerNode, ListenerNode::NodeHashF> > {};
    struct EventDispatcherImpl {
        ListenersHash CaptureListeners, BubbleListeners;
    };
    VM& Vm;
    AutoPtr<EventDispatcherImpl> pImpl;
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
};

// src: PC_PDB_2019 0x142222300
bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
{
    if (pImpl.pObject) {
        ListenersHash& listeners = useCapture ? pImpl.pObject->CaptureListeners : pImpl.pObject->BubbleListeners;
        ListenerArray** found = listeners.Get(type);
        if (found && *found && (*found)->GetSize() > 0)
            return true;
    }
    return false;
}
}}}}}
}   // namespace f4m_142222300

// @f4 0x1422231d0
// Scaleform::GFx::AS3::Instances::fl_events::Event::IsPropagationStopped   as3_obj_events_event.h:98
namespace f4m_1422231e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    bool fl_events_Event_IsPropagationStopped() const;

    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

bool Scaleform::GFx::AS3::Instances::fl_events::Event::fl_events_Event_IsPropagationStopped() const
{
    return (flags & 8) != 0 || (flags & 0x10) != 0;
}
}   // namespace f4m_1422231e0

// @f4 0x1422231f0
// Scaleform::KeyModifiers::IsSpecialKeyPressed   sf_keycodes.h:204
namespace f4m_142223200 {
// src: PC_PDB_2019 0x142223200

namespace Scaleform
{

class KeyModifiers
{
public:
    bool IsSpecialKeyPressed() const;

private:
    unsigned char States;   // 0x00
};

bool KeyModifiers::IsSpecialKeyPressed() const
{
    return (States & 7) != 0;
}

}   // namespace Scaleform
}   // namespace f4m_142223200

// @f4 0x142223200
// Scaleform::GFx::AS3::Traits::IsUserDefined   as3_traits.h:417
namespace f4m_142223210 {
// src: PC_PDB_2019 0x142223210
//
// Reports whether the class traits were user defined.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Traits {
            public:
                unsigned char pad_0000[0x70];
                unsigned __int64 Flags;   // +0x70

                bool IsUserDefined() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::Traits::IsUserDefined() const
{
    return ((Flags >> 4) & 1) != 0;
}
}   // namespace f4m_142223210

// @f4 0x142223210
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent::MakeInstance   as3_obj_events_accelerometerevent.h:191
namespace f4m_142223220 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed09f0[];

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
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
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
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed09f0;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> MakeInstance(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::MakeInstance(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223220

// @f4 0x1422232c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AppLifecycleEvent::MakeInstance   as3_obj_events_applifecycleevent.h:146
namespace f4m_1422232d0 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_AppLifecycleEvent_ctor_4(void *parent, void *key);

void **fl_events_AppLifecycleEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_AppLifecycleEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422232d0

// @f4 0x142223310
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent::MakeInstance   as3_obj_events_asyncerrorevent.h:131
namespace f4m_142223320 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142ed14d0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_events_TextEvent_ctor(Object2*, void*);

void* fl_events_AsyncErrorEvent_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_events_TextEvent_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed14d0;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142223320

// @f4 0x142223390
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent::MakeInstance   as3_obj_events_errorevent.h:147
namespace f4m_1422233a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed1260[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_events_TextEvent_ctor(Object2*, void*);

void* fl_events_ErrorEvent_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_events_TextEvent_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed1260;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422233a0

// @f4 0x142223400
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::MakeInstance   as3_obj_events_event.h:247
namespace f4m_142223410 {
extern "C" const void* const DAT_142ed0780[];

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

namespace Instances { namespace fl_events { class Event; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object
{
public:
    static Pickable<Instances::fl_events::Event> MakeInstance(Event& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142ed0780;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field40 = &mgr->Builtin;
        field48 = 0;
        field50 = 0;
        ((unsigned char*)this)[0x5c] &= 0xc0;
        (&field58)[0] = 2;
    }

private:
    ASStringNodeHolder field40;
    __int64 field48;
    __int64 field50;
    int field58;
    unsigned char field5c;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142223410
Pickable<Instances::fl_events::Event> Event::MakeInstance(Event& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::Event>(
        storage ? new (storage) Instances::fl_events::Event(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223410

// @f4 0x1422234a0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::MakeInstance   as3_obj_events_eventdispatcher.h:320
namespace f4m_1422234b0 {
typedef uint64_t code_t(...);


extern uint64_t PTR_FUN_142ed0c60;
uint64_t AS3_Traits_Alloc(int64_t a1);
uint64_t * fl_Object_ctor_3(uint64_t *a1, uint64_t);

uint64_t * fl_events_EventDispatcher_MakeInstance(uint64_t * __restrict a1,int64_t a2)
{
  uint64_t *pu1;
  
  pu1 = (uint64_t *)AS3_Traits_Alloc(a2);
  if (pu1 != (uint64_t *)0x0) {
    fl_Object_ctor_3(pu1,a2);
    *a1 = (uint64_t)(pu1);
    *pu1 = (uint64_t)(&PTR_FUN_142ed0c60);
    *(8 + pu1) = *(uint64_t *)(a2 + 0x80);
    pu1[9] = 0;
    *(uint8_t *)(pu1 + 10) = 1;
    return a1;
  }
  *a1 = 0;
  return a1;
}
}   // namespace f4m_1422234b0

// @f4 0x142223530
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::MakeInstance   as3_obj_events_focusevent.h:216
namespace f4m_142223540 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_FocusEvent_ctor_4(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* fl_events_FocusEvent_MakeInstance(ResultHolder* output, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
    {
        output->unknown000 = fl_events_FocusEvent_ctor_4(found, source);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace f4m_142223540

// @f4 0x142223580
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::MakeInstance   as3_obj_events_geolocationevent.h:249
namespace f4m_142223590 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed3610[];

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
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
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
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class GeolocationEvent : public Event
{
public:
    __forceinline explicit GeolocationEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed3610;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class GeolocationEvent : public Event
{
public:
    static Pickable<Instances::fl_events::GeolocationEvent> MakeInstance(GeolocationEvent& t);
};

// src: PC_PDB_2019 0x142223590
Pickable<Instances::fl_events::GeolocationEvent> GeolocationEvent::MakeInstance(GeolocationEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::GeolocationEvent>(
        storage ? new (storage) Instances::fl_events::GeolocationEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223590

// @f4 0x142223630
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::MakeInstance   as3_obj_events_gestureevent.h:290
namespace f4m_142223640 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_GestureEvent_ctor_4(void *parent, void *key);

void **fl_events_GestureEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_GestureEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223640

// @f4 0x142223680
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent::MakeInstance   as3_obj_events_imeevent.h:131
namespace f4m_142223690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ed3dd0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_events_TextEvent_ctor(Object2*, void*);

void* fl_events_IMEEvent_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_events_TextEvent_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ed3dd0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142223690

// @f4 0x1422236f0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent::MakeInstance   as3_obj_events_ioerrorevent.h:149
namespace f4m_142223700 {
extern "C" const void* const DAT_142ed2ec0[];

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
    unsigned long RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[65];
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
class TextEvent : public Event {};
class ErrorEvent : public TextEvent {};
}
}

namespace Instances
{
namespace fl_events
{
class TextEvent
{
public:
protected:
    __declspec(nothrow) explicit TextEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char rest[0x38];
};

class ErrorEvent : public TextEvent
{
public:
protected:
    __declspec(nothrow) explicit ErrorEvent(InstanceTraits::Traits& traits) : TextEvent(traits) {}

    int errorID;
};

class IOErrorEvent : public ErrorEvent
{
public:
    explicit IOErrorEvent(InstanceTraits::Traits& traits) : ErrorEvent(traits)
    {
        ((const void**)this)[0] = DAT_142ed2ec0;
        Text = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString Text;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class IOErrorEvent : public ErrorEvent
{
public:
    static Pickable<Instances::fl_events::IOErrorEvent> MakeInstance(IOErrorEvent& t);
};

// src: PC_PDB_2019 0x142223700
Pickable<Instances::fl_events::IOErrorEvent> IOErrorEvent::MakeInstance(IOErrorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::IOErrorEvent>(
        storage ? new (storage) Instances::fl_events::IOErrorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223700

// @f4 0x142223780
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::MakeInstance   as3_obj_events_keyboardevent.h:262
namespace f4m_142223790 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_KeyboardEvent_ctor_4(void *parent, void *key);

void **fl_events_KeyboardEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_KeyboardEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223790

// @f4 0x1422237d0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::MakeInstance   as3_obj_events_mouseevent.h:338
namespace f4m_1422237e0 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_MouseEvent_ctor_4(void *parent, void *key);

void **fl_events_MouseEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_MouseEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422237e0

// @f4 0x142223820
// Scaleform::GFx::AS3::InstanceTraits::fl_events::NetStatusEvent::MakeInstance   as3_obj_events_netstatusevent.h:154
namespace f4m_142223830 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_NetStatusEvent_ctor_4(void *parent, void *key);

void **fl_events_NetStatusEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_NetStatusEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223830

// @f4 0x142223870
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::MakeInstance   as3_obj_events_pressandtapgestureevent.h:185
namespace f4m_142223880 {
extern "C" const void* const DAT_142ed2500[];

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
namespace fl_events
{
class Event : public fl::Object {};
class GestureEvent : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class GestureEvent
{
public:
protected:
    __declspec(nothrow) explicit GestureEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x88];
};

class PressAndTapGestureEvent : public GestureEvent
{
public:
    explicit PressAndTapGestureEvent(InstanceTraits::Traits& traits) : GestureEvent(traits)
    {
        ((const void**)this)[0] = DAT_142ed2500;
        field98 = 0;
        field90 = 0;
        fieldA8 = 0;
        fieldA0 = 0;
        fieldB0 = 0;
    }

private:
    __int64 field90;
    __int64 field98;
    __int64 fieldA0;
    __int64 fieldA8;
    short fieldB0;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class PressAndTapGestureEvent : public GestureEvent
{
public:
    static Pickable<Instances::fl_events::PressAndTapGestureEvent> MakeInstance(PressAndTapGestureEvent& t);
};

// src: PC_PDB_2019 0x142223880
Pickable<Instances::fl_events::PressAndTapGestureEvent> PressAndTapGestureEvent::MakeInstance(PressAndTapGestureEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::PressAndTapGestureEvent>(
        storage ? new (storage) Instances::fl_events::PressAndTapGestureEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223880

// @f4 0x142223900
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent::MakeInstance   as3_obj_events_progressevent.h:170
namespace f4m_142223910 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_ProgressEvent_ctor_4(void *parent, void *key);

void **fl_events_ProgressEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_ProgressEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223910

// @f4 0x142223950
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent::MakeInstance   as3_obj_events_stageorientationevent.h:153
namespace f4m_142223960 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_StageOrientationEvent_ctor_4(void *parent, void *key);

void **fl_events_StageOrientationEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_StageOrientationEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223960

// @f4 0x1422239a0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent::MakeInstance   as3_obj_events_statusevent.h:172
namespace f4m_1422239b0 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_StatusEvent_ctor_4(void *parent, void *key);

void **fl_events_StatusEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_StatusEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1422239b0

// @f4 0x1422239f0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent::MakeInstance   as3_obj_events_textevent.h:152
namespace f4m_142223a00 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_TextEvent_ctor(void *parent, void *key);

void **fl_events_TextEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_TextEvent_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223a00

// @f4 0x142223a40
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent::MakeInstance   as3_obj_events_timerevent.h:139
namespace f4m_142223a50 {
extern "C" const void* const DAT_142ed0780[];
extern "C" const void* const DAT_142ed4400[];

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
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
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
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ed0780;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = DAT_142ed4400;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> fl_events_TimerEvent_MakeInstance(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::fl_events_TimerEvent_MakeInstance(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142223a50

// @f4 0x142223af0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::MakeInstance   as3_obj_events_touchevent.h:373
namespace f4m_142223b00 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_TouchEvent_ctor_4(void *parent, void *key);

void **fl_events_TouchEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_TouchEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223b00

// @f4 0x142223b40
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::MakeInstance   as3_obj_events_transformgestureevent.h:212
namespace f4m_142223b50 {
void *AS3_Traits_Alloc(void *key);
void *fl_events_TransformGestureEvent_ctor_4(void *parent, void *key);

void **fl_events_TransformGestureEvent_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_events_TransformGestureEvent_ctor_4(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_142223b50

// @f4 0x142223b90
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AccelerometerEvent::MakeObject   as3_obj_events_accelerometerevent.cpp:205
namespace f4m_142223ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed09f0[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_events_AccelerometerEvent_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed09f0;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    AS3_Value_Pick(apArg2, value3);
}
}   // namespace f4m_142223ba0

// @f4 0x142223c30
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AppLifecycleEvent::MakeObject   as3_obj_events_applifecycleevent.cpp:152
namespace f4m_142223c40 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_AppLifecycleEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_AppLifecycleEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_AppLifecycleEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142223c40

// @f4 0x142223c70
// Scaleform::GFx::AS3::InstanceTraits::fl_events::AsyncErrorEvent::MakeObject   as3_obj_events_asyncerrorevent.cpp:79
namespace f4m_142223c80 {
extern uint8_t DAT_142ed14d0;

struct Object_142223c80
{
    void* unk00;             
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
};
void* AS3_Traits_Alloc(void*);
void* fl_events_TextEvent_ctor(void*, void*);
void AS3_Value_Pick(void*, void*);

void fl_events_AsyncErrorEvent_MakeObject(void* unused, void* container, void* type)
{
    Object_142223c80* object = reinterpret_cast<Object_142223c80*>(AS3_Traits_Alloc(type));
    if (object != 0)
    {
        fl_events_TextEvent_ctor(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142ed14d0;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(container, object);
}
}   // namespace f4m_142223c80

// @f4 0x142223cd0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ErrorEvent::MakeObject   as3_obj_events_errorevent.cpp:136
namespace f4m_142223ce0 {
extern unsigned char DAT_142ed1260[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_TextEvent_ctor(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_events_ErrorEvent_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_TextEvent_ctor(created, source);
        created->unknown000 = DAT_142ed1260;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_142223ce0

// @f4 0x142223d30
// Scaleform::GFx::AS3::InstanceTraits::fl_events::Event::MakeObject   as3_obj_events_event.cpp:391
namespace f4m_142223d40 {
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
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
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

extern unsigned char DAT_142ed0780[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_events_Event_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value6;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ed0780;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        (&result->m40)[0] = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m48 = 0;
        result->m50 = 0;
        (&result->m5c)[0] &= -0x40;
        result->m58 = 2;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    AS3_Value_Pick(apArg2, value6);
}
}   // namespace f4m_142223d40

// @f4 0x142223dd0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher::MakeObject   as3_obj_events_eventdispatcher.cpp:1176
namespace f4m_142223de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char DAT_142ed0c60[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_events_EventDispatcher_MakeObject(void* apArg1, void* apArg2, Object2* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value5;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ed0c60;
        result->m40 = apArg3->m80;
        (&result->m48)[0] = 0;
        result->m50 = 1;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    AS3_Value_Pick(apArg2, value5);
}
}   // namespace f4m_142223de0

// @f4 0x142223e40
// Scaleform::GFx::AS3::InstanceTraits::fl_events::FocusEvent::MakeObject   as3_obj_events_focusevent.cpp:252
namespace f4m_142223e50 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_FocusEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_FocusEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_FocusEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142223e50

// @f4 0x142223e80
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GeolocationEvent::MakeObject   as3_obj_events_geolocationevent.cpp:300
namespace f4m_142223e90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed3610[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_events_GeolocationEvent_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed3610;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    AS3_Value_Pick(apArg2, value3);
}
}   // namespace f4m_142223e90

// @f4 0x142223f20
// Scaleform::GFx::AS3::InstanceTraits::fl_events::GestureEvent::MakeObject   as3_obj_events_gestureevent.cpp:445
namespace f4m_142223f30 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_GestureEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_GestureEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_GestureEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142223f30

// @f4 0x142223f60
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IMEEvent::MakeObject   as3_obj_events_imeevent.cpp:96
namespace f4m_142223f70 {
extern unsigned char DAT_142ed3dd0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_TextEvent_ctor(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_events_IMEEvent_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_TextEvent_ctor(created, source);
        created->unknown000 = DAT_142ed3dd0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_142223f70

// @f4 0x142223fc0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::IOErrorEvent::MakeObject   as3_obj_events_ioerrorevent.cpp:152
namespace f4m_142223fd0 {
// src: PC_PDB_2019 0x142223fd0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ed2ec0[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_events_TextEvent_ctor(uint8_t*, uint8_t*);

void fl_events_IOErrorEvent_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_events_TextEvent_ctor(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ed2ec0;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)(r0 + 0x70) = t4;
        *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) + 1);
        v0 = r0;
        v1 = (uint8_t*)t3;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v0);
}
}   // namespace f4m_142223fd0

// @f4 0x142224040
// Scaleform::GFx::AS3::InstanceTraits::fl_events::KeyboardEvent::MakeObject   as3_obj_events_keyboardevent.cpp:325
namespace f4m_142224050 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_KeyboardEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_KeyboardEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_KeyboardEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142224050

// @f4 0x142224080
// Scaleform::GFx::AS3::InstanceTraits::fl_events::MouseEvent::MakeObject   as3_obj_events_mouseevent.cpp:528
namespace f4m_142224090 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_MouseEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_MouseEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_MouseEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142224090

// @f4 0x1422240c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::NetStatusEvent::MakeObject   as3_obj_events_netstatusevent.cpp:169
namespace f4m_1422240d0 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_NetStatusEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_NetStatusEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_NetStatusEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1422240d0

// @f4 0x142224100
// Scaleform::GFx::AS3::InstanceTraits::fl_events::PressAndTapGestureEvent::MakeObject   as3_obj_events_pressandtapgestureevent.cpp:286
namespace f4m_142224110 {
extern uint8_t DAT_142ed2500;

void* AS3_Traits_Alloc(void* arg);
void* fl_events_GestureEvent_ctor_4(void*,void*);
void AS3_Value_Pick(void* target, void* object);

void fl_events_PressAndTapGestureEvent_MakeObject(void* target, void* arg1, void* arg2)
{
    void* object = AS3_Traits_Alloc(arg2);
    if (object != 0)
    {
        fl_events_GestureEvent_ctor_4(object, arg2);
        *(void**)object = &DAT_142ed2500;
        *(void**)((char*)object + 0x98) = 0;
        *(void**)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0xa8) = 0;
        *(void**)((char*)object + 0xa0) = 0;
        *(uint16_t*)((char*)object + 0xb0) = 0;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(arg1, object);
}
}   // namespace f4m_142224110

// @f4 0x142224180
// Scaleform::GFx::AS3::InstanceTraits::fl_events::ProgressEvent::MakeObject   as3_obj_events_progressevent.cpp:167
namespace f4m_142224190 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_ProgressEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_ProgressEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_ProgressEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142224190

// @f4 0x1422241c0
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StageOrientationEvent::MakeObject   as3_obj_events_stageorientationevent.cpp:175
namespace f4m_1422241d0 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_StageOrientationEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_StageOrientationEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_StageOrientationEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1422241d0

// @f4 0x142224200
// Scaleform::GFx::AS3::InstanceTraits::fl_events::StatusEvent::MakeObject   as3_obj_events_statusevent.cpp:188
namespace f4m_142224210 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_StatusEvent_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_StatusEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_StatusEvent_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142224210

// @f4 0x142224240
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TextEvent::MakeObject   as3_obj_events_textevent.cpp:151
namespace f4m_142224250 {
void* AS3_Traits_Alloc(void* object);
void* fl_events_TextEvent_ctor(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_events_TextEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_events_TextEvent_ctor(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142224250

// @f4 0x142224280
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TimerEvent::MakeObject   as3_obj_events_timerevent.cpp:114
namespace f4m_142224290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed4400[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_events_TimerEvent_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed4400;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    AS3_Value_Pick(apArg2, value3);
}
}   // namespace f4m_142224290

// @f4 0x1422243a0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveActivateHandler   as3_obj_events_eventdispatcher.cpp:966
namespace f4m_1422243b0 {
struct Owner_1422243b0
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
    void* unk48;
};

struct Target_1422243b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool fl_events_EventDispatcher_MayHaveActivateHandler(Owner_1422243b0* owner)
{
    Target_1422243b0* target = (Target_1422243b0*)owner->unk48;
    if (target != 0)
        return (target->flags >> 1) & 1;
    return false;
}
}   // namespace f4m_1422243b0

// @f4 0x1422243c0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveDeactivateHandler   as3_obj_events_eventdispatcher.cpp:971
namespace f4m_1422243d0 {
struct Owner_1422243d0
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
    void* unk48;
};

struct Target_1422243d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool fl_events_EventDispatcher_MayHaveDeactivateHandler(Owner_1422243d0* owner)
{
    Target_1422243d0* target = (Target_1422243d0*)owner->unk48;
    if (target != 0)
        return ((target->flags >> 2) & 1) != 0;
    return false;
}
}   // namespace f4m_1422243d0

// @f4 0x1422243e0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveEnterFrameHandler   as3_obj_events_eventdispatcher.cpp:953
namespace f4m_1422243f0 {
// src: PC_PDB_2019 0x1422243f0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    // An event dispatcher; the implementation behind pImpl keeps its flags at 0x10.
                    class EventDispatcher
                    {
                    public:
                        bool MayHaveEnterFrameHandler() const;

                    private:
                        struct EventDispatcherImpl
                        {
                            uint8_t m_reserved[0x10];
                            unsigned short Flags;
                        };

                        uint8_t m_reserved[0x48];
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422243f0
                    bool EventDispatcher::MayHaveEnterFrameHandler() const
                    {
                        return pImpl ? (pImpl->Flags & 1) != 0 : false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422243f0

// @f4 0x142224400
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveExitFrameHandler   as3_obj_events_eventdispatcher.cpp:961
namespace f4m_142224410 {
struct Object_142224410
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
    void* child;   
};

struct Child_142224410
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool fl_events_EventDispatcher_MayHaveExitFrameHandler(Object_142224410* object)
{
    Child_142224410* child = (Child_142224410*)object->child;
    if (child != 0)
        return ((child->flags >> 6) & 1) != 0;
    return false;
}
}   // namespace f4m_142224410

// @f4 0x142224420
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveFrameConstructedHandler   as3_obj_events_eventdispatcher.cpp:957
namespace f4m_142224430 {
struct ExtraData_142224430
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;     
};

struct Object_142224430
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
    ExtraData_142224430* extra;   
};

uint32_t fl_events_EventDispatcher_MayHaveFrameConstructedHandler(Object_142224430* object)
{
    ExtraData_142224430* extra = object->extra;
    if (extra != 0)
        return (extra->flags >> 5) & 1;
    return 0;
}
}   // namespace f4m_142224430

// @f4 0x142224440
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::MayHaveRenderHandler   as3_obj_events_eventdispatcher.cpp:976
namespace f4m_142224450 {
struct DataHolder_142224450
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;     
};

struct Owner_142224450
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
    DataHolder_142224450* holder;   
};

bool fl_events_EventDispatcher_MayHaveRenderHandler(Owner_142224450* owner)
{
    DataHolder_142224450* holder = owner->holder;
    if (holder != 0)
        return ((holder->flags >> 3) & 1) != 0;
    return false;
}
}   // namespace f4m_142224450

// @f4 0x142224670
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::OnRemoveEventListener   as3_obj_events_eventdispatcher.cpp:1021
namespace f4m_142224680 {
// src: PC_PDB_2019 0x142224680

namespace Scaleform {
namespace GFx {

class DisplayObject;

class ASString {
public:
    const void* pNode;
};

namespace EventId {
enum IdCode {
    Id_Dummy = 0
};
}

namespace AS3 {

class EventChains {
public:
    void RemoveFromChain(EventId::IdCode id, GFx::DisplayObject* obj);
};

namespace Instances {
namespace fl_events {

struct ChainHolder142224680 {
    char f00[0x10];
    char* f10;              // 0x10
    char f18[0x138];
    EventChains chains;     // 0x150
    char f151[0xef];
    const void* s240;       // 0x240
    char f248[0x20];
    const void* s268;       // 0x268
    const void* s270;       // 0x270
    const void* s278;       // 0x278
    const void* s280;       // 0x280
    char f288[0x38];
    const void* s2c0;       // 0x2c0
    char f2c8[0x10];
    const void* s2d8;       // 0x2d8
    const void* s2e0;       // 0x2e0
    const void* s2e8;       // 0x2e8
    char f2f0[0x08];
    const void* s2f8;       // 0x2f8
    const void* s300;       // 0x300
    const void* s308;       // 0x308
    char f310[0x08];
    const void* s318;       // 0x318
    const void* s320;       // 0x320
};

struct VM142224680 {
    char f00[0x2d0];
    ChainHolder142224680* holder; // 0x2d0
};

struct Traits142224680 {
    char f00[0x70];
    unsigned char f70_low : 5; // 0x70
    unsigned char f70_b5 : 1;
    char f71[0x07];
    unsigned int f78;       // 0x78
    char f7c[0x04];
    VM142224680* vm;        // 0x80
};

struct Counter142224680 {
    char f00[0x12];
    unsigned char c12;      // 0x12
    unsigned char c13;      // 0x13
};

class EventDispatcher {
public:
    char f00[0x28];
    unsigned long long traitsRaw; // 0x28
    char f30[0x18];
    Counter142224680* counter;    // 0x48
    char f50[0x10];
    GFx::DisplayObject* dispObj;  // 0x60

protected:
    void OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener);
};

void EventDispatcher::OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener) {
    Traits142224680* tr = (Traits142224680*)(traitsRaw & ~1ULL);
    VM142224680* vm = tr->vm;
    ChainHolder142224680* h = vm->holder;
    if (!h) {
        return;
    }
    const void* s = type.pNode;
    int id;
    if (s == h->s270) {
        *(unsigned int*)(h->f10 + 0x2f80) |= 0x80000u;
        id = 2;
    } else if (s == h->s278) {
        id = 0x1000015;
    } else if (s == h->s280) {
        id = 0x1000016;
    } else if (s == h->s240) {
        id = 0x1000011;
    } else if (s == h->s268) {
        id = 0x1000012;
    } else if (s == h->s2c0) {
        id = 0x1000013;
    } else {
        if (h->s2e8 == s || h->s308 == s || h->s2d8 == s || h->s2e0 == s ||
            h->s300 == s || h->s2f8 == s || h->s320 == s || h->s318 == s) {
            if (useCapture) {
                if (counter->c12 < 0xff) {
                    --counter->c12;
                }
            } else {
                if (counter->c13 < 0xff) {
                    --counter->c13;
                }
            }
        }
        return;
    }

    if (listener != 0) {
        return;
    }
    Traits142224680* trRaw = (Traits142224680*)traitsRaw;
    switch (trRaw->f78) {
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        if (((unsigned char)~((unsigned char)(((const unsigned char*)trRaw)[0x70] >> 5))) & 1) {
            vm->holder->chains.RemoveFromChain((EventId::IdCode)id, dispObj);
        }
        break;
    default:
        break;
    }
}

}
}
}
}
}
}   // namespace f4m_142224680

// @f4 0x1422247c0
// Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,32,2>::PushBack   sf_arraystaticbuff.h:130
namespace f4m_1422247d0 {
// src: PC_PDB_2019 0x1422247d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
    {
    public:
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
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer and from another pointer,
            // the destructor, operator=, AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other);

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base): the ActionScript display object
                    class DisplayObject : public GASRefCountBase
                    {
                    };
                }
            }
        }
    }

    // the library's ConstructArray helper (the SDK's name), reduced to the one form this function uses
    template <class T>
    inline void ConstructArray(T* pdata, size_t count, const T& val)
    {
        for (size_t i = 0; i < count; ++i)
            new (pdata + i) T(val);
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack); the inline buffer holds 32 elements
    template <class T, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef T ValueType;

        void PushBack(const T& val);

    private:
        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        ValueType Static[Count];
        ValueType* Data;
    };

    // written after the Scaleform GFx 4.3 source: appends to the fixed buffer while it has room; when it is full the
    // storage moves to the heap at twice the size (the references are moved by a block copy and the rest filled with null
    // pointers), and a full heap array doubles through a realloc; then the value is stored at the end
    template <>
    void ArrayStaticBuff<GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2>::PushBack(const GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>& val)
    {
        const int Count = 32;
        typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject> T;

        if (Size < Count)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == Count)
        {
            Reserved *= 2;
            Data = static_cast<T*>(pHeap ? pHeap->Alloc(Reserved * sizeof(T), 0) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
            memcpy(Data, Static, sizeof(Static));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        else if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = static_cast<T*>(Memory::Realloc(Data, Reserved * sizeof(T)));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        Data[Size++] = val;
    }

}
}   // namespace f4m_1422247d0

// @f4 0x142224b60
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listen   sf_array.h:578
namespace f4m_142224b70 {
struct Object_142224f10;

struct Value_142224b70 {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Element_142224b70 {
    uint64_t unk00;
    Value_142224b70 value;
};

struct Container_142224b70 {
    Element_142224b70* data;   
    uint64_t size;             
};
void Scaleform_ArrayDataBase_ResizeNoConstruct(Object_142224f10*, Object_142224f10*, uint64_t);
void AS3_Value_ReleaseWeakRef(Value_142224b70* value);
void AS3_Value_ReleaseInternal(Value_142224b70* value);
void memmove_f(void* dest, const void* src, uint64_t size);

void Scaleform_ArrayBase_RemoveAt(Container_142224b70* container, uint64_t index)
{
    if (container->size == 1) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(reinterpret_cast<Object_142224f10*>(container), reinterpret_cast<Object_142224f10*>(container), 0);
        return;
    }

    Value_142224b70* value = &container->data[index].value;
    int32_t bits = value->bits;
    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }

    uint64_t remaining = container->size - index - 1;
    memmove_f(&container->data[index], &container->data[index + 1], remaining * sizeof(Element_142224b70));
    --container->size;
}
}   // namespace f4m_142224b70

// @f4 0x142224c10
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::RemoveListenersForMovieDef   as3_obj_events_eventdispatcher.cpp:1094
namespace f4m_142224c20 {
// src: PC_PDB_2019 0x142224c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, comparison)
    template <class Item>
    class Ptr
    {
    public:
        bool operator==(const Item* other) const { return pObject == other; }

        Item* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Item, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Item& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Item, AllocatorLH<Item, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (members)
    template <class Key, class Mapped>
    struct HashNode
    {
        Key First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class Item>
    struct HashsetNodeEntry
    {
        __int64 NextInChain;
        Item Value;

        bool IsEmpty() const { return NextInChain == -2; }   // an empty slot's chain mark
    };

    // src: PDB 1.10.155 (member, table layout, iterators, E)
    template <class Item, class Slot>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}

            Item& operator*() const { return const_cast<HashSetBase*>(this->pHash)->E(this->Index).Value; }
            Item* operator->() const { return &(operator*()); }
        };

        Slot& E(unsigned __int64 index) const { return ((Slot*)(pTable + 1))[index]; }

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member, iterator types, Begin, End)
    template <class Key, class Mapped>
    class Hash
    {
    public:
        typedef HashSetBase<HashNode<Key, Mapped>, HashsetNodeEntry<HashNode<Key, Mapped> > > NodeSet;
        typedef typename NodeSet::Iterator Iterator;

        Iterator Begin() { return mHash.Begin(); }
        Iterator End() { return mHash.End(); }

        NodeSet mHash;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member)
        class ASString
        {
        public:
            struct ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base; the hash's template chain is written as one level)
        template <class Mapped>
        class ASStringHash : public Hash<ASString, Mapped>
        {
        };

        namespace AS3
        {
            class VM;
            class VMAbcFile;
            class Traits;

            namespace Abc
            {
                // src: PDB 1.10.155 (size; its members are not used here)
                class File
                {
                public:
                    uint8_t unknown000[0x170];
                };
            }

            namespace ASVM
            {
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (slots 0-7, member, GetVM)
            class Traits
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Traits();
                virtual void Finalize_GC();
                virtual bool IsGlobal() const;
                virtual void GetName() const;
                virtual void GetQualifiedName() const;
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, dereference)
            template <class Item>
            class SPtr
            {
            public:
                Item& operator*() const { return *pObject; }

                Item* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (members, kinds, helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kVTableInd = 7,
                    kVTableIndClosure = 17
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    uint8_t unknown000[0x8];
                    V2U _2;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsValidWeakRef() const;
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }
                Object* GetClosure() const { return value.VS._2.VObj; }

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (GetValueTraits)
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& value) const;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, nested types, RemoveListenersForMovieDef)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener
                        {
                            unsigned int Priority;
                            Value mFunction;
                        };

                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerList;

                        struct ListenersHash : public ASStringHash<ListenerList*>
                        {
                        };

                    protected:
                        void RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash);
                    };

                    void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash)
                    {
                        for (ListenersHash::Iterator pos = hash.Begin(); pos != hash.End(); ++pos)
                        {
                            ListenerList* listeners = pos->Second;
                            for (unsigned __int64 index = 0; index < listeners->GetSize();)
                            {
                                Listener& entry = (*listeners)[index];
                                VMAbcFile* file = 0;

                                if (entry.mFunction.IsValidWeakRef())
                                {
                                    // a method slot names its traits directly; a closure through its object
                                    switch (entry.mFunction.GetKind())
                                    {
                                    case Value::kVTableInd:
                                        file = entry.mFunction.GetTraits().GetFilePtr();
                                        break;
                                    case Value::kVTableIndClosure:
                                        file = entry.mFunction.GetClosure()->GetTraits().GetFilePtr();
                                        break;
                                    default:
                                        file = GetVM().GetValueTraits(entry.mFunction).GetFilePtr();
                                        break;
                                    }

                                    if (file)
                                    {
                                        const ASVM::AbcFileWithMovieDef& abcFile =
                                            static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                        if (abcFile.pDefImpl == defimpl)
                                        {
                                            listeners->RemoveAt(index);
                                            continue;
                                        }
                                    }
                                }
                                ++index;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142224c20

// @f4 0x142224d90
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::RemoveListenersForMovieDef   as3_obj_events_eventdispatcher.cpp:1135
namespace f4m_142224da0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void fl_events_EventDispatcher_RemoveListenersForMovieDef(Object*, void*, void*);

void fl_events_EventDispatcher_RemoveListenersForMovieDef_2(Object* apArg1, void* apArg2)
{
    if (apArg1->m48 != 0)
    {
        fl_events_EventDispatcher_RemoveListenersForMovieDef(apArg1, apArg2, apArg1->m48);
        fl_events_EventDispatcher_RemoveListenersForMovieDef(apArg1, apArg2, &apArg1->m48->m8);
    }
}
}   // namespace f4m_142224da0

// @f4 0x142224e70
// Scaleform::AutoPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl>::Reset   sf_autoptr.h:74
namespace f4m_142224e80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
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
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
void EventDispatcher_ListenersHash_dtor(void*);

namespace Scaleform {
template <int Stat>
class NewOverrideBase
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    class ListenersHash
    {
    public:
        void* pTable;
    };

    struct EventDispatcherImpl : public NewOverrideBase<323>
    {
        ListenersHash CaptureListeners;
        ListenersHash Listeners;
        unsigned short Flags;
        unsigned char CaptureButtonHandlersCnt;
        unsigned char ButtonHandlersCnt;
    };
};
}
}
}
}

template <class T>
class AutoPtr
{
public:
    void Reset(T* p, bool owner);
    T* pObject;
    bool Owner;
};

typedef GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl EventDispatcherImpl;

// src: PC_PDB_2019 0x142224e80
template <>
void AutoPtr<EventDispatcherImpl>::Reset(EventDispatcherImpl* p, bool owner)
{
    if (pObject != p)
    {
        if (pObject != 0 && Owner)
        {
            EventDispatcherImpl* old = pObject;
            Owner = false;
            EventDispatcher_ListenersHash_dtor(&old->Listeners);   // ~EventDispatcherImpl: ~ListenersHash, last member first
            EventDispatcher_ListenersHash_dtor(&old->CaptureListeners);
            Scaleform_Memory_pGlobalHeap->Free(old);
        }
        pObject = p;
    }
    Owner = (p != 0 && owner) ? true : false;
}
}
}   // namespace f4m_142224e80

// @f4 0x142224f00
// Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,2>,Scaleform::Arra   sf_array.h:234
namespace f4m_142224f10 {
struct Element_142224f10
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
};

struct Object_142224f10
{
    Element_142224f10* data;
    uint64_t size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object_142224f10* array, Object_142224f10* other, uint64_t count);

void Scaleform_ArrayData_Resize(Object_142224f10* array, uint64_t count)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct(array, array, count);

    if (count > oldSize)
    {
        Element_142224f10* element = &array->data[oldSize];
        uint64_t remaining = count - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace f4m_142224f10

// @f4 0x142224f70
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener,2>,Scaleform::   sf_array.h:176
namespace f4m_142224f80 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): resizing without constructing; shrinking releases the dropped values.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 {
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunk = 9
    };
    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    struct VU
    {
        UPInt First;   // the value union, copied as two words
        UPInt Second;
    };

    Value() : Flags(kUndefined), pWeakProxy(0) {}
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal; the shared symbol list does not name it

public:
    unsigned Flags;
    void* pWeakProxy;
    VU value;
};

namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        Listener() : Priority(0) {}

        int Priority;
        Value mValue;
    };
};
} }
} }

// src: PC_PDB_2019 0x142224f80
template void ArrayDataBase<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, AllocatorLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_142224f80

// @f4 0x142225140
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::SetCode   as3_obj_events_statusevent.cpp:141
namespace f4m_142225150 {
struct RefCounted_14222d0b0;

struct Object_142225150;

Object_142225150* GFx_ASStringManager_CreateStringNode(void* context, void* arg, long long sentinel);
void GFx_ASStringNode_ReleaseNode(RefCounted_14222d0b0*);

struct Object_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    int refCount;
};

struct Level3_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
};

struct Level2_142225150
{
    void* unk000;
    void* unk008;
    Level3_142225150* unk010;
};

struct Level1_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    Level2_142225150* unk080;
};

struct MainObject_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    Level1_142225150* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    Object_142225150* unk060;
};

void fl_events_StatusEvent_SetCode(MainObject_142225150* object, void* arg)
{
    void* context = object->unk028->unk080->unk010->unk208;
    Object_142225150* newObject = GFx_ASStringManager_CreateStringNode(context, arg, -1);
    newObject->refCount += 2;
    Object_142225150* oldObject = object->unk060;
    if (--oldObject->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14222d0b0*>(oldObject));
    object->unk060 = newObject;
    if (--newObject->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14222d0b0*>(newObject));
}
}   // namespace f4m_142225150

// @f4 0x142225240
// Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent::SetCursor   as3_obj_gfx_mousecursorevent.h:84
namespace f4m_142225250 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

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
    };

    class MouseCursorEvent : public Event
    {
    public:
        void SetCursor(ASString const& c);

        ASString cursor;
    };

    // src: PC_PDB_2019 0x142225250
    void MouseCursorEvent::SetCursor(ASString const& c)
    {
        cursor = c;
    }
} } } } }
}   // namespace f4m_142225250

// @f4 0x142225270
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::SetEventId   as3_obj_events_keyboardevent.cpp:242
namespace f4m_142225280 {
namespace Scaleform {

struct KeyModifiers
{
    uint8_t States;
};

namespace GFx {

class EventId
{
public:
    uint8_t ConvertKeyCodeToAscii() const;

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    uint32_t Id;                // 0x00
    uint32_t WcharCode;         // 0x04
    uint32_t KeyCode;           // 0x08
    uint8_t AsciiCode;          // 0x0c
    char pad0d[3];
    uint8_t RollOverCnt;        // 0x10
    char ControllerIndex;       // 0x11
    KeyModifiers KeysState;     // 0x12
    char MouseWheelDelta;       // 0x13
};

namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void Dummy0();
    char pad08[0x60 - 0x8];
};

class KeyboardEvent : public Event
{
public:
    void SetEventId(const EventId& eid);

    EventId EvtId;              // 0x60
    char pad74[4];
    int KeyLocation;            // 0x74
};

// src: PC_PDB_2019 0x142225280
void KeyboardEvent::SetEventId(const EventId& eid)
{
    EvtId = eid;
    if (!EvtId.AsciiCode)
        EvtId.AsciiCode = EvtId.ConvertKeyCodeToAscii();
}

}}}}}
}   // namespace f4m_142225280

// @f4 0x142225330
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::SetLevel   as3_obj_events_statusevent.cpp:146
namespace f4m_142225340 {
// src: reasoned 0x142225340
struct ASStringNode_x { char pad[0x18]; int RefCount; void GFx_ASStringNode_ReleaseNode(); };
struct ASStringMgr_x { ASStringNode_x* GFx_ASStringManager_CreateStringNode(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct StatusEvent_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x68 - 0x30]; ASStringNode_x* Level;
};
void fl_events_StatusEvent_SetLevel(StatusEvent_x* self, wchar_t ch)
{
    Holder3* h3 = self->vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->GFx_ASStringManager_CreateStringNode(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = self->Level;
    if (--old->RefCount == 0) old->GFx_ASStringNode_ReleaseNode();
    self->Level = n;
    if (--n->RefCount == 0) n->GFx_ASStringNode_ReleaseNode();
}
}   // namespace f4m_142225340

// @f4 0x142225610
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::SetText   as3_obj_events_textevent.cpp:117
namespace f4m_142225620 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 { namespace Instances { namespace fl_events {

class TextEvent
{
public:
    void SetText(const wchar_t* pwstr);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x60 - 0x30];
    ASString Text;                      // 0x60
};

// src: PC_PDB_2019 0x142225620
void TextEvent::SetText(const wchar_t* pwstr)
{
    ASStringManager& sm = *pTraits->pVM->pHeap->pStringManager;
    ASString str(sm.CreateStringNode(pwstr, -1));
    Text = str;
}

}}}}}
}   // namespace f4m_142225620

// @f4 0x142225670
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::SetText   as3_obj_events_textevent.cpp:113
namespace f4m_142225680 {
// src: reasoned 0x142225680
struct ASStringNode_x { char pad[0x18]; int RefCount; void GFx_ASStringNode_ReleaseNode(); };
struct ASStringMgr_x { ASStringNode_x* GFx_ASStringManager_CreateStringNode(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct StatusEvent_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x60 - 0x30]; ASStringNode_x* Level;
};
void fl_events_TextEvent_SetText(StatusEvent_x* self, wchar_t ch)
{
    Holder3* h3 = self->vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->GFx_ASStringManager_CreateStringNode(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = self->Level;
    if (--old->RefCount == 0) old->GFx_ASStringNode_ReleaseNode();
    self->Level = n;
    if (--n->RefCount == 0) n->GFx_ASStringNode_ReleaseNode();
}
}   // namespace f4m_142225680

// @f4 0x1422256e0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::WillTrigger   as3_obj_events_eventdispatcher.cpp:994
namespace f4m_1422256f0 {
// src: PC_PDB_2019 0x1422256f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the reference-counting members, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct, the default policy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class template, members Data, Size and the policy, GetSize)
    template <class T, int HeapId, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

    private:
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members)
        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetHashFlags)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned __int64 GetHashFlags() const { return pNode->HashFlags; }
        };

        class ASString : public ASConstString
        {
        public:
            bool operator==(const ASString& str) const { return pNode == str.pNode; }
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            unsigned __int64 operator()(const ASString& str) const { return str.GetHashFlags(); }
        };
    }

    // src: PDB 1.10.155 (struct template, members First and Second, the two hash functors)
    template <class KeyT, class MappedT, class HashT>
    struct HashNode
    {
        template <class LookupT>
        bool operator==(const LookupT& src) const { return First == src; }

        template <class LookupT>
        static unsigned __int64 CalcHash(const LookupT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return HashNode<KeyT, MappedT, HashT>::CalcHash(data); }
        };

        unsigned __int64 GetHash() const { return HashT()(First); }

        KeyT First;
        MappedT Second;
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value)
    template <class KeyT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashT()(Value) & maskValue; }

        __int64 NextInChain;
        KeyT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, GetAlt, findIndexAlt, findIndexCore, E)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class LookupT>
        const KeyT* GetAlt(const LookupT& key) const
        {
            __int64 slot = findIndexAlt(key);
            if (slot >= 0)
                return &E(slot).Value;
            return 0;
        }

        TableType* pTable;

    private:
        const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        template <class LookupT>
        __int64 findIndexAlt(const LookupT& key) const
        {
            if (pTable == 0)
                return -1;
            unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class LookupT>
        __int64 findIndexCore(const LookupT& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 slot = hashValue;
            const Entry* entry = &E(slot);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != slot))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return slot;

                slot = entry->NextInChain;
                if (slot == (unsigned __int64)-1)
                    break;

                entry = &E(slot);
            }
            return -1;
        }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSet : public HashSetBase<KeyT, HashT, AltHashF, AllocT, Entry>
    {
    };

    // src: PDB 1.10.155 (class template, member mHash, Get)
    template <class KeyT, class MappedT, class HashT, class AllocT, class NodeT, class Entry, class Container>
    class Hash
    {
    public:
        const MappedT* Get(const KeyT& key) const
        {
            const NodeT* node = mHash.GetAlt(key);
            return node ? &node->Second : 0;
        }

        Container mHash;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class MappedT, class HashT, int StatTag>
    class HashUncachedLH
        : public Hash<KeyT, MappedT, HashT, AllocatorLH<KeyT, StatTag>, HashNode<KeyT, MappedT, HashT>,
                      HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF>,
                      HashSet<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF,
                              typename HashNode<KeyT, MappedT, HashT>::NodeAltHashF, AllocatorLH<KeyT, StatTag>,
                              HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class template, base)
        template <class MappedT>
        class ASStringHash : public HashUncachedLH<ASString, MappedT, ASStringHashFunctor, 324>
        {
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (class, members pParent after the weak-support head and AvmObjOffset)
        class AvmInteractiveObjBase;
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        class DisplayObject
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
            unsigned char unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        class InteractiveObject : public DisplayObject
        {
        };

        namespace AS3
        {
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (enumeration, the display object range of the built-in traits types)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            // src: PDB 1.10.155 (class, base, members Flags and TraitsType, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }

            private:
                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl, HasEventHandler, WillTrigger)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener;
                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenersArray;
                        typedef ASStringHash<ListenersArray*> ListenersHash;

                        // src: PDB 1.10.155 (struct, members CaptureListeners, Listeners, Flags and the two counters)
                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                            unsigned short Flags;
                            unsigned char CaptureButtonHandlersCnt;
                            unsigned char ButtonHandlersCnt;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const;
                        bool WillTrigger(const ASString& type, bool useCapture) const;

                        void* VMRef;
                        AutoPtr<EventDispatcherImpl> pImpl;
                        unsigned char unknown050[8];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, members pLoaderInfo and pDispObj)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void* pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        void* pReleaseProxy;
                    };
                }
            }

            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                unsigned char unknown018[0x20];
            };

            // the object pointer may carry a set low bit; it is cleared before use
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            // src: PDB 1.10.155 (class, bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(GFx::InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // written after the Scaleform GFx 4.3 source's structure: an event is delivered here when this object
                    // listens for it, or, for an instance of a display object type, when an ancestor in the display list does
                    bool EventDispatcher::WillTrigger(const ASString& type, bool useCapture) const
                    {
                        if (HasEventHandler(type, useCapture))
                            return true;
                        BuiltinTraitsType kind = GetTraitsType();
                        if (kind >= Traits_DisplayObject_Begin && kind <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
                        {
                            const fl_display::DisplayObject* displayInstance = static_cast<const fl_display::DisplayObject*>(this);

                            if (displayInstance->pDispObj.pObject)
                            {
                                for (GFx::InteractiveObject* ancestor = displayInstance->pDispObj->GetParent(); ancestor; ancestor = ancestor->GetParent())
                                {
                                    fl_display::DisplayObject* ancestorInstance = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                                    if (ancestorInstance)
                                    {
                                        if (ancestorInstance->HasEventHandler(type, useCapture))
                                            return true;
                                    }
                                }
                            }
                        }
                        return false;
                    }

                    // src: PC_PDB_2019 0x142222300 (function name, parameter names)
                    // @f4-second-body 0x142222300
                    // the event handler test: the capture or the bubble listener table holds a non-empty list for the type
                    bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
                    {
                        if (pImpl)
                        {
                            ListenersHash& table = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenersArray* const* found = table.Get(type);
                            if (found && (*found) && (*found)->GetSize() > 0)
                                return true;
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422256f0

// @f4 0x1422257f0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationXGet   as3_obj_events_accelerometerevent.cpp:65
namespace f4m_142225800 {
struct Record_142225800
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationXGet(const Record_142225800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225800

// @f4 0x142225800
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationXSet   as3_obj_events_accelerometerevent.cpp:72
namespace f4m_142225810 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class AccelerometerEvent
{
public:
    void accelerationXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    double accelerationX;
};

// src: STRING "accelerationX" (property setter of the ActionScript class flash.events.AccelerometerEvent)
void AccelerometerEvent::accelerationXSet(const Value&, double value)
{
    accelerationX = value;
}

}
}
}
}
}
}   // namespace f4m_142225810

// @f4 0x142225810
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationYGet   as3_obj_events_accelerometerevent.cpp:79
namespace f4m_142225820 {
struct Record_142225820
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationYGet(const Record_142225820* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225820

// @f4 0x142225820
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationYSet   as3_obj_events_accelerometerevent.cpp:86
namespace f4m_142225830 {
struct Record_142225830
{
    unsigned char unknown[0x68];
    double value;
};

void fl_events_AccelerometerEvent_accelerationYSet(Record_142225830* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225830

// @f4 0x142225830
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationZGet   as3_obj_events_accelerometerevent.cpp:93
namespace f4m_142225840 {
struct Record_142225840
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_accelerationZGet(const Record_142225840* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225840

// @f4 0x142225840
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::accelerationZSet   as3_obj_events_accelerometerevent.cpp:100
namespace f4m_142225850 {
struct Record_142225850
{
    unsigned char unknown[0x70];
    double value;
};

void fl_events_AccelerometerEvent_accelerationZSet(Record_142225850* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225850

// @f4 0x142225d20
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::afterOrientationGet   as3_obj_events_stageorientationevent.cpp:55
namespace f4m_142225d30 {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

class ASStringManager {
public:
    char pad00[0x68];
    char NullStringNode[1];
};

struct ASStringNode {
    char pad00[0x08];
    ASStringManager* pManager;
    char pad10[0x08];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }

    void SetNull() {
        AssignNode(reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode));
    }
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((static_cast<unsigned int>(k - kObject) <= 3) || (k == kString)) && (VStr == 0);
    }
};

struct Obj {
    char pad00[0x80];
    Value m_80;

    void GetString(ASString& result);
};

void Obj::GetString(ASString& result) {
    if (m_80.IsNull()) {
        result.SetNull();
    } else {
        result.AssignNode(m_80.VStr);
    }
}

}
}
}
}   // namespace f4m_142225d30

// @f4 0x142225d80
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::altKeyGet   as3_obj_events_gestureevent.cpp:92
namespace f4m_142225d90 {
struct Record_142225d90
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_GestureEvent_altKeyGet(const Record_142225d90* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225d90

// @f4 0x142225d90
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::altKeyGet   as3_obj_events_keyboardevent.cpp:84
namespace f4m_142225da0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeyGet(bool& result)
{
    result = (flags & Flag_AltKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225da0

// @f4 0x142225da0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::altKeyGet   as3_obj_events_mouseevent.cpp:102
namespace f4m_142225db0 {
struct Record_142225db0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void fl_events_MouseEvent_altKeyGet(const Record_142225db0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225db0

// @f4 0x142225db0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::altKeyGet   as3_obj_events_touchevent.cpp:120
namespace f4m_142225dc0 {
struct Record_142225dc0
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_TouchEvent_altKeyGet(const Record_142225dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225dc0

// @f4 0x142225dc0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::altKeySet   as3_obj_events_gestureevent.cpp:99
namespace f4m_142225dd0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    bool altKey;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.GestureEvent)
void GestureEvent::altKeySet(const Value&, bool value)
{
    altKey = value;
}

}
}
}
}
}
}   // namespace f4m_142225dd0

// @f4 0x142225dd0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::altKeySet   as3_obj_events_keyboardevent.cpp:90
namespace f4m_142225de0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_AltKey;
    else
        flags &= ~Flag_AltKey;
}

}
}
}
}
}
}   // namespace f4m_142225de0

// @f4 0x142225de0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::altKeySet   as3_obj_events_mouseevent.cpp:109
namespace f4m_142225df0 {
struct Record_142225df0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void fl_events_MouseEvent_altKeySet(Record_142225df0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225df0

// @f4 0x142225df0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::altKeySet   as3_obj_events_touchevent.cpp:127
namespace f4m_142225e00 {
struct Record_142225e00
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_TouchEvent_altKeySet(Record_142225e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225e00

// @f4 0x142225e00
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::altitudeGet   as3_obj_events_geolocationevent.cpp:81
namespace f4m_142225e10 {
struct Record_142225e10
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_altitudeGet(const Record_142225e10* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225e10

// @f4 0x142225e10
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::altitudeSet   as3_obj_events_geolocationevent.cpp:88
namespace f4m_142225e20 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// An ActionScript value: its kind, and the value itself.
class Value
{
public:
    double AsNumber() const { return number; }

    uint64_t unk00, unk08;
    double number;
    uint64_t unk18;
};

namespace Instances {
namespace fl_events {

class GeolocationEvent
{
public:
    void altitudeSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double altitude;
};

// src: STRING "altitude" (property setter of the ActionScript class flash.events.GeolocationEvent)
void GeolocationEvent::altitudeSet(const Value& result, double value)
{
    // The game stores the number of the result argument, not the new value.
    altitude = result.AsNumber();
}

}
}
}
}
}
}   // namespace f4m_142225e20

// @f4 0x142225e20
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::beforeOrientationGet   as3_obj_events_stageorientationevent.cpp:62
namespace f4m_142225e30 {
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
namespace fl_events
{
class StageOrientationEvent
{
public:
    void beforeOrientationGet(ASString& result);

private:
    unsigned char objectState[0x60];
    Value BeforeOrientation;
};

// src: PC_PDB_2019 0x142225e30
void StageOrientationEvent::beforeOrientationGet(ASString& result)
{
    result = BeforeOrientation;
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142225e30

// @f4 0x142225e80
// Scaleform::GFx::AS3::Instances::fl_events::Event::bubblesGet   as3_obj_events_event.cpp:79
namespace f4m_142225e90 {
struct Record_142225e90
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_bubblesGet(const Record_142225e90* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225e90

// @f4 0x142225e90
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::buttonDownGet   as3_obj_events_mouseevent.cpp:116
namespace f4m_142225ea0 {
struct Record_142225ea0
{
    unsigned char unknown[0x80];
    unsigned char value;
};

void fl_events_MouseEvent_buttonDownGet(const Record_142225ea0* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225ea0

// @f4 0x142225ea0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::buttonDownSet   as3_obj_events_mouseevent.cpp:123
namespace f4m_142225eb0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    enum { Flag_ButtonDown = 0x01 };

    void buttonDownSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t flags;
};

// src: STRING "buttonDown" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::buttonDownSet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ButtonDown;
    else
        flags &= ~Flag_ButtonDown;
}

}
}
}
}
}
}   // namespace f4m_142225eb0

// @f4 0x142225ec0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::bytesLoadedGet   as3_obj_events_progressevent.cpp:58
namespace f4m_142225ed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedGet(double& result)
{
    result = static_cast<double>(bytesLoaded);
}

}
}
}
}
}
}   // namespace f4m_142225ed0

// @f4 0x142225ee0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::bytesLoadedSet   as3_obj_events_progressevent.cpp:65
namespace f4m_142225ef0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedSet(const Value&, double value)
{
    bytesLoaded = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace f4m_142225ef0

// @f4 0x142225f20
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::bytesTotalGet   as3_obj_events_progressevent.cpp:72
namespace f4m_142225f30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalGet(double& result)
{
    result = static_cast<double>(bytesTotal);
}

}
}
}
}
}
}   // namespace f4m_142225f30

// @f4 0x142225f40
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::bytesTotalSet   as3_obj_events_progressevent.cpp:79
namespace f4m_142225f50 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalSet(const Value&, double value)
{
    bytesTotal = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace f4m_142225f50

// @f4 0x142225f80
// Scaleform::GFx::AS3::Instances::fl_events::Event::cancelableGet   as3_obj_events_event.cpp:85
namespace f4m_142225f90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_Cancelable = 0x02 };

    void cancelableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "cancelable" (property getter of the ActionScript class flash.events.Event)
void Event::cancelableGet(bool& result)
{
    result = (flags & Flag_Cancelable) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225f90

// @f4 0x142225f90
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::charCodeGet   as3_obj_events_keyboardevent.cpp:97
namespace f4m_142225fa0 {
struct Record_142225fa0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void fl_events_KeyboardEvent_charCodeGet(const Record_142225fa0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142225fa0

// @f4 0x142225fa0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::charCodeSet   as3_obj_events_keyboardevent.cpp:103
namespace f4m_142225fb0 {
struct Record_142225fb0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void fl_events_KeyboardEvent_charCodeSet(Record_142225fb0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225fb0

// @f4 0x142225fb0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::clickCountGet   as3_obj_events_mouseevent.cpp:133
namespace f4m_142225fc0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void clickCountGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::clickCountGet() is not implemented"
void MouseEvent::clickCountGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::clickCountGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142225fc0

// @f4 0x142225fe0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::clone   as3_obj_events_accelerometerevent.cpp:156
namespace f4m_142225ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_AccelerometerEvent_clone(void*, Object*);

void* fl_events_AccelerometerEvent_clone_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_AccelerometerEvent_clone(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142225ff0

// @f4 0x142226000
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::clone   as3_obj_events_accelerometerevent.cpp:121
namespace f4m_142226010 {
// src: PC_PDB_2019 0x142226010

extern "C" {
void AS3_RefCountBaseGC_ReleaseInternal(void* self);                 // RefCountBaseGC::ReleaseInternal
void fl_events_Event_Clone(void* self, void* result);   // Event::Clone
void AS3_SPtr_SetPtr_3(void* self, void* object);   // SPtr<Event>::SetPtr
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T> class SPtr;

namespace Instances {
namespace fl_events {

class Event;

// The GC header at the start of every collectable object.
struct GcHeader {
    char           pad[0x20];
    unsigned int   refCount;   // +0x20
};

class Event : public GcHeader {
    char pad[0x3c];            // up to the AccelerometerEvent fields at +0x60
};

class AccelerometerEvent : public Event {
public:
    double accelerationX;      // +0x60
    double accelerationY;      // +0x68
    double accelerationZ;      // +0x70
    double timestamp;          // +0x78

    void clone(SPtr<Event>& result);
};

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// A copied reference to the cloned object; releasing it mirrors SPtr's lifetime.
struct ClonedRef {
    void* pObject;

    ~ClonedRef()
    {
        void* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1)
            return;
        unsigned int& count = ((GcHeader*)p)->refCount;
        if (!(count & 0x3fffff))
            return;
        --count;
        AS3_RefCountBaseGC_ReleaseInternal(p);
    }
};

void AccelerometerEvent::clone(SPtr<Event>& result)
{
    ClonedRef p;
    fl_events_Event_Clone(this, &p);

    AccelerometerEvent* dst = (AccelerometerEvent*)p.pObject;
    dst->timestamp     = timestamp;
    dst->accelerationX = accelerationX;
    dst->accelerationY = accelerationY;
    dst->accelerationZ = accelerationZ;

    AS3_SPtr_SetPtr_3(&result, p.pObject);
}
}   // namespace f4m_142226010

// @f4 0x142226080
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone   as3_obj_events_applifecycleevent.cpp:85
namespace f4m_142226090 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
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
    virtual Object3* vf22(void*);
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

void AS3_RefCountBaseGC_ReleaseInternal(Object4*);
void AS3_SPtr_SetPtr_3(Object*, void*);

Object* fl_events_AppLifecycleEvent_clone(Object2* apArg1, Object* apArg2)
{
    Object4* tmp;
    apArg2->m0 = 0;
    Object3* result = (Object3*)apArg1->vf22(&tmp);
    AS3_SPtr_SetPtr_3(apArg2, result->m0);
    Object4* value = tmp;
    if (value != 0 && (((unsigned __int64)value) & 1) == 0 && (value->m20 & 0x3fffff) != 0)
    {
        value->m20 = value->m20 - 1;
        AS3_RefCountBaseGC_ReleaseInternal(value);
    }
    return apArg2;
}
}   // namespace f4m_142226090

// @f4 0x142226330
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::clone   as3_obj_events_geolocationevent.cpp:235
namespace f4m_142226340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_GeolocationEvent_clone(void*, Object*);

void* fl_events_GeolocationEvent_clone_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_GeolocationEvent_clone(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142226340

// @f4 0x142226350
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::clone   as3_obj_events_geolocationevent.cpp:193
namespace f4m_142226360 {
__int64 AS3_RefCountBaseGC_ReleaseInternal(__int64);
void fl_events_Event_Clone(__int64, __int64);
__int64 AS3_SPtr_SetPtr_3(__int64, __int64, __int64);

__int64 fl_events_GeolocationEvent_clone(__int64 obj, __int64 value)
{
    __int64 ptr;
    fl_events_Event_Clone(obj, (__int64)&ptr);
    __int64 value2 = *(__int64*)((char*)obj + 0x60);
    __int64 ptr2 = ptr;
    *(__int64*)((char*)ptr2 + 0x60) = value2;
    *(__int64*)((char*)ptr2 + 0x68) = *(__int64*)((char*)obj + 0x68);
    *(__int64*)((char*)ptr2 + 0x70) = *(__int64*)((char*)obj + 0x70);
    *(__int64*)((char*)ptr2 + 0x78) = *(__int64*)((char*)obj + 0x78);
    *(__int64*)((char*)ptr2 + 0x80) = *(__int64*)((char*)obj + 0x80);
    *(__int64*)((char*)ptr2 + 0x88) = *(__int64*)((char*)obj + 0x88);
    *(__int64*)((char*)ptr2 + 0x90) = *(__int64*)((char*)obj + 0x90);
    *(__int64*)((char*)ptr2 + 0x98) = *(__int64*)((char*)obj + 0x98);
    __int64 result = AS3_SPtr_SetPtr_3(value, ptr, ptr2);
    __int64 ptr3 = ptr;
    if (ptr3 != 0) {
        if (((unsigned char)ptr3 & 1) == 0) {
            result = (unsigned int)*(int*)((char*)ptr3 + 0x20);
            if (((unsigned int)result & 4194303) != 0) {
                *(int*)((char*)ptr3 + 0x20) = (unsigned int)result - 1;
                result = AS3_RefCountBaseGC_ReleaseInternal(ptr3);
            }
        }
    }
    return result;
}
}   // namespace f4m_142226360

// @f4 0x1422264d0
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::clone   as3_obj_events_imeevent.cpp:48
namespace f4m_1422264e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_IMEEvent_clone()
{
}
}   // namespace f4m_1422264e0

// @f4 0x142226a10
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::clone   as3_obj_events_statusevent.cpp:87
namespace f4m_142226a20 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    char pad00[0x20];
    mutable uint32_t RefCount;      // 0x20

private:
    void ReleaseInternal() const;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
};

} }

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    SPtr& SetPtr(T* p) throw();

    T* pObject;
};

namespace Instances { namespace fl_events {

class StatusEvent : public Event
{
public:
    virtual ~StatusEvent();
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
    void clone(SPtr<Event>& result);

    virtual SPtr<Event> CreateEvent();
};

// src: PC_PDB_2019 0x142226a20
void StatusEvent::clone(SPtr<Event>& result)
{
    result.SetPtr(CreateEvent().pObject);
}

} }

} } }
}   // namespace f4m_142226a20

// @f4 0x142226b10
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::clone   as3_obj_events_timerevent.cpp:75
namespace f4m_142226b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_Event_clone(void*, Object*);

void* fl_events_TimerEvent_clone(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_Event_clone(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142226b20

// @f4 0x142226b30
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::clone   as3_obj_events_timerevent.cpp:51
namespace f4m_142226b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_Event_clone();

void fl_events_TimerEvent_clone_2(void)
{
    fl_events_Event_clone();
    return;
}
}   // namespace f4m_142226b40

// @f4 0x142226b40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::clone   as3_obj_events_touchevent.cpp:393
namespace f4m_142226b50 {
// src: PC_PDB_2019 0x142226b50
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void AS3_RefCountBaseGC_ReleaseInternal(const void* p) throw();
void AS3_SPtr_SetPtr_3(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                AS3_RefCountBaseGC_ReleaseInternal(o);
            }
        }
    }
};
class TouchEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TouchEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    AS3_SPtr_SetPtr_3(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace f4m_142226b50

// @f4 0x142226ba0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::clone   as3_obj_events_touchevent.cpp:338
namespace f4m_142226bb0 {
// void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226bb0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TouchEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226bb0
void TouchEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace f4m_142226bb0

// @f4 0x142226bf0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::clone   as3_obj_events_transformgestureevent.cpp:189
namespace f4m_142226c00 {
// src: PC_PDB_2019 0x142226c00
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void AS3_RefCountBaseGC_ReleaseInternal(const void* p) throw();
void AS3_SPtr_SetPtr_3(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                AS3_RefCountBaseGC_ReleaseInternal(o);
            }
        }
    }
};
class TransformGestureEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TransformGestureEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    AS3_SPtr_SetPtr_3(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace f4m_142226c00

// @f4 0x142226c50
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::clone   as3_obj_events_transformgestureevent.cpp:147
namespace f4m_142226c60 {
// void Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226c60
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TransformGestureEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226c60
void TransformGestureEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace f4m_142226c60

// @f4 0x142226ca0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::codeGet   as3_obj_events_statusevent.cpp:59
namespace f4m_142226cb0 {
struct RefCounted_14222d0b0;

struct RefCounted_142226cb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_142226cb0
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
    RefCounted_142226cb0* target;   
};
void GFx_ASStringNode_ReleaseNode(RefCounted_14222d0b0*);

void fl_events_StatusEvent_codeGet(Owner_142226cb0* owner, RefCounted_142226cb0** slot)
{
    RefCounted_142226cb0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142226cb0* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_14222d0b0*)previous);

    *slot = incoming;
}
}   // namespace f4m_142226cb0

// @f4 0x142226ce0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::codeSet   as3_obj_events_statusevent.cpp:66
namespace f4m_142226cf0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void fl_events_StatusEvent_codeSet(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace f4m_142226cf0

// @f4 0x142226d10
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::commandKeyGet   as3_obj_events_gestureevent.cpp:106
namespace f4m_142226d20 {
struct Record_142226d20
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_GestureEvent_commandKeyGet(const Record_142226d20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d20

// @f4 0x142226d20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::commandKeyGet   as3_obj_events_keyboardevent.cpp:110
namespace f4m_142226d30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeyGet(bool& result)
{
    result = (flags & Flag_CommandKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226d30

// @f4 0x142226d30
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::commandKeyGet   as3_obj_events_mouseevent.cpp:140
namespace f4m_142226d40 {
struct Record_142226d40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_commandKeyGet(const Record_142226d40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d40

// @f4 0x142226d40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::commandKeyGet   as3_obj_events_touchevent.cpp:134
namespace f4m_142226d50 {
struct Record_142226d50
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_TouchEvent_commandKeyGet(const Record_142226d50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226d50

// @f4 0x142226d50
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::commandKeySet   as3_obj_events_gestureevent.cpp:113
namespace f4m_142226d60 {
struct Record_142226d60
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_GestureEvent_commandKeySet(Record_142226d60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d60

// @f4 0x142226d60
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::commandKeySet   as3_obj_events_keyboardevent.cpp:116
namespace f4m_142226d70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CommandKey;
    else
        flags &= ~Flag_CommandKey;
}

}
}
}
}
}
}   // namespace f4m_142226d70

// @f4 0x142226d70
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::commandKeySet   as3_obj_events_mouseevent.cpp:147
namespace f4m_142226d80 {
struct Record_142226d80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_commandKeySet(Record_142226d80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d80

// @f4 0x142226d80
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::commandKeySet   as3_obj_events_touchevent.cpp:141
namespace f4m_142226d90 {
struct Record_142226d90
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void fl_events_TouchEvent_commandKeySet(Record_142226d90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226d90

// @f4 0x142226d90
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::controlKeyGet   as3_obj_events_gestureevent.cpp:120
namespace f4m_142226da0 {
struct Record_142226da0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_GestureEvent_controlKeyGet(const Record_142226da0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226da0

// @f4 0x142226da0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::controlKeyGet   as3_obj_events_keyboardevent.cpp:123
namespace f4m_142226db0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeyGet(bool& result)
{
    result = (flags & Flag_ControlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226db0

// @f4 0x142226db0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::controlKeyGet   as3_obj_events_mouseevent.cpp:154
namespace f4m_142226dc0 {
struct Record_142226dc0
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_controlKeyGet(const Record_142226dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dc0

// @f4 0x142226dc0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::controlKeyGet   as3_obj_events_touchevent.cpp:148
namespace f4m_142226dd0 {
struct Record_142226dd0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_TouchEvent_controlKeyGet(const Record_142226dd0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226dd0

// @f4 0x142226dd0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::controlKeySet   as3_obj_events_gestureevent.cpp:127
namespace f4m_142226de0 {
struct Record_142226de0
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_GestureEvent_controlKeySet(Record_142226de0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226de0

// @f4 0x142226de0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::controlKeySet   as3_obj_events_keyboardevent.cpp:129
namespace f4m_142226df0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ControlKey;
    else
        flags &= ~Flag_ControlKey;
}

}
}
}
}
}
}   // namespace f4m_142226df0

// @f4 0x142226df0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::controlKeySet   as3_obj_events_mouseevent.cpp:161
namespace f4m_142226e00 {
struct Record_142226e00
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_controlKeySet(Record_142226e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e00

// @f4 0x142226e00
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::controlKeySet   as3_obj_events_touchevent.cpp:155
namespace f4m_142226e10 {
struct Record_142226e10
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void fl_events_TouchEvent_controlKeySet(Record_142226e10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e10

// @f4 0x142226e10
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::ctrlKeyGet   as3_obj_events_gestureevent.cpp:134
namespace f4m_142226e20 {
struct Record_142226e20
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_GestureEvent_ctrlKeyGet(const Record_142226e20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e20

// @f4 0x142226e20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::ctrlKeyGet   as3_obj_events_keyboardevent.cpp:136
namespace f4m_142226e30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeyGet(bool& result)
{
    result = (flags & Flag_CtrlKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142226e30

// @f4 0x142226e30
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::ctrlKeyGet   as3_obj_events_mouseevent.cpp:168
namespace f4m_142226e40 {
struct Record_142226e40
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_ctrlKeyGet(const Record_142226e40* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e40

// @f4 0x142226e40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ctrlKeyGet   as3_obj_events_touchevent.cpp:162
namespace f4m_142226e50 {
struct Record_142226e50
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_TouchEvent_ctrlKeyGet(const Record_142226e50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142226e50

// @f4 0x142226e50
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::ctrlKeySet   as3_obj_events_gestureevent.cpp:141
namespace f4m_142226e60 {
struct Record_142226e60
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_GestureEvent_ctrlKeySet(Record_142226e60* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e60

// @f4 0x142226e60
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::ctrlKeySet   as3_obj_events_keyboardevent.cpp:142
namespace f4m_142226e70 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CtrlKey;
    else
        flags &= ~Flag_CtrlKey;
}

}
}
}
}
}
}   // namespace f4m_142226e70

// @f4 0x142226e70
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::ctrlKeySet   as3_obj_events_mouseevent.cpp:175
namespace f4m_142226e80 {
struct Record_142226e80
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void fl_events_MouseEvent_ctrlKeySet(Record_142226e80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e80

// @f4 0x142226e80
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ctrlKeySet   as3_obj_events_touchevent.cpp:169
namespace f4m_142226e90 {
struct Record_142226e90
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void fl_events_TouchEvent_ctrlKeySet(Record_142226e90* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142226e90

// @f4 0x142226e90
// Scaleform::GFx::AS3::Instances::fl_events::Event::currentTargetGet   as3_obj_events_event.cpp:91
namespace f4m_142226ea0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void currentTargetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    fl::Object* currentTarget;
};

// src: STRING "currentTarget" (property getter of the ActionScript class flash.events.Event)
void Event::currentTargetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(currentTarget);
}

}
}
}
}
}
}   // namespace f4m_142226ea0

// @f4 0x142226ea0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::deltaGet   as3_obj_events_mouseevent.cpp:182
namespace f4m_142226eb0 {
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
    void fl_events_MouseEvent_deltaGet(unsigned long& result);
};

void Vector_uint::fl_events_MouseEvent_deltaGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_142226eb0

// @f4 0x142226eb0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::deltaSet   as3_obj_events_mouseevent.cpp:189
namespace f4m_142226ec0 {
struct Record_142226ec0
{
    unsigned char unknown[0x60];
    unsigned value;
};

void fl_events_MouseEvent_deltaSet(Record_142226ec0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142226ec0

// @f4 0x142226ec0
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::directionGet   as3_obj_events_focusevent.cpp:68
namespace f4m_142226ed0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class FocusEvent
{
public:
    void directionGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionGet() is not implemented"
void FocusEvent::directionGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142226ed0

// @f4 0x142226ef0
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::directionSet   as3_obj_events_focusevent.cpp:75
namespace f4m_142226f00 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class FocusEvent
{
public:
    void directionSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionSet() is not implemented"
void FocusEvent::directionSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142226f00

// @f4 0x1422273c0
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::errorIDGet   as3_obj_events_errorevent.cpp:51
namespace f4m_1422273d0 {
struct Record_1422273d0
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_ErrorEvent_errorIDGet(const Record_1422273d0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273d0

// @f4 0x1422273d0
// Scaleform::GFx::AS3::Instances::fl_events::Event::eventPhaseGet   as3_obj_events_event.cpp:97
namespace f4m_1422273e0 {
struct Record_1422273e0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_events_Event_eventPhaseGet(const Record_1422273e0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422273e0

// @f4 0x142227a70
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::headingGet   as3_obj_events_geolocationevent.cpp:95
namespace f4m_142227a80 {
struct Record_142227a80
{
    unsigned char unknown[0x90];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_headingGet(const Record_142227a80* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227a80

// @f4 0x142227a80
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::headingSet   as3_obj_events_geolocationevent.cpp:102
namespace f4m_142227a90 {
struct Source_142227a90 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227a90 { unsigned char unknown[0x90]; uint64_t value; };

void fl_events_GeolocationEvent_headingSet(Target_142227a90* target, const Source_142227a90* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227a90

// @f4 0x142227a90
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::horizontalAccuracyGet   as3_obj_events_geolocationevent.cpp:109
namespace f4m_142227aa0 {
struct Record_142227aa0
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_horizontalAccuracyGet(const Record_142227aa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227aa0

// @f4 0x142227aa0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::horizontalAccuracySet   as3_obj_events_geolocationevent.cpp:116
namespace f4m_142227ab0 {
struct Source_142227ab0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227ab0 { unsigned char unknown[0x78]; uint64_t value; };

void fl_events_GeolocationEvent_horizontalAccuracySet(Target_142227ab0* target, const Source_142227ab0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227ab0

// @f4 0x142227ab0
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::infoGet   as3_obj_events_netstatusevent.cpp:54
namespace f4m_142227ac0 {
namespace Scaleform
{
// src: PC_PDB_2019 Pickable
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{

// src: reasoned names for the string node data and reference count
class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) throw();

    ASString CreateString(const char* text)
    {
        return ASString(CreateStringNode(text));
    }
};

namespace AS3
{

// src: PC_PDB_2019 RefCountBaseGC, Pickable and SPtr
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    void Release() const
    {
        if (RefCount & 0x003FFFFF)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const throw();

    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(Pickable<T> other) : pObject(other.GetPtr()) {}
    ~SPtr() { Release(); }

    T* operator->() const { return pObject; }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            const uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
            if (tagged & 1)
                pObject = reinterpret_cast<T*>(tagged - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Value;
extern "C" void AS3_Value_ReleaseInternal(Value* value);

// src: PC_PDB_2019 Value; reasoned names for the ownership flags and value payload
class Value
{
public:
    Value(const ASString& value) throw();
    ~Value()
    {
        if (GetKind() > kNumber)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

private:
    enum Kind { kNumber = 9 };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() throw();

    unsigned Flags;
    uintptr_t Bonus;
    uintptr_t ValueData;
    uintptr_t ClosureData;
};

// src: PC_PDB_2019 SlotInfo, Traits and Object
class SlotInfo
{
public:
    enum Attribute { aNone = 0 };
};

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

private:
    std::aligned_storage<0x58, 8>::type SlotStorage;
    VM* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    void AddDynamicSlotValuePair(const ASString& name, const Value& value, SlotInfo::Attribute attr) throw();

    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;

protected:
    std::aligned_storage<0x18, 8>::type DynamicSlots;
};

namespace Instances
{
namespace fl
{

class Object : public AS3::Object {};

} // namespace fl
} // namespace Instances

// src: PC_PDB_2019 StringManager and VM; reasoned names for the builtin strings
class StringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) const { return pManager->CreateStringNode(text); }

private:
    ASStringNode* BuiltinStrings[65];
    ASStringManager* pManager;
};

class FlashUI;

class VM
{
public:
    virtual ~VM();
    Pickable<Instances::fl::Object> MakeObject() const throw();
    StringManager& GetStringManager() const { return *pStringManager; }

private:
    FlashUI* pUI;
    StringManager* pStringManager;
};

namespace Instances
{
namespace fl_events
{

// src: PC_PDB_2019 Event and NetStatusEvent
class Event : public fl::Object
{
protected:
    std::aligned_storage<0x18, 8>::type EventState;
};

class NetStatusEvent : public Event
{
public:
    void infoGet(SPtr<fl::Object>& result);

private:
    ASString Code;
    ASString Level;
};

// src: PC_PDB_2019 0x142227ac0
void NetStatusEvent::infoGet(SPtr<fl::Object>& result)
{
    SPtr<fl::Object> pobj(GetVM().MakeObject());
    const StringManager& stringManager = GetVM().GetStringManager();
    {
        Value code(Code);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("code")), code, SlotInfo::aNone);
    }
    {
        Value level(Level);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("level")), level, SlotInfo::aNone);
    }
    result = pobj;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142227ac0

// @f4 0x142227ec0
// Scaleform::GFx::AS3::Instances::fl_events::Event::isDefaultPrevented   as3_obj_events_event.cpp:182
namespace f4m_142227ed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_IsDefaultPreventedValue = 0x04 };

    void isDefaultPrevented(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "isDefaultPrevented" (method of the ActionScript class flash.events.Event)
void Event::isDefaultPrevented(bool& result)
{
    result = (flags & Flag_IsDefaultPreventedValue) != 0;
}

}
}
}
}
}
}   // namespace f4m_142227ed0

// @f4 0x142227ed0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isPrimaryTouchPointGet   as3_obj_events_touchevent.cpp:176
namespace f4m_142227ee0 {
struct Record_142227ee0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void fl_events_TouchEvent_isPrimaryTouchPointGet(const Record_142227ee0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142227ee0

// @f4 0x142227ee0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isPrimaryTouchPointSet   as3_obj_events_touchevent.cpp:183
namespace f4m_142227ef0 {
struct Record_142227ef0
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void fl_events_TouchEvent_isPrimaryTouchPointSet(Record_142227ef0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142227ef0

// @f4 0x142227ef0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleGet   as3_obj_events_touchevent.cpp:190
namespace f4m_142227f00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void isRelatedObjectInaccessibleGet(bool& result);
};

// src: STRING "isRelatedObjectInaccessible" (property getter of the ActionScript class flash.events.TouchEvent)
void TouchEvent::isRelatedObjectInaccessibleGet(bool& result)
{
    result = false;
}

}
}
}
}
}
}   // namespace f4m_142227f00

// @f4 0x142227f00
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::isRelatedObjectInaccessibleSet   as3_obj_events_touchevent.cpp:197
namespace f4m_142227f10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_TouchEvent_isRelatedObjectInaccessibleSet()
{
}
}   // namespace f4m_142227f10

// @f4 0x142227f10
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::keyCodeGet   as3_obj_events_focusevent.cpp:82
namespace f4m_142227f20 {
struct Record_142227f20
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_events_FocusEvent_keyCodeGet(const Record_142227f20* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f20

// @f4 0x142227f20
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyCodeGet   as3_obj_events_keyboardevent.cpp:149
namespace f4m_142227f30 {
struct Record_142227f30
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_KeyboardEvent_keyCodeGet(const Record_142227f30* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142227f30

// @f4 0x142227f30
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::keyCodeSet   as3_obj_events_focusevent.cpp:89
namespace f4m_142227f40 {
struct Record_142227f40
{
    unsigned char unknown[0x64];
    unsigned value;
};

void fl_events_FocusEvent_keyCodeSet(Record_142227f40* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f40

// @f4 0x142227f40
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyCodeSet   as3_obj_events_keyboardevent.cpp:155
namespace f4m_142227f50 {
struct Record_142227f50
{
    unsigned char unknown[0x68];
    unsigned value;
};

void fl_events_KeyboardEvent_keyCodeSet(Record_142227f50* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f50

// @f4 0x142227f50
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyLocationGet   as3_obj_events_keyboardevent.cpp:162
namespace f4m_142227f60 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Key_Shift = 0x01, Key_Ctrl = 0x02, Key_Alt = 0x04, Key_Extended = 0x40 };
    enum { Location_Standard, Location_Left, Location_Right };

    void keyLocationGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t modifiers;
    uint8_t unk73;
    SInt32 location;
};

// src: STRING "keyLocation" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::keyLocationGet(UInt32& result)
{
    if (location < 0)
    {
        // not asked for yet: derived from the modifier keys
        if (modifiers & (Key_Shift | Key_Ctrl | Key_Alt))
            location = (modifiers & Key_Extended) ? Location_Right : Location_Left;
        else
            location = Location_Standard;
    }
    result = location;
}

}
}
}
}
}
}   // namespace f4m_142227f60

// @f4 0x142227f80
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::keyLocationSet   as3_obj_events_keyboardevent.cpp:176
namespace f4m_142227f90 {
struct Record_142227f90
{
    unsigned char unknown[0x74];
    unsigned value;
};

void fl_events_KeyboardEvent_keyLocationSet(Record_142227f90* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_142227f90

// @f4 0x142227f90
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::latitudeGet   as3_obj_events_geolocationevent.cpp:123
namespace f4m_142227fa0 {
struct Record_142227fa0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_latitudeGet(const Record_142227fa0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142227fa0

// @f4 0x142227fa0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::latitudeSet   as3_obj_events_geolocationevent.cpp:130
namespace f4m_142227fb0 {
struct Source_142227fb0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142227fb0 { unsigned char unknown[0x60]; uint64_t value; };

void fl_events_GeolocationEvent_latitudeSet(Target_142227fb0* target, const Source_142227fb0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142227fb0

// @f4 0x142227fb0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::levelGet   as3_obj_events_statusevent.cpp:73
namespace f4m_142227fc0 {
// src: PC_PDB_2019 0x142227fc0
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct StatusEvent : Event {
    ASString Code;
    ASString Level;
    void levelGet(ASString& result);
};
void StatusEvent::levelGet(ASString& result) {
    ASStringNode* n = Level.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace f4m_142227fc0

// @f4 0x142227ff0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::levelSet   as3_obj_events_statusevent.cpp:80
namespace f4m_142228000 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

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
    };

    class StatusEvent : public Event
    {
    public:
        void levelSet(Value const& result, ASString const& value);

        ASString Code;
        ASString Level;
    };

    // src: PC_PDB_2019 0x142228000
    void StatusEvent::levelSet(Value const& result, ASString const& value)
    {
        Level = value;
    }
} } } } }
}   // namespace f4m_142228000

// @f4 0x142228020
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localXGet   as3_obj_events_gestureevent.cpp:148
namespace f4m_142228030 {
namespace Scaleform {
template <class T> inline T TwipsToPixels(T x) { return T(x * 0.05); }
namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class GestureEvent {
public:
    char pad[0x68];
    double LocalX;
    void localXGet(double& result);
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228030
void GestureEvent::localXGet(double& result)
{
    InitLocalCoords();
    result = TwipsToPixels(LocalX);
}
}}}}}
}   // namespace f4m_142228030

// @f4 0x142228060
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localXGet   as3_obj_events_mouseevent.cpp:196
namespace f4m_142228070 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property getter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXGet(double& result)
{
    result = localX * 0.05;   // twips to pixels
}

}
}
}
}
}
}   // namespace f4m_142228070

// @f4 0x142228080
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localXGet   as3_obj_events_touchevent.cpp:204
namespace f4m_142228090 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_events
				{
					class TouchEvent
					{
					public:
						void localXGet(double& result);

					protected:
						void InitLocalCoords();

					public:
						uint8_t unk00[0x70];
						double LocalX;  // 70
					};

					// src: PC_PDB_2019 0x142228090
					void TouchEvent::localXGet(double& result)
					{
						InitLocalCoords();
						result = LocalX * 0.05;
					}
				}
			}
		}
	}
}
}   // namespace f4m_142228090

// @f4 0x1422280c0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localXSet   as3_obj_events_gestureevent.cpp:156
namespace f4m_1422280d0 {
// src: PC_PDB_2019 0x1422280d0
// GFx AS3 GestureEvent: setter for the local X coordinate, which the event stores in twips.
// The 2019 PDB names the twin TouchEvent::localXSet; this build's function is GestureEvent's
// (it calls GestureEvent::InitLocalCoords and writes LocalX at +0x68).

namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value; only passed by reference here.
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned long long Bonus;   // +0x08
    void* Data;                 // +0x10
};

namespace Instances { namespace fl_events {

// Event state shared by the AS3 event classes.
class Event
{
public:
    unsigned char State[0x60];
};

class GestureEvent : public Event
{
public:
    void InitLocalCoords();
    void localXSet(Value const& result, double value);

    bool AltKey;        // +0x60
    bool CtrlKey;       // +0x61
    bool ShiftKey;      // +0x62
    bool CommandKey;    // +0x63
    bool ControlKey;    // +0x64
    double LocalX;      // +0x68
};

void GestureEvent::localXSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalX = value * 20.0;
}

}}}}}
}   // namespace f4m_1422280d0

// @f4 0x1422280f0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localXSet   as3_obj_events_mouseevent.cpp:203
namespace f4m_142228100 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXSet(const Value&, double value)
{
    localX = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228100

// @f4 0x142228100
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localXSet   as3_obj_events_touchevent.cpp:212
namespace f4m_142228110 {
// src: PC_PDB_2019 0x142228110
// TouchEvent::localXSet: refresh the local coordinates, then store the value scaled to twips.
void fl_events_TouchEvent_InitLocalCoords(void *self);

void fl_events_TouchEvent_localXSet(char *self, const void *result, double value)
{
	fl_events_TouchEvent_InitLocalCoords(self);
	*reinterpret_cast<double *>(self + 0x70) = value * 20.0;
}
}   // namespace f4m_142228110

// @f4 0x142228130
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localYGet   as3_obj_events_gestureevent.cpp:164
namespace f4m_142228140 {
// src: PC_PDB_2019 0x142228140 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class GestureEvent
                    {
                    public:
                        void localYGet(double& result);
                        // src: PC_PDB_2019 0x142222370
                        void InitLocalCoords();

                        uint8_t unknown000[0x70];
                        double LocalY;
                    };

                    void GestureEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228140

// @f4 0x142228170
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localYGet   as3_obj_events_mouseevent.cpp:210
namespace f4m_142228180 {
struct Record_142228180 { unsigned char unknown[0x78]; double value; };

void fl_events_MouseEvent_localYGet(const Record_142228180* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228180

// @f4 0x142228190
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localYGet   as3_obj_events_touchevent.cpp:220
namespace f4m_1422281a0 {
// src: PC_PDB_2019 0x1422281a0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void localYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x78];
                        double LocalY;
                    };

                    void TouchEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422281a0

// @f4 0x1422281d0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::localYSet   as3_obj_events_gestureevent.cpp:172
namespace f4m_1422281e0 {
// Scaleform AS3 event objects live in the player's action-script object heap.
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An action-script value: a flag word, an 8-byte bonus slot and an 8-byte payload.
class Value
{
public:
    unsigned Flags;             // 0x00
    unsigned unk04;             // 0x04
    unsigned long long Bonus;   // 0x08
    unsigned long long v;       // 0x10
};

namespace Instances {
namespace fl_events {

// Gesture events own the helper that fills in the local coordinates from the
// stage coordinates; touch events call it instead of duplicating the maths.
class GestureEvent
{
public:
    void InitLocalCoords();
};

// src: PC_PDB_2019 0x1422281e0
class TouchEvent
{
public:
    unsigned long long unk00;   // 0x00
    unsigned long long unk08;   // 0x08
    unsigned long long unk10;   // 0x10
    unsigned long long unk18;   // 0x18
    unsigned long long unk20;   // 0x20
    unsigned long long unk28;   // 0x28
    unsigned long long unk30;   // 0x30
    unsigned long long unk38;   // 0x38
    unsigned long long unk40;   // 0x40
    unsigned long long unk48;   // 0x48
    unsigned long long unk50;   // 0x50
    unsigned long long unk58;   // 0x58
    unsigned long long unk60;   // 0x60
    unsigned long long unk68;   // 0x68
    double LocalY;              // 0x70
    double unk78;               // 0x78
    double unk80;               // 0x80
    double unk88;               // 0x88
    double unk90;               // 0x90
    double unk98;               // 0x98
    unsigned long long unkA0;   // 0xA0
    long TouchPointID;          // 0xA8
    bool PrimaryPoint;          // 0xAC
    bool LocalInitialized;      // 0xAD

    void localYSet(Value const& result, double value);
};

void TouchEvent::localYSet(Value const& result, double value)
{
    // Both classes derive from Event, so the shared helper operates on this object.
    reinterpret_cast<GestureEvent*>(this)->InitLocalCoords();

    // Action script works in pixels, the event records twips.
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422281e0

// @f4 0x142228200
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::localYSet   as3_obj_events_mouseevent.cpp:217
namespace f4m_142228210 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    double localY;
};

// src: STRING "localY" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localYSet(const Value&, double value)
{
    localY = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace f4m_142228210

// @f4 0x142228210
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localYSet   as3_obj_events_touchevent.cpp:228
namespace f4m_142228220 {
// src: PC_PDB_2019 0x142228220
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::fl_events_TouchEvent_localYSet
// The setter refreshes the cached local coordinates, then stores the Y value
// converted to twips (20 twips per pixel).

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    uint8_t pad[32];
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void fl_events_TouchEvent_localYSet(Value const& result, double value);

protected:
    void InitLocalCoords();

private:
    uint8_t pad[0x78];
    double LocalY;
};

void TouchEvent::fl_events_TouchEvent_localYSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142228220

// @f4 0x142228240
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::longitudeGet   as3_obj_events_geolocationevent.cpp:137
namespace f4m_142228250 {
struct Record_142228250
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_longitudeGet(const Record_142228250* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228250

// @f4 0x142228250
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::longitudeSet   as3_obj_events_geolocationevent.cpp:144
namespace f4m_142228260 {
struct Source_142228260 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142228260 { unsigned char unknown[0x68]; uint64_t value; };

void fl_events_GeolocationEvent_longitudeSet(Target_142228260* target, const Source_142228260* source)
{
    target->value = source->value;
}
}   // namespace f4m_142228260

// @f4 0x142228260
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetXGet   as3_obj_events_transformgestureevent.cpp:73
namespace f4m_142228270 {
// src: PC_PDB_2019 0x142228270 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TransformGestureEvent
                    {
                    public:
                        void offsetXGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222c50
                        void InitLocalCoords();

                        uint8_t unknown000[0xa0];
                        double LocalOffsetX;
                    };

                    void TransformGestureEvent::offsetXGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalOffsetX * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228270

// @f4 0x1422282a0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetXSet   as3_obj_events_transformgestureevent.cpp:81
namespace f4m_1422282b0 {
struct Object_1422282b0
{
    uint8_t unk00[0xa0];             
    double unkA0;                    
};

void fl_events_TransformGestureEvent_InitLocalCoords(Object_1422282b0* object, double x, double y);

void fl_events_TransformGestureEvent_offsetXSet(Object_1422282b0* object, double x, double y)
{
    fl_events_TransformGestureEvent_InitLocalCoords(object, x, y);
    object->unkA0 = y * 20.0;
}
}   // namespace f4m_1422282b0

// @f4 0x1422282e0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetYGet   as3_obj_events_transformgestureevent.cpp:89
namespace f4m_1422282f0 {
struct AnimationState_1422282f0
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
    uint64_t unka0;  
    double value;    
};

void fl_events_TransformGestureEvent_InitLocalCoords(AnimationState_1422282f0* state, double* out);

void fl_events_TransformGestureEvent_offsetYGet(AnimationState_1422282f0* state, double* out)
{
    fl_events_TransformGestureEvent_InitLocalCoords(state, out);
    *out = state->value * 0.05;
}
}   // namespace f4m_1422282f0

// @f4 0x142228320
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::offsetYSet   as3_obj_events_transformgestureevent.cpp:97
namespace f4m_142228330 {
struct State_142228330
{
    uint8_t unk00[0xa8];         
    double unkA8;                
};

void fl_events_TransformGestureEvent_InitLocalCoords(State_142228330* state, float weight, double seconds);

void fl_events_TransformGestureEvent_offsetYSet(State_142228330* state, float weight, double seconds)
{
    fl_events_TransformGestureEvent_InitLocalCoords(state, weight, seconds);
    state->unkA8 = seconds * 20.0;
}
}   // namespace f4m_142228330

// @f4 0x142228360
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::phaseGet   as3_obj_events_gestureevent.cpp:180
namespace f4m_142228370 {
extern "C" {
extern const char* phases[];
void* GFx_ASStringManager_CreateConstStringNode(void* creator, const char* name, size_t length, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint64_t unk00;
    void* manager;
    uint64_t unk10;
    int32_t refCount;
};

struct ASStringManager
{
    uint64_t unk00[13];
    ASStringNode emptyNode;
    uint64_t unk88[48];
    void* creator;
};

struct ASStringManagerHolder
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringManager* manager;
};

struct ASStringData
{
    uint64_t unk00[16];
    ASStringManagerHolder* holder;
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 { namespace Instances { namespace fl_events {

class GestureEvent
{
    uint64_t unk00[5];
    ASStringData* data;
    uint64_t unk30[11];
    int32_t phase;

public:
    void phaseGet(ASString& result);
};

// src: PC_PDB_2019 0x142228370
void GestureEvent::phaseGet(ASString& result)
{
    const char* name = phases[static_cast<int64_t>(phase)];
    if (name != 0)
    {
        void* creator = data->holder->manager->creator;
        size_t length = strlen(name);
        ASStringNode* node = static_cast<ASStringNode*>(GFx_ASStringManager_CreateConstStringNode(creator, name, length, 0));
        node->refCount += 2;
        ASStringNode* oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
        if (--node->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        ASStringNode* oldNode = result.node;
        ASStringManager* mgr = static_cast<ASStringManager*>(oldNode->manager);
        ASStringNode* node = &mgr->emptyNode;
        ++node->refCount;
        oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
    }
}

}}} }}
}   // namespace f4m_142228370

// @f4 0x142228410
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::phaseSet   as3_obj_events_gestureevent.cpp:193
namespace f4m_142228420 {
struct ASStringManager { char unk00[0x68]; char emptyNode[1]; };
struct ASStringNode { const char* pData; ASStringManager* pManager; };
struct ASString { ASStringNode* pNode; };
class GestureEvent
{
public:
    char unk00[0x88];
    int Phase;
    void fl_events_GestureEvent_phaseSet(const void* result, const ASString& value);
};
// src: PC_PDB_2019 0x142228420
void GestureEvent::fl_events_GestureEvent_phaseSet(const void* result, const ASString& value)
{
    ASStringNode* n = value.pNode;
    if ((char*)n == (char*)n->pManager + 0x68) { Phase = 0; return; }
    const char* s = n->pData;
    if (!strcmp(s, "all")) Phase = 1;
    else if (!strcmp(s, "begin")) Phase = 2;
    else if (!strcmp(s, "end")) Phase = 3;
    else if (!strcmp(s, "update")) Phase = 4;
    else Phase = 0;
}
}   // namespace f4m_142228420

// @f4 0x142228500
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::pressureGet   as3_obj_events_touchevent.cpp:236
namespace f4m_142228510 {
// src: PC_PDB_2019 0x142228510
//
// TouchEvent::pressureGet: hands the event's pressure value to the caller's
// out parameter. The event's base classes are not modelled here, so the value is
// reached by the offset it sits at.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class TouchEvent
{
public:
	void pressureGet(double& result);
};

void TouchEvent::pressureGet(double& result)
{
	double* pPressure = (double*)((char*)this + 0xa0);
	result = *pPressure;
}
}
}
}
}
}
}   // namespace f4m_142228510

// @f4 0x142228510
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::pressureSet   as3_obj_events_touchevent.cpp:243
namespace f4m_142228520 {
struct Transform_142228520
{
    uint8_t unk00[0xa0];   
    double value;          
};

void fl_events_TouchEvent_pressureSet(Transform_142228520* self, double unused, double value)
{
    self->value = value;
}
}   // namespace f4m_142228520

// @f4 0x142228520
// Scaleform::GFx::AS3::Instances::fl_events::Event::preventDefault   as3_obj_events_event.cpp:189
namespace f4m_142228530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

namespace Instances { namespace fl_events {

struct Event
{
    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

void fl_events_Event_preventDefault(Scaleform::GFx::AS3::Instances::fl_events::Event* object, const Scaleform::GFx::AS3::Value& result)
{
    if ((object->flags & 2) != 0)
        object->flags |= 4;
}
}   // namespace f4m_142228530

// @f4 0x142228530
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::relatedObjectGet   as3_obj_events_focusevent.cpp:152
namespace f4m_142228540 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_FocusEvent_relatedObjectGet(void*, Object*);

void* fl_events_FocusEvent_relatedObjectGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_FocusEvent_relatedObjectGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142228540

// @f4 0x142228550
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::relatedObjectGet   as3_obj_events_focusevent.cpp:96
namespace f4m_142228560 {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct FocusEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void fl_events_FocusEvent_relatedObjectGet(SPtr& result);
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(InteractiveObject*);

void FocusEvent::fl_events_FocusEvent_relatedObjectGet(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                AS3_RefCountBaseGC_ReleaseInternal(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace f4m_142228560

// @f4 0x1422285d0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::relatedObjectGet   as3_obj_events_mouseevent.cpp:338
namespace f4m_1422285e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_MouseEvent_relatedObjectGet(void*, Object*);

void* fl_events_MouseEvent_relatedObjectGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_MouseEvent_relatedObjectGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422285e0

// @f4 0x1422285f0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::relatedObjectGet   as3_obj_events_mouseevent.cpp:224
namespace f4m_142228600 {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct FocusEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void fl_events_FocusEvent_relatedObjectGet(SPtr& result);
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(InteractiveObject*);

void FocusEvent::fl_events_FocusEvent_relatedObjectGet(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                AS3_RefCountBaseGC_ReleaseInternal(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace f4m_142228600

// @f4 0x142228670
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::relatedObjectGet   as3_obj_events_touchevent.cpp:387
namespace f4m_142228680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_events_TouchEvent_relatedObjectGet(void*, Object*);

void* fl_events_TouchEvent_relatedObjectGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_events_TouchEvent_relatedObjectGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142228680

// @f4 0x142228690
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::relatedObjectGet   as3_obj_events_touchevent.cpp:250
namespace f4m_1422286a0 {
struct RefCounted_1422286a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_1422286a0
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
    RefCounted_1422286a0* ptr;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1422286a0* object);

void fl_events_TouchEvent_relatedObjectGet(Holder_1422286a0* holder, RefCounted_1422286a0** target)
{
    RefCounted_1422286a0* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_1422286a0* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_1422286a0* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_1422286a0*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_1422286a0

// @f4 0x142228710
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::relatedObjectSet   as3_obj_events_focusevent.cpp:103
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228720 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228720 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void fl_events_FocusEvent_relatedObjectSet(Binding_142228720* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228720
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228720
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::relatedObjectSet   as3_obj_events_mouseevent.cpp:230
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228730 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228730 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void fl_events_MouseEvent_relatedObjectSet(Binding_142228730* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228730
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228730
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::relatedObjectSet   as3_obj_events_touchevent.cpp:257
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace f4m_142228740 {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding_142228740 { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void fl_events_TouchEvent_relatedObjectSet(Binding_142228740* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace f4m_142228740
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228740
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::removeEventListener   as3_obj_events_eventdispatcher.cpp:310
namespace f4m_142228750 {
struct Container_142224b70;

struct Context_142228750;
struct Element_142228750;
struct Object2_142228750;
struct Region_142228750;
struct State_142228750;

int64_t Scaleform_HashSetBase_findIndexCore(Region_142228750** slots, Context_142228750* context, uint64_t mask);
bool AS3_Value_IsValidWeakRef(uint64_t* value);
bool GFx_AS3_StrictEqual(uint64_t* value, void* arg);
void Scaleform_ArrayBase_RemoveAt(Container_142224b70*,uint64_t);
void fl_events_EventDispatcher_OnRemoveEventListener(State_142228750* state, Context_142228750* context, bool flag, uint64_t count);

struct Filter_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint32_t unk18;    
    uint32_t flags;    
};

struct Context_142228750 {
    Filter_142228750* filter;    
};

struct Element_142228750 {
    uint64_t unk00;    
    uint64_t field08;  
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
};

struct Object2_142228750 {
    Element_142228750* elements;    
    uint64_t count;                 
};

struct Object_142228750 {
    uint64_t unk00;                   
    Object2_142228750* collection; 
    uint64_t unk10;                   
};

struct Region_142228750 {
    uint64_t unk00;               
    uint64_t mask;                
    uint64_t unk10;               
    Object_142228750 entries[1];   
};

struct State_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    Region_142228750** slots;    
};

void fl_events_EventDispatcher_removeEventListener(State_142228750* state, void* unused, Context_142228750* context, void* arg4, bool flag)
{
    Region_142228750** slot = state->slots;
    if (!slot)
        return;
    if (!flag)
        ++slot;
    Region_142228750* region = *slot;
    if (!region)
        return;

    uint64_t mask = context->filter->flags & region->mask;
    int64_t index = Scaleform_HashSetBase_findIndexCore(slot, context, mask);
    if (index < 0)
        return;

    Object_142228750* entry = &region->entries[index];
    if (!entry)
        return;
    Object2_142228750** slot2 = &entry->collection;
    if (!slot2)
        return;
    Object2_142228750* collection = *slot2;

    uint64_t count = collection->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        Element_142228750* element = &collection->elements[i];
        if (AS3_Value_IsValidWeakRef(&element->field08) && GFx_AS3_StrictEqual(&element->field08, arg4))
        {
            Scaleform_ArrayBase_RemoveAt((Container_142224b70*)collection, i);
            fl_events_EventDispatcher_OnRemoveEventListener(state, context, flag, collection->count);
            break;
        }
    }
}
}   // namespace f4m_142228750

// @f4 0x142228860
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::rotationGet   as3_obj_events_transformgestureevent.cpp:105
namespace f4m_142228870 {
struct Record_142228870
{
    unsigned char unknown[0xc0];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_rotationGet(const Record_142228870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228870

// @f4 0x142228870
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::rotationSet   as3_obj_events_transformgestureevent.cpp:112
namespace f4m_142228880 {
struct Record_142228880
{
    unsigned char unknown[0xc0];
    double value;
};

void fl_events_TransformGestureEvent_rotationSet(Record_142228880* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142228880

// @f4 0x142228880
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleXGet   as3_obj_events_transformgestureevent.cpp:119
namespace f4m_142228890 {
struct Record_142228890
{
    unsigned char unknown[0xb0];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_scaleXGet(const Record_142228890* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228890

// @f4 0x142228890
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleXSet   as3_obj_events_transformgestureevent.cpp:126
namespace f4m_1422288a0 {
struct Record_1422288a0
{
    unsigned char unknown[0xb0];
    double value;
};

void fl_events_TransformGestureEvent_scaleXSet(Record_1422288a0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288a0

// @f4 0x1422288a0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleYGet   as3_obj_events_transformgestureevent.cpp:133
namespace f4m_1422288b0 {
struct Record_1422288b0
{
    unsigned char unknown[0xb8];
    unsigned __int64 value;
};

void fl_events_TransformGestureEvent_scaleYGet(const Record_1422288b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422288b0

// @f4 0x1422288b0
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::scaleYSet   as3_obj_events_transformgestureevent.cpp:140
namespace f4m_1422288c0 {
struct Record_1422288c0
{
    unsigned char unknown[0xb8];
    double value;
};

void fl_events_TransformGestureEvent_scaleYSet(Record_1422288c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422288c0

// @f4 0x142228a10
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::shiftKeyGet   as3_obj_events_focusevent.cpp:110
namespace f4m_142228a20 {
struct Record_142228a20
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_FocusEvent_shiftKeyGet(const Record_142228a20* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a20

// @f4 0x142228a20
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::shiftKeyGet   as3_obj_events_gestureevent.cpp:211
namespace f4m_142228a30 {
struct Record_142228a30
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_GestureEvent_shiftKeyGet(const Record_142228a30* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a30

// @f4 0x142228a30
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::shiftKeyGet   as3_obj_events_keyboardevent.cpp:183
namespace f4m_142228a40 {
struct Record_142228a40
{
    unsigned char unknown[0x72];
    unsigned char value;
};

void fl_events_KeyboardEvent_shiftKeyGet(const Record_142228a40* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142228a40

// @f4 0x142228a40
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::shiftKeyGet   as3_obj_events_mouseevent.cpp:237
namespace f4m_142228a50 {
struct Record_142228a50
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void fl_events_MouseEvent_shiftKeyGet(const Record_142228a50* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a50

// @f4 0x142228a50
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::shiftKeyGet   as3_obj_events_touchevent.cpp:264
namespace f4m_142228a60 {
struct Record_142228a60
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_TouchEvent_shiftKeyGet(const Record_142228a60* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142228a60

// @f4 0x142228a60
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::shiftKeySet   as3_obj_events_focusevent.cpp:117
namespace f4m_142228a70 {
struct Record_142228a70
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_events_FocusEvent_shiftKeySet(Record_142228a70* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a70

// @f4 0x142228a70
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::shiftKeySet   as3_obj_events_gestureevent.cpp:218
namespace f4m_142228a80 {
struct Record_142228a80
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_GestureEvent_shiftKeySet(Record_142228a80* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228a80

// @f4 0x142228a80
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::shiftKeySet   as3_obj_events_keyboardevent.cpp:189
namespace f4m_142228a90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ShiftKey = 0x01 };

    void shiftKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "shiftKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::shiftKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ShiftKey;
    else
        flags &= ~Flag_ShiftKey;
}

}
}
}
}
}
}   // namespace f4m_142228a90

// @f4 0x142228a90
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::shiftKeySet   as3_obj_events_mouseevent.cpp:244
namespace f4m_142228aa0 {
struct Record_142228aa0
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void fl_events_MouseEvent_shiftKeySet(Record_142228aa0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228aa0

// @f4 0x142228aa0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::shiftKeySet   as3_obj_events_touchevent.cpp:271
namespace f4m_142228ab0 {
struct Record_142228ab0
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void fl_events_TouchEvent_shiftKeySet(Record_142228ab0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142228ab0

// @f4 0x142228ab0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeXGet   as3_obj_events_touchevent.cpp:278
namespace f4m_142228ac0 {
struct Object_142228ac0 {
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
    double value;     
};

void fl_events_TouchEvent_InitLocalCoords(Object_142228ac0* self);

void fl_events_TouchEvent_sizeXGet(Object_142228ac0* self, double* out)
{
    fl_events_TouchEvent_InitLocalCoords(self);
    double value = self->value;
    value *= 0.05;
    *out = value;
}
}   // namespace f4m_142228ac0

// @f4 0x142228af0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeXSet   as3_obj_events_touchevent.cpp:286
namespace f4m_142228b00 {
// src: PC_PDB_2019 0x142228b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void sizeXSet(const Value& result, double value);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x80];
                        double SizeX;
                    };

                    void TouchEvent::sizeXSet(const Value& result, double value)
                    {
                        InitLocalCoords();
                        SizeX = value * 20.0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228b00

// @f4 0x142228b30
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeYGet   as3_obj_events_touchevent.cpp:294
namespace f4m_142228b40 {
struct StatValueHolder_142228b40 {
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
    double value;   
};

void fl_events_TouchEvent_InitLocalCoords(StatValueHolder_142228b40* self, double* out);

void fl_events_TouchEvent_sizeYGet(StatValueHolder_142228b40* self, double* out)
{
    fl_events_TouchEvent_InitLocalCoords(self, out);
    *out = self->value * 0.05;
}
}   // namespace f4m_142228b40

// @f4 0x142228b70
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::sizeYSet   as3_obj_events_touchevent.cpp:302
namespace f4m_142228b80 {
namespace Scaleform {
template <class T> inline T PixelsToTwips(T x) { return T(x * 20); }
namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class TouchEvent {
public:
    char pad[0x88];
    double SizeY;
    void sizeYSet(const Value& result, double value);
protected:
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228b80
void TouchEvent::sizeYSet(const Value& result, double value)
{
    InitLocalCoords();
    SizeY = PixelsToTwips(value);
}
}}}}}
}   // namespace f4m_142228b80

// @f4 0x142228bb0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::speedGet   as3_obj_events_geolocationevent.cpp:151
namespace f4m_142228bc0 {
struct Record_142228bc0
{
    unsigned char unknown[0x88];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_speedGet(const Record_142228bc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142228bc0

// @f4 0x142228bc0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::speedSet   as3_obj_events_geolocationevent.cpp:158
namespace f4m_142228bd0 {
struct Source_142228bd0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_142228bd0 { unsigned char unknown[0x88]; uint64_t value; };

void fl_events_GeolocationEvent_speedSet(Target_142228bd0* target, const Source_142228bd0* source)
{
    target->value = source->value;
}
}   // namespace f4m_142228bd0

// @f4 0x142228bd0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::stageXGet   as3_obj_events_gestureevent.cpp:225
namespace f4m_142228be0 {
struct Record_142228be0 { unsigned char unknown[0x78]; double value; };

void fl_events_GestureEvent_stageXGet(const Record_142228be0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228be0

// @f4 0x142228d40
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::stageXGet   as3_obj_events_touchevent.cpp:310
namespace f4m_142228d50 {
struct Record_142228d50 { unsigned char unknown[0x90]; double value; };

void fl_events_TouchEvent_stageXGet(const Record_142228d50* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d50

// @f4 0x142228d60
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::stageYGet   as3_obj_events_gestureevent.cpp:232
namespace f4m_142228d70 {
struct Record_142228d70 { unsigned char unknown[0x80]; double value; };

void fl_events_GestureEvent_stageYGet(const Record_142228d70* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228d70

// @f4 0x142228ed0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::stageYGet   as3_obj_events_touchevent.cpp:317
namespace f4m_142228ee0 {
struct Record_142228ee0 { unsigned char unknown[0x98]; double value; };

void fl_events_TouchEvent_stageYGet(const Record_142228ee0* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142228ee0

// @f4 0x142228ef0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::statusGet   as3_obj_events_applifecycleevent.cpp:52
namespace f4m_142228f00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances { namespace fl { class Object; } }
class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_FirstObject = 12, Kind_LastObject = 15 };

    bool IsObject() const
    {
        const uint32_t kind = flags & Kind_Mask;
        return kind >= Kind_FirstObject && kind <= Kind_LastObject;
    }
    Instances::fl::Object* GetObject() const { return pObject; }

    uint32_t flags;
    uint64_t unk08;
    Instances::fl::Object* pObject;     // 0x10
    uint64_t unk18;
};

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class AppLifecycleEvent
{
public:
    void statusGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    Value status;
};

// src: STRING "status" (property getter of the ActionScript class flash.events.AppLifecycleEvent)
void AppLifecycleEvent::statusGet(SPtr<fl::Object>& result)
{
    if (status.IsObject())
        result.SetPtr(status.GetObject());
}

}
}
}
}
}
}   // namespace f4m_142228f00

// @f4 0x142228f10
// Scaleform::GFx::AS3::Instances::fl_events::Event::stopImmediatePropagation   as3_obj_events_event.cpp:197
namespace f4m_142228f20 {
struct Record_142228f20
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_stopImmediatePropagation(Record_142228f20* self)
{
    self->value |= 0x10;
}
}   // namespace f4m_142228f20

// @f4 0x142228f20
// Scaleform::GFx::AS3::Instances::fl_events::Event::stopPropagation   as3_obj_events_event.cpp:204
namespace f4m_142228f30 {
struct Record_142228f30
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void fl_events_Event_stopPropagation(Record_142228f30* self)
{
    self->value |= 8;
}
}   // namespace f4m_142228f30

// @f4 0x142228f30
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalXGet   as3_obj_events_pressandtapgestureevent.cpp:65
namespace f4m_142228f40 {
void fl_events_PressAndTapGestureEvent_InitLocalCoords(void* object, double* out);

struct DoubleValueObject_142228f40 {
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
    double value;     
};

void fl_events_PressAndTapGestureEvent_tapLocalXGet(DoubleValueObject_142228f40* object, double* out)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(object, out);
    *out = object->value * 0.05;
}
}   // namespace f4m_142228f40

// @f4 0x142228f70
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalXSet   as3_obj_events_pressandtapgestureevent.cpp:73
namespace f4m_142228f80 {
struct Object_142228f80 {
    uint8_t unk00[0x90];                      
    double unk90;                             
};

void fl_events_PressAndTapGestureEvent_InitLocalCoords(Object_142228f80* obj, uint32_t arg2, double value);

void fl_events_PressAndTapGestureEvent_tapLocalXSet(Object_142228f80* obj, uint32_t arg2, double value)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(obj, arg2, value);
    obj->unk90 = value * 20.0;
}
}   // namespace f4m_142228f80

// @f4 0x142228fb0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalYGet   as3_obj_events_pressandtapgestureevent.cpp:81
namespace f4m_142228fc0 {
// src: PC_PDB_2019 0x142228fc0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class PressAndTapGestureEvent
                    {
                    public:
                        void tapLocalYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x1422225d0
                        void InitLocalCoords();

                        uint8_t unknown000[0x98];
                        double TapLocalY;
                    };

                    void PressAndTapGestureEvent::tapLocalYGet(double& result)
                    {
                        InitLocalCoords();
                        result = TapLocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142228fc0

// @f4 0x142228ff0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapLocalYSet   as3_obj_events_pressandtapgestureevent.cpp:89
namespace f4m_142229000 {
extern double DAT_142eb4330;

struct Object_142229000 {
    uint8_t unk00[0x98]; 
    double value;        
};

void fl_events_PressAndTapGestureEvent_InitLocalCoords(Object_142229000* self, double first, double second);

void fl_events_PressAndTapGestureEvent_tapLocalYSet(Object_142229000* self, double first, double second)
{
    fl_events_PressAndTapGestureEvent_InitLocalCoords(self, first, second);
    self->value = second * 20.0;
}
}   // namespace f4m_142229000

// @f4 0x142229030
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapStageXGet   as3_obj_events_pressandtapgestureevent.cpp:97
namespace f4m_142229040 {
struct Record_142229040 { unsigned char unknown[0xa0]; double value; };

void fl_events_PressAndTapGestureEvent_tapStageXGet(const Record_142229040* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229040

// @f4 0x142229050
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::tapStageYGet   as3_obj_events_pressandtapgestureevent.cpp:104
namespace f4m_142229060 {
struct Record_142229060 { unsigned char unknown[0xa8]; double value; };

void fl_events_PressAndTapGestureEvent_tapStageYGet(const Record_142229060* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229060

// @f4 0x142229070
// Scaleform::GFx::AS3::Instances::fl_events::Event::targetGet   as3_obj_events_event.cpp:103
namespace f4m_142229080 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void targetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    fl::Object* target;
};

// src: STRING "target" (property getter of the ActionScript class flash.events.Event)
void Event::targetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(target);
}

}
}
}
}
}
}   // namespace f4m_142229080

// @f4 0x142229080
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::textGet   as3_obj_events_ioerrorevent.cpp:54
namespace f4m_142229090 {
// src: PC_PDB_2019 0x142229090
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct TextEvent : Event {
    char pad2[16];
    ASString Text;
    void textGet(ASString& result);
};
void TextEvent::textGet(ASString& result) {
    ASStringNode* n = Text.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace f4m_142229090

// @f4 0x1422290c0
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::textGet   as3_obj_events_textevent.cpp:54
namespace f4m_1422290d0 {
struct RefCounted_14222d0b0;

struct RefCounted_1422290d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1422290d0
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
    RefCounted_1422290d0* target;   
};
void GFx_ASStringNode_ReleaseNode(RefCounted_14222d0b0*);

void fl_events_TextEvent_textGet(Owner_1422290d0* owner, RefCounted_1422290d0** slot)
{
    RefCounted_1422290d0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1422290d0* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_14222d0b0*)previous);

    *slot = incoming;
}
}   // namespace f4m_1422290d0

// @f4 0x142229100
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::textSet   as3_obj_events_ioerrorevent.cpp:61
namespace f4m_142229110 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {
struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};
}}

namespace Scaleform { namespace GFx {
struct ASString
{
    ASStringNode* node;
};
}}

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value
{
};
}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
struct URLRequest
{
    uint8_t unknown000[0x70];
    Scaleform::GFx::ASStringNode* stringNode;
};
}}}}}

void fl_events_IOErrorEvent_textSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& source)
{
    Scaleform::GFx::ASStringNode* node = source.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace f4m_142229110

// @f4 0x142229130
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::textSet   as3_obj_events_textevent.cpp:61
namespace f4m_142229140 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void fl_events_TextEvent_textSet(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace f4m_142229140

// @f4 0x142229160
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::timestampGet   as3_obj_events_accelerometerevent.cpp:107
namespace f4m_142229170 {
struct Record_142229170
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void fl_events_AccelerometerEvent_timestampGet(const Record_142229170* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229170

// @f4 0x142229170
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::timestampGet   as3_obj_events_geolocationevent.cpp:165
namespace f4m_142229180 {
struct Record_142229180
{
    unsigned char unknown[0x98];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_timestampGet(const Record_142229180* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229180

// @f4 0x142229180
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::timestampSet   as3_obj_events_accelerometerevent.cpp:114
namespace f4m_142229190 {
struct Record_142229190
{
    unsigned char unknown[0x78];
    double value;
};

void fl_events_AccelerometerEvent_timestampSet(Record_142229190* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142229190

// @f4 0x142229190
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::timestampSet   as3_obj_events_geolocationevent.cpp:172
namespace f4m_1422291a0 {
struct Source_1422291a0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_1422291a0 { unsigned char unknown[0x98]; uint64_t value; };

void fl_events_GeolocationEvent_timestampSet(Target_1422291a0* target, const Source_1422291a0* source)
{
    target->value = source->value;
}
}   // namespace f4m_1422291a0

// @f4 0x14222a800
// Scaleform::GFx::AS3::Instances::fl_events::IMEEvent::toString   as3_obj_events_imeevent.cpp:55
namespace f4m_14222a810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_events_IMEEvent_toString()
{
}
}   // namespace f4m_14222a810

// @f4 0x14222c450
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::toString   as3_obj_events_timerevent.cpp:59
namespace f4m_14222c460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_Event_toString();

void fl_events_TimerEvent_toString(void)
{
    fl_events_Event_toString();
    return;
}
}   // namespace f4m_14222c460

// @f4 0x14222d080
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::touchPointIDGet   as3_obj_events_touchevent.cpp:324
namespace f4m_14222d090 {
struct Record_14222d090
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void fl_events_TouchEvent_touchPointIDGet(const Record_14222d090* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d090

// @f4 0x14222d090
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::touchPointIDSet   as3_obj_events_touchevent.cpp:331
namespace f4m_14222d0a0 {
struct Record_14222d0a0
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void fl_events_TouchEvent_touchPointIDSet(Record_14222d0a0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_14222d0a0

// @f4 0x14222d0a0
// Scaleform::GFx::AS3::Instances::fl_events::Event::typeGet   as3_obj_events_event.cpp:109
namespace f4m_14222d0b0 {
struct RefCounted_14222d0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_14222d0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_14222d0b0* target;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_14222d0b0* object);

void fl_events_Event_typeGet(Owner_14222d0b0* owner, RefCounted_14222d0b0** slot)
{
    RefCounted_14222d0b0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_14222d0b0* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_14222d0b0

// @f4 0x14222d0e0
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::updateAfterEvent   as3_obj_events_gestureevent.cpp:274
namespace f4m_14222d0f0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::GestureEvent::updateAfterEvent() is not implemented"
void GestureEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::GestureEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d0f0

// @f4 0x14222d110
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::updateAfterEvent   as3_obj_events_keyboardevent.cpp:227
namespace f4m_14222d120 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method KeyboardEvent::updateAfterEvent() is not implemented"
void KeyboardEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method KeyboardEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d120

// @f4 0x14222d140
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::updateAfterEvent   as3_obj_events_mouseevent.cpp:330
namespace f4m_14222d150 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::updateAfterEvent() is not implemented"
void MouseEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d150

// @f4 0x14222d170
// Scaleform::GFx::AS3::Instances::fl_events::TimerEvent::updateAfterEvent   as3_obj_events_timerevent.cpp:67
namespace f4m_14222d180 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TimerEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method TimerEvent::updateAfterEvent() is not implemented"
void TimerEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method TimerEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d180

// @f4 0x14222d1a0
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::updateAfterEvent   as3_obj_events_touchevent.cpp:379
namespace f4m_14222d1b0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::TouchEvent::updateAfterEvent() is not implemented"
void TouchEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::TouchEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14222d1b0

// @f4 0x14222d1d0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::verticalAccuracyGet   as3_obj_events_geolocationevent.cpp:179
namespace f4m_14222d1e0 {
struct Record_14222d1e0
{
    unsigned char unknown[0x80];
    unsigned __int64 value;
};

void fl_events_GeolocationEvent_verticalAccuracyGet(const Record_14222d1e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_14222d1e0

// @f4 0x14222d1e0
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::verticalAccuracySet   as3_obj_events_geolocationevent.cpp:186
namespace f4m_14222d1f0 {
struct Source_14222d1f0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_14222d1f0 { unsigned char unknown[0x80]; uint64_t value; };

void fl_events_GeolocationEvent_verticalAccuracySet(Target_14222d1f0* target, const Source_14222d1f0* source)
{
    target->value = source->value;
}
}   // namespace f4m_14222d1f0

// @f4 0x142b1b130
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b1b140 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b140

// @f4 0x142b1b170
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,2,double>::Method''   as3_obj_events_accelerometerevent.cpp:44
namespace f4m_142b1b180 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_AccelerometerEvent_accelerationYGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_10)();

void init_Method()
{
    AS3_ThunkFunc0_Method_10 = &Handler::fl_events_AccelerometerEvent_accelerationYGet;
}
}   // namespace f4m_142b1b180

// @f4 0x142b1b1a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,4,double>::Method''   as3_obj_events_accelerometerevent.cpp:46
namespace f4m_142b1b1b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_AccelerometerEvent_accelerationZGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_11)();

void init_Method_2()
{
    AS3_ThunkFunc0_Method_11 = &Handler::fl_events_AccelerometerEvent_accelerationZGet;
}
}   // namespace f4m_142b1b1b0

// @f4 0x142b1b1d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,6,double>::Method''   as3_obj_events_accelerometerevent.cpp:48
namespace f4m_142b1b1e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_AccelerometerEvent_timestampGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_12)();

void init_Method_3()
{
    AS3_ThunkFunc0_Method_12 = &Handler::fl_events_AccelerometerEvent_timestampGet;
}
}   // namespace f4m_142b1b1e0

// @f4 0x142b1b200
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >:   as3_obj_events_accelerometerevent.cpp:50
namespace f4m_142b1b210 {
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
    void fl_events_AccelerometerEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_13)();

// stores a pointer to member
void init_Method_4()
{
    AS3_ThunkFunc0_Method_13 = &PmfOwner::fl_events_AccelerometerEvent_clone;
}
}   // namespace f4m_142b1b210

// @f4 0x142b1b230
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,9,Scaleform::GFx::ASString>::Method''   as3_obj_events_accelerometerevent.cpp:51
namespace f4m_142b1b240 {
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
    void fl_events_AccelerometerEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_14)();

// stores a pointer to member
void init_Method_5()
{
    AS3_ThunkFunc0_Method_14 = &PmfOwner::fl_events_AccelerometerEvent_toString;
}
}   // namespace f4m_142b1b240

// @f4 0x142b1b260
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,0,double>::Method''   as3_obj_events_accelerometerevent.cpp:42
namespace f4m_142b1b270 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_AccelerometerEvent_accelerationXGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_15)();

void init_Method_6()
{
    AS3_ThunkFunc0_Method_15 = &Handler::fl_events_AccelerometerEvent_accelerationXGet;
}
}   // namespace f4m_142b1b270

// @f4 0x142b1b290
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::   as3_obj_events_applifecycleevent.cpp:36
namespace f4m_142b1b2a0 {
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
    void fl_events_AppLifecycleEvent_clone_2();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_16)();

// stores a pointer to member
void init_Method_7()
{
    AS3_ThunkFunc0_Method_16 = &PmfOwner::fl_events_AppLifecycleEvent_clone_2;
}
}   // namespace f4m_142b1b2a0

// @f4 0x142b1b2c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent,2,Scaleform::GFx::ASString>::Method''   as3_obj_events_applifecycleevent.cpp:37
namespace f4m_142b1b2d0 {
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
    void fl_events_AppLifecycleEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_17)();

// stores a pointer to member
void init_Method_8()
{
    AS3_ThunkFunc0_Method_17 = &PmfOwner::fl_events_AppLifecycleEvent_toString;
}
}   // namespace f4m_142b1b2d0

// @f4 0x142b1b2f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method   as3_obj_events_applifecycleevent.cpp:35
namespace f4m_142b1b300 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_AppLifecycleEvent_statusGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_18;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657f860()
{
    AS3_ThunkFunc0_Method_18 = &ScaleformInstance::fl_events_AppLifecycleEvent_statusGet;
}
}   // namespace f4m_142b1b300

// @f4 0x142b1b320
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method'   as3_obj_events_errorevent.cpp:36
namespace f4m_142b1b330 {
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
    void fl_events_ErrorEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_19)();

// stores a pointer to member
void init_Method_9()
{
    AS3_ThunkFunc0_Method_19 = &PmfOwner::fl_events_ErrorEvent_clone;
}
}   // namespace f4m_142b1b330

// @f4 0x142b1b350
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent,2,Scaleform::GFx::ASString>::Method''   as3_obj_events_errorevent.cpp:37
namespace f4m_142b1b360 {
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
    void fl_events_ErrorEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_20)();

// stores a pointer to member
void init_Method_10()
{
    AS3_ThunkFunc0_Method_20 = &PmfOwner::fl_events_ErrorEvent_toString;
}
}   // namespace f4m_142b1b360

// @f4 0x142b1b380
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent,0,long>::Method''   as3_obj_events_errorevent.cpp:35
namespace f4m_142b1b390 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_ErrorEvent_errorIDGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_21;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec10()
{
    AS3_ThunkFunc0_Method_21 = &ScaleformInstance::fl_events_ErrorEvent_errorIDGet;
}
}   // namespace f4m_142b1b390

// @f4 0x142b1b3b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,1,bool>::Method''   as3_obj_events_event.cpp:46
namespace f4m_142b1b3c0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_cancelableGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_22;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec50()
{
    AS3_ThunkFunc0_Method_22 = &ScaleformInstance::fl_events_Event_cancelableGet;
}
}   // namespace f4m_142b1b3c0

// @f4 0x142b1b3e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_events_event.cpp:47
namespace f4m_142b1b3f0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_currentTargetGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_23;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec60()
{
    AS3_ThunkFunc0_Method_23 = &ScaleformInstance::fl_events_Event_currentTargetGet;
}
}   // namespace f4m_142b1b3f0

// @f4 0x142b1b410
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,3,unsigned long>::Method''   as3_obj_events_event.cpp:48
namespace f4m_142b1b420 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_eventPhaseGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_24;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec70()
{
    AS3_ThunkFunc0_Method_24 = &ScaleformInstance::fl_events_Event_eventPhaseGet;
}
}   // namespace f4m_142b1b420

// @f4 0x142b1b440
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_events_event.cpp:49
namespace f4m_142b1b450 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_targetGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_25;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec80()
{
    AS3_ThunkFunc0_Method_25 = &ScaleformInstance::fl_events_Event_targetGet;
}
}   // namespace f4m_142b1b450

// @f4 0x142b1b470
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,5,Scaleform::GFx::ASString>::Method''   as3_obj_events_event.cpp:50
namespace f4m_142b1b480 {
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
    void fl_events_Event_typeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_26)();

// stores a pointer to member
void init_Method_11()
{
    AS3_ThunkFunc0_Method_26 = &PmfOwner::fl_events_Event_typeGet;
}
}   // namespace f4m_142b1b480

// @f4 0x142b1b4a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method''   as3_obj_events_event.cpp:51
namespace f4m_142b1b4b0 {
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
    void fl_events_Event_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_27)();

// stores a pointer to member
void init_Method_12()
{
    AS3_ThunkFunc0_Method_27 = &PmfOwner::fl_events_Event_clone;
}
}   // namespace f4m_142b1b4b0

// @f4 0x142b1b4d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,8,bool>::Method''   as3_obj_events_event.cpp:53
namespace f4m_142b1b4e0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_isDefaultPrevented(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_28;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ecc0()
{
    AS3_ThunkFunc0_Method_28 = &ScaleformInstance::fl_events_Event_isDefaultPrevented;
}
}   // namespace f4m_142b1b4e0

// @f4 0x142b1b500
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,9,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_event.cpp:54
namespace f4m_142b1b510 {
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
    void fl_events_Event_preventDefault();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_4)();

// stores a pointer to member
void init_Method_13()
{
    AS3_ThunkFunc0_Method_4 = &PmfOwner::fl_events_Event_preventDefault;
}
}   // namespace f4m_142b1b510

// @f4 0x142b1b530
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,10,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_event.cpp:55
namespace f4m_142b1b540 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_stopImmediatePropagation(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_5;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ece0()
{
    AS3_ThunkFunc0_Method_5 = &ScaleformInstance::fl_events_Event_stopImmediatePropagation;
}
}   // namespace f4m_142b1b540

// @f4 0x142b1b560
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,0,bool>::Method''   as3_obj_events_event.cpp:45
namespace f4m_142b1b570 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_bubblesGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_29;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ec40()
{
    AS3_ThunkFunc0_Method_29 = &ScaleformInstance::fl_events_Event_bubblesGet;
}
}   // namespace f4m_142b1b570

// @f4 0x142b1b590
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,11,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_event.cpp:56
namespace f4m_142b1b5a0 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void fl_events_Event_stopPropagation(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod AS3_ThunkFunc0_Method_7;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer14657ecf0()
{
    AS3_ThunkFunc0_Method_7 = &ScaleformInstance::fl_events_Event_stopPropagation;
}
}   // namespace f4m_142b1b5a0

// @f4 0x142b1b5c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::Event,12,Scaleform::GFx::ASString>::Method''   as3_obj_events_event.cpp:57
namespace f4m_142b1b5d0 {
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
    void fl_events_Event_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_30)();

// stores a pointer to member
void init_Method_14()
{
    AS3_ThunkFunc0_Method_30 = &PmfOwner::fl_events_Event_toString;
}
}   // namespace f4m_142b1b5d0

// @f4 0x142b1b5f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,2,unsigned long>::Method''   as3_obj_events_focusevent.cpp:45
namespace f4m_142b1b600 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_FocusEvent_keyCodeGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_31)();

void init_Method_15()
{
    AS3_ThunkFunc0_Method_31 = &Handler::fl_events_FocusEvent_keyCodeGet;
}
}   // namespace f4m_142b1b600

// @f4 0x142b1b620
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObjec   as3_obj_events_focusevent.cpp:47
namespace f4m_142b1b630 {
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
    void fl_events_FocusEvent_relatedObjectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_32)();

// stores a pointer to member
void init_Method_16()
{
    AS3_ThunkFunc0_Method_32 = &PmfOwner::fl_events_FocusEvent_relatedObjectGet;
}
}   // namespace f4m_142b1b630

// @f4 0x142b1b650
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,6,bool>::Method''   as3_obj_events_focusevent.cpp:49
namespace f4m_142b1b660 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_FocusEvent_shiftKeyGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_33)();

void init_Method_17()
{
    AS3_ThunkFunc0_Method_33 = &Handler::fl_events_FocusEvent_shiftKeyGet;
}
}   // namespace f4m_142b1b660

// @f4 0x142b1b680
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method'   as3_obj_events_focusevent.cpp:51
namespace f4m_142b1b690 {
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
    void fl_events_FocusEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_34)();

// stores a pointer to member
void init_Method_18()
{
    AS3_ThunkFunc0_Method_34 = &PmfOwner::fl_events_FocusEvent_clone;
}
}   // namespace f4m_142b1b690

// @f4 0x142b1b6b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,9,Scaleform::GFx::ASString>::Method''   as3_obj_events_focusevent.cpp:52
namespace f4m_142b1b6c0 {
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
    void fl_events_FocusEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_35)();

// stores a pointer to member
void init_Method_19()
{
    AS3_ThunkFunc0_Method_35 = &PmfOwner::fl_events_FocusEvent_toString;
}
}   // namespace f4m_142b1b6c0

// @f4 0x142b1b6e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,0,Scaleform::GFx::ASString>::Method''   as3_obj_events_focusevent.cpp:43
namespace f4m_142b1b6f0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_FocusEvent_directionGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_36)();

void init_Method_20()
{
    AS3_ThunkFunc0_Method_36 = &Handler::fl_events_FocusEvent_directionGet;
}
}   // namespace f4m_142b1b6f0

// @f4 0x142b1b710
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,2,double>::Method''   as3_obj_events_geolocationevent.cpp:52
namespace f4m_142b1b720 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_GeolocationEvent_headingGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_37)();

void init_Method_21()
{
    AS3_ThunkFunc0_Method_37 = &Handler::fl_events_GeolocationEvent_headingGet;
}
}   // namespace f4m_142b1b720

// @f4 0x142b1b740
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,4,double>::Method''   as3_obj_events_geolocationevent.cpp:54
namespace f4m_142b1b750 {
struct StaticDispatchReceiver_142b1b750State {};
struct StaticDispatchReceiver_142b1b750Target {};
class StaticDispatchReceiver_142b1b750 : public StaticDispatchReceiver_142b1b750State, public StaticDispatchReceiver_142b1b750Target {
public:
    void fl_events_GeolocationEvent_horizontalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b750::*AS3_ThunkFunc0_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_22() {
    AS3_ThunkFunc0_Method_38 = &StaticDispatchReceiver_142b1b750::fl_events_GeolocationEvent_horizontalAccuracyGet;
}
}   // namespace f4m_142b1b750

// @f4 0x142b1b770
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,6,double>::Method''   as3_obj_events_geolocationevent.cpp:56
namespace f4m_142b1b780 {
struct StaticDispatchReceiver_142b1b780State {};
struct StaticDispatchReceiver_142b1b780Target {};
class StaticDispatchReceiver_142b1b780 : public StaticDispatchReceiver_142b1b780State, public StaticDispatchReceiver_142b1b780Target {
public:
    void fl_events_GeolocationEvent_latitudeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b780::*AS3_ThunkFunc0_Method_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_23() {
    AS3_ThunkFunc0_Method_39 = &StaticDispatchReceiver_142b1b780::fl_events_GeolocationEvent_latitudeGet;
}
}   // namespace f4m_142b1b780

// @f4 0x142b1b7a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,8,double>::Method''   as3_obj_events_geolocationevent.cpp:58
namespace f4m_142b1b7b0 {
struct StaticDispatchReceiver_142b1b7b0State {};
struct StaticDispatchReceiver_142b1b7b0Target {};
class StaticDispatchReceiver_142b1b7b0 : public StaticDispatchReceiver_142b1b7b0State, public StaticDispatchReceiver_142b1b7b0Target {
public:
    void fl_events_GeolocationEvent_longitudeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b7b0::*AS3_ThunkFunc0_Method_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_24() {
    AS3_ThunkFunc0_Method_40 = &StaticDispatchReceiver_142b1b7b0::fl_events_GeolocationEvent_longitudeGet;
}
}   // namespace f4m_142b1b7b0

// @f4 0x142b1b7d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,10,double>::Method''   as3_obj_events_geolocationevent.cpp:60
namespace f4m_142b1b7e0 {
struct StaticDispatchReceiver_142b1b7e0State {};
struct StaticDispatchReceiver_142b1b7e0Target {};
class StaticDispatchReceiver_142b1b7e0 : public StaticDispatchReceiver_142b1b7e0State, public StaticDispatchReceiver_142b1b7e0Target {
public:
    void fl_events_GeolocationEvent_speedGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b7e0::*AS3_ThunkFunc0_Method_41)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_25() {
    AS3_ThunkFunc0_Method_41 = &StaticDispatchReceiver_142b1b7e0::fl_events_GeolocationEvent_speedGet;
}
}   // namespace f4m_142b1b7e0

// @f4 0x142b1b800
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,0,double>::Method''   as3_obj_events_geolocationevent.cpp:50
namespace f4m_142b1b810 {
struct StaticDispatchReceiver_142b1b810State {};
struct StaticDispatchReceiver_142b1b810Target {};
class StaticDispatchReceiver_142b1b810 : public StaticDispatchReceiver_142b1b810State, public StaticDispatchReceiver_142b1b810Target {
public:
    void fl_events_GeolocationEvent_altitudeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b810::*AS3_ThunkFunc0_Method_42)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_26() {
    AS3_ThunkFunc0_Method_42 = &StaticDispatchReceiver_142b1b810::fl_events_GeolocationEvent_altitudeGet;
}
}   // namespace f4m_142b1b810

// @f4 0x142b1b830
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::   as3_obj_events_geolocationevent.cpp:66
namespace f4m_142b1b840 {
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
    void fl_events_GeolocationEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_43)();

// stores a pointer to member
void init_Method_27()
{
    AS3_ThunkFunc0_Method_43 = &PmfOwner::fl_events_GeolocationEvent_clone;
}
}   // namespace f4m_142b1b840

// @f4 0x142b1b860
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,17,Scaleform::GFx::ASString>::Method''   as3_obj_events_geolocationevent.cpp:67
namespace f4m_142b1b870 {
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
    void fl_events_GeolocationEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_44)();

// stores a pointer to member
void init_Method_28()
{
    AS3_ThunkFunc0_Method_44 = &PmfOwner::fl_events_GeolocationEvent_toString;
}
}   // namespace f4m_142b1b870

// @f4 0x142b1b890
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,12,double>::Method''   as3_obj_events_geolocationevent.cpp:62
namespace f4m_142b1b8a0 {
struct StaticDispatchReceiver_142b1b8a0State {};
struct StaticDispatchReceiver_142b1b8a0Target {};
class StaticDispatchReceiver_142b1b8a0 : public StaticDispatchReceiver_142b1b8a0State, public StaticDispatchReceiver_142b1b8a0Target {
public:
    void fl_events_GeolocationEvent_timestampGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b8a0::*AS3_ThunkFunc0_Method_45)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_29() {
    AS3_ThunkFunc0_Method_45 = &StaticDispatchReceiver_142b1b8a0::fl_events_GeolocationEvent_timestampGet;
}
}   // namespace f4m_142b1b8a0

// @f4 0x142b1b8c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,14,double>::Method''   as3_obj_events_geolocationevent.cpp:64
namespace f4m_142b1b8d0 {
struct StaticDispatchReceiver_142b1b8d0State {};
struct StaticDispatchReceiver_142b1b8d0Target {};
class StaticDispatchReceiver_142b1b8d0 : public StaticDispatchReceiver_142b1b8d0State, public StaticDispatchReceiver_142b1b8d0Target {
public:
    void fl_events_GeolocationEvent_verticalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b8d0::*AS3_ThunkFunc0_Method_46)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_30() {
    AS3_ThunkFunc0_Method_46 = &StaticDispatchReceiver_142b1b8d0::fl_events_GeolocationEvent_verticalAccuracyGet;
}
}   // namespace f4m_142b1b8d0

// @f4 0x142b1b8f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,2,bool>::Method''   as3_obj_events_gestureevent.cpp:55
namespace f4m_142b1b900 {
struct StaticDispatchReceiver_142b1b900State {};
struct StaticDispatchReceiver_142b1b900Target {};
class StaticDispatchReceiver_142b1b900 : public StaticDispatchReceiver_142b1b900State, public StaticDispatchReceiver_142b1b900Target {
public:
    void fl_events_GestureEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b900::*AS3_ThunkFunc0_Method_47)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_31() {
    AS3_ThunkFunc0_Method_47 = &StaticDispatchReceiver_142b1b900::fl_events_GestureEvent_commandKeyGet;
}
}   // namespace f4m_142b1b900

// @f4 0x142b1b920
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,4,bool>::Method''   as3_obj_events_gestureevent.cpp:57
namespace f4m_142b1b930 {
struct StaticDispatchReceiver_142b1b930State {};
struct StaticDispatchReceiver_142b1b930Target {};
class StaticDispatchReceiver_142b1b930 : public StaticDispatchReceiver_142b1b930State, public StaticDispatchReceiver_142b1b930Target {
public:
    void fl_events_GestureEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b930::*AS3_ThunkFunc0_Method_48)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_32() {
    AS3_ThunkFunc0_Method_48 = &StaticDispatchReceiver_142b1b930::fl_events_GestureEvent_controlKeyGet;
}
}   // namespace f4m_142b1b930

// @f4 0x142b1b950
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,6,bool>::Method''   as3_obj_events_gestureevent.cpp:59
namespace f4m_142b1b960 {
struct StaticDispatchReceiver_142b1b960State {};
struct StaticDispatchReceiver_142b1b960Target {};
class StaticDispatchReceiver_142b1b960 : public StaticDispatchReceiver_142b1b960State, public StaticDispatchReceiver_142b1b960Target {
public:
    void fl_events_GestureEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b960::*AS3_ThunkFunc0_Method_49)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_33() {
    AS3_ThunkFunc0_Method_49 = &StaticDispatchReceiver_142b1b960::fl_events_GestureEvent_ctrlKeyGet;
}
}   // namespace f4m_142b1b960

// @f4 0x142b1b980
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,8,double>::Method''   as3_obj_events_gestureevent.cpp:61
namespace f4m_142b1b990 {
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
    void fl_events_GestureEvent_localXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_50)();

// stores a pointer to member
void init_Method_34()
{
    AS3_ThunkFunc0_Method_50 = &PmfOwner::fl_events_GestureEvent_localXGet;
}
}   // namespace f4m_142b1b990

// @f4 0x142b1b9b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,10,double>::Method''   as3_obj_events_gestureevent.cpp:63
namespace f4m_142b1b9c0 {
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
    void fl_events_GestureEvent_localYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_51)();

// stores a pointer to member
void init_Method_35()
{
    AS3_ThunkFunc0_Method_51 = &PmfOwner::fl_events_GestureEvent_localYGet;
}
}   // namespace f4m_142b1b9c0

// @f4 0x142b1b9e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,0,bool>::Method''   as3_obj_events_gestureevent.cpp:53
namespace f4m_142b1b9f0 {
struct StaticDispatchReceiver_142b1b9f0State {};
struct StaticDispatchReceiver_142b1b9f0Target {};
class StaticDispatchReceiver_142b1b9f0 : public StaticDispatchReceiver_142b1b9f0State, public StaticDispatchReceiver_142b1b9f0Target {
public:
    void fl_events_GestureEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1b9f0::*AS3_ThunkFunc0_Method_52)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_36() {
    AS3_ThunkFunc0_Method_52 = &StaticDispatchReceiver_142b1b9f0::fl_events_GestureEvent_altKeyGet;
}
}   // namespace f4m_142b1b9f0

// @f4 0x142b1ba10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,16,double>::Method''   as3_obj_events_gestureevent.cpp:69
namespace f4m_142b1ba20 {
struct StaticDispatchReceiver_142b1ba20State {};
struct StaticDispatchReceiver_142b1ba20Target {};
class StaticDispatchReceiver_142b1ba20 : public StaticDispatchReceiver_142b1ba20State, public StaticDispatchReceiver_142b1ba20Target {
public:
    void fl_events_GestureEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ba20::*AS3_ThunkFunc0_Method_53)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_37() {
    AS3_ThunkFunc0_Method_53 = &StaticDispatchReceiver_142b1ba20::fl_events_GestureEvent_stageXGet;
}
}   // namespace f4m_142b1ba20

// @f4 0x142b1ba40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,17,double>::Method''   as3_obj_events_gestureevent.cpp:70
namespace f4m_142b1ba50 {
struct StaticDispatchReceiver_142b1ba50State {};
struct StaticDispatchReceiver_142b1ba50Target {};
class StaticDispatchReceiver_142b1ba50 : public StaticDispatchReceiver_142b1ba50State, public StaticDispatchReceiver_142b1ba50Target {
public:
    void fl_events_GestureEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ba50::*AS3_ThunkFunc0_Method_54)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_38() {
    AS3_ThunkFunc0_Method_54 = &StaticDispatchReceiver_142b1ba50::fl_events_GestureEvent_stageYGet;
}
}   // namespace f4m_142b1ba50

// @f4 0x142b1ba70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Meth   as3_obj_events_gestureevent.cpp:71
namespace f4m_142b1ba80 {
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
    void fl_events_GestureEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_55)();

// stores a pointer to member
void init_Method_39()
{
    AS3_ThunkFunc0_Method_55 = &PmfOwner::fl_events_GestureEvent_clone;
}
}   // namespace f4m_142b1ba80

// @f4 0x142b1baa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,19,Scaleform::GFx::ASString>::Method''   as3_obj_events_gestureevent.cpp:72
namespace f4m_142b1bab0 {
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
    void fl_events_GestureEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_56)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc0_Method_56 = &PmfOwner::fl_events_GestureEvent_toString;
}
}   // namespace f4m_142b1bab0

// @f4 0x142b1bad0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,20,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_gestureevent.cpp:73
namespace f4m_142b1bae0 {
struct StaticDispatchReceiver_142b1bae0State {};
struct StaticDispatchReceiver_142b1bae0Target {};
class StaticDispatchReceiver_142b1bae0 : public StaticDispatchReceiver_142b1bae0State, public StaticDispatchReceiver_142b1bae0Target {
public:
    void fl_events_GestureEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver_142b1bae0::*AS3_ThunkFunc0_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_41() {
    AS3_ThunkFunc0_Method = &StaticDispatchReceiver_142b1bae0::fl_events_GestureEvent_updateAfterEvent;
}
}   // namespace f4m_142b1bae0

// @f4 0x142b1bb00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,12,Scaleform::GFx::ASString>::Method''   as3_obj_events_gestureevent.cpp:65
namespace f4m_142b1bb10 {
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
    void fl_events_GestureEvent_phaseGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_57)();

// stores a pointer to member
void init_Method_42()
{
    AS3_ThunkFunc0_Method_57 = &PmfOwner::fl_events_GestureEvent_phaseGet;
}
}   // namespace f4m_142b1bb10

// @f4 0x142b1bb30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,14,bool>::Method''   as3_obj_events_gestureevent.cpp:67
namespace f4m_142b1bb40 {
struct StaticDispatchReceiver_142b1bb40State {};
struct StaticDispatchReceiver_142b1bb40Target {};
class StaticDispatchReceiver_142b1bb40 : public StaticDispatchReceiver_142b1bb40State, public StaticDispatchReceiver_142b1bb40Target {
public:
    void fl_events_GestureEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bb40::*AS3_ThunkFunc0_Method_58)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_43() {
    AS3_ThunkFunc0_Method_58 = &StaticDispatchReceiver_142b1bb40::fl_events_GestureEvent_shiftKeyGet;
}
}   // namespace f4m_142b1bb40

// @f4 0x142b1bb60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent,1,Scaleform::GFx::ASString>::Method''   as3_obj_events_imeevent.cpp:34
namespace f4m_142b1bb70 {
struct StaticDispatchReceiver_142b1bb70State {};
struct StaticDispatchReceiver_142b1bb70Target {};
class StaticDispatchReceiver_142b1bb70 : public StaticDispatchReceiver_142b1bb70State, public StaticDispatchReceiver_142b1bb70Target {
public:
    void fl_events_IMEEvent_toString(void* event);
};

extern void (StaticDispatchReceiver_142b1bb70::*AS3_ThunkFunc0_Method_59)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_44() {
    AS3_ThunkFunc0_Method_59 = &StaticDispatchReceiver_142b1bb70::fl_events_IMEEvent_toString;
}
}   // namespace f4m_142b1bb70

// @f4 0x142b1bb90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method''   as3_obj_events_imeevent.cpp:33
namespace f4m_142b1bba0 {
struct StaticDispatchReceiver_142b1bba0State {};
struct StaticDispatchReceiver_142b1bba0Target {};
class StaticDispatchReceiver_142b1bba0 : public StaticDispatchReceiver_142b1bba0State, public StaticDispatchReceiver_142b1bba0Target {
public:
    void fl_events_IMEEvent_clone(void* event);
};

extern void (StaticDispatchReceiver_142b1bba0::*AS3_ThunkFunc0_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_45() {
    AS3_ThunkFunc0_Method_6 = &StaticDispatchReceiver_142b1bba0::fl_events_IMEEvent_clone;
}
}   // namespace f4m_142b1bba0

// @f4 0x142b1bbc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Metho   as3_obj_events_ioerrorevent.cpp:38
namespace f4m_142b1bbd0 {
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
    void fl_events_IOErrorEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_60)();

// stores a pointer to member
void init_Method_46()
{
    AS3_ThunkFunc0_Method_60 = &PmfOwner::fl_events_IOErrorEvent_clone;
}
}   // namespace f4m_142b1bbd0

// @f4 0x142b1bbf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent,3,Scaleform::GFx::ASString>::Method''   as3_obj_events_ioerrorevent.cpp:39
namespace f4m_142b1bc00 {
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
    void fl_events_IOErrorEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_61)();

// stores a pointer to member
void init_Method_47()
{
    AS3_ThunkFunc0_Method_61 = &PmfOwner::fl_events_IOErrorEvent_toString;
}
}   // namespace f4m_142b1bc00

// @f4 0x142b1bc20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent,0,Scaleform::GFx::ASString>::Method''   as3_obj_events_ioerrorevent.cpp:36
namespace f4m_142b1bc30 {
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
    void fl_events_IOErrorEvent_textGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_62)();

// stores a pointer to member
void init_Method_48()
{
    AS3_ThunkFunc0_Method_62 = &PmfOwner::fl_events_IOErrorEvent_textGet;
}
}   // namespace f4m_142b1bc30

// @f4 0x142b1bc50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,2,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:53
namespace f4m_142b1bc60 {
struct StaticDispatchReceiver_142b1bc60State {};
struct StaticDispatchReceiver_142b1bc60Target {};
class StaticDispatchReceiver_142b1bc60 : public StaticDispatchReceiver_142b1bc60State, public StaticDispatchReceiver_142b1bc60Target {
public:
    void fl_events_KeyboardEvent_charCodeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bc60::*AS3_ThunkFunc0_Method_63)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_49() {
    AS3_ThunkFunc0_Method_63 = &StaticDispatchReceiver_142b1bc60::fl_events_KeyboardEvent_charCodeGet;
}
}   // namespace f4m_142b1bc60

// @f4 0x142b1bc80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,4,bool>::Method''   as3_obj_events_keyboardevent.cpp:55
namespace f4m_142b1bc90 {
struct StaticDispatchReceiver_142b1bc90State {};
struct StaticDispatchReceiver_142b1bc90Target {};
class StaticDispatchReceiver_142b1bc90 : public StaticDispatchReceiver_142b1bc90State, public StaticDispatchReceiver_142b1bc90Target {
public:
    void fl_events_KeyboardEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bc90::*AS3_ThunkFunc0_Method_64)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_50() {
    AS3_ThunkFunc0_Method_64 = &StaticDispatchReceiver_142b1bc90::fl_events_KeyboardEvent_commandKeyGet;
}
}   // namespace f4m_142b1bc90

// @f4 0x142b1bcb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,6,bool>::Method''   as3_obj_events_keyboardevent.cpp:57
namespace f4m_142b1bcc0 {
struct StaticDispatchReceiver_142b1bcc0State {};
struct StaticDispatchReceiver_142b1bcc0Target {};
class StaticDispatchReceiver_142b1bcc0 : public StaticDispatchReceiver_142b1bcc0State, public StaticDispatchReceiver_142b1bcc0Target {
public:
    void fl_events_KeyboardEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bcc0::*AS3_ThunkFunc0_Method_65)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_51() {
    AS3_ThunkFunc0_Method_65 = &StaticDispatchReceiver_142b1bcc0::fl_events_KeyboardEvent_controlKeyGet;
}
}   // namespace f4m_142b1bcc0

// @f4 0x142b1bce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,8,bool>::Method''   as3_obj_events_keyboardevent.cpp:59
namespace f4m_142b1bcf0 {
struct StaticDispatchReceiver_142b1bcf0State {};
struct StaticDispatchReceiver_142b1bcf0Target {};
class StaticDispatchReceiver_142b1bcf0 : public StaticDispatchReceiver_142b1bcf0State, public StaticDispatchReceiver_142b1bcf0Target {
public:
    void fl_events_KeyboardEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bcf0::*AS3_ThunkFunc0_Method_66)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_52() {
    AS3_ThunkFunc0_Method_66 = &StaticDispatchReceiver_142b1bcf0::fl_events_KeyboardEvent_ctrlKeyGet;
}
}   // namespace f4m_142b1bcf0

// @f4 0x142b1bd10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,10,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:61
namespace f4m_142b1bd20 {
struct StaticDispatchReceiver_142b1bd20State {};
struct StaticDispatchReceiver_142b1bd20Target {};
class StaticDispatchReceiver_142b1bd20 : public StaticDispatchReceiver_142b1bd20State, public StaticDispatchReceiver_142b1bd20Target {
public:
    void fl_events_KeyboardEvent_keyCodeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bd20::*AS3_ThunkFunc0_Method_67)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_53() {
    AS3_ThunkFunc0_Method_67 = &StaticDispatchReceiver_142b1bd20::fl_events_KeyboardEvent_keyCodeGet;
}
}   // namespace f4m_142b1bd20

// @f4 0x142b1bd40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,0,bool>::Method''   as3_obj_events_keyboardevent.cpp:51
namespace f4m_142b1bd50 {
struct StaticDispatchReceiver_142b1bd50State {};
struct StaticDispatchReceiver_142b1bd50Target {};
class StaticDispatchReceiver_142b1bd50 : public StaticDispatchReceiver_142b1bd50State, public StaticDispatchReceiver_142b1bd50Target {
public:
    void fl_events_KeyboardEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bd50::*AS3_ThunkFunc0_Method_68)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_54() {
    AS3_ThunkFunc0_Method_68 = &StaticDispatchReceiver_142b1bd50::fl_events_KeyboardEvent_altKeyGet;
}
}   // namespace f4m_142b1bd50

// @f4 0x142b1bd70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Met   as3_obj_events_keyboardevent.cpp:67
namespace f4m_142b1bd80 {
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
    void fl_events_KeyboardEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_69)();

// stores a pointer to member
void init_Method_55()
{
    AS3_ThunkFunc0_Method_69 = &PmfOwner::fl_events_KeyboardEvent_clone;
}
}   // namespace f4m_142b1bd80

// @f4 0x142b1bda0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,17,Scaleform::GFx::ASString>::Method''   as3_obj_events_keyboardevent.cpp:68
namespace f4m_142b1bdb0 {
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
    void fl_events_KeyboardEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_70)();

// stores a pointer to member
void init_Method_56()
{
    AS3_ThunkFunc0_Method_70 = &PmfOwner::fl_events_KeyboardEvent_toString;
}
}   // namespace f4m_142b1bdb0

// @f4 0x142b1bdd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,18,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_keyboardevent.cpp:69
namespace f4m_142b1bde0 {
struct StaticDispatchReceiver_142b1bde0State {};
struct StaticDispatchReceiver_142b1bde0Target {};
class StaticDispatchReceiver_142b1bde0 : public StaticDispatchReceiver_142b1bde0State, public StaticDispatchReceiver_142b1bde0Target {
public:
    void fl_events_KeyboardEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver_142b1bde0::*AS3_ThunkFunc0_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_57() {
    AS3_ThunkFunc0_Method_3 = &StaticDispatchReceiver_142b1bde0::fl_events_KeyboardEvent_updateAfterEvent;
}
}   // namespace f4m_142b1bde0

// @f4 0x142b1be00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,12,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:63
namespace f4m_142b1be10 {
struct StaticDispatchReceiver_142b1be10State {};
struct StaticDispatchReceiver_142b1be10Target {};
class StaticDispatchReceiver_142b1be10 : public StaticDispatchReceiver_142b1be10State, public StaticDispatchReceiver_142b1be10Target {
public:
    void fl_events_KeyboardEvent_keyLocationGet(void* event);
};

extern void (StaticDispatchReceiver_142b1be10::*AS3_ThunkFunc0_Method_71)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_58() {
    AS3_ThunkFunc0_Method_71 = &StaticDispatchReceiver_142b1be10::fl_events_KeyboardEvent_keyLocationGet;
}
}   // namespace f4m_142b1be10

// @f4 0x142b1be30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,14,bool>::Method''   as3_obj_events_keyboardevent.cpp:65
namespace f4m_142b1be40 {
struct StaticDispatchReceiver_142b1be40State {};
struct StaticDispatchReceiver_142b1be40Target {};
class StaticDispatchReceiver_142b1be40 : public StaticDispatchReceiver_142b1be40State, public StaticDispatchReceiver_142b1be40Target {
public:
    void fl_events_KeyboardEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1be40::*AS3_ThunkFunc0_Method_72)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_59() {
    AS3_ThunkFunc0_Method_72 = &StaticDispatchReceiver_142b1be40::fl_events_KeyboardEvent_shiftKeyGet;
}
}   // namespace f4m_142b1be40

// @f4 0x142b1be60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,2,bool>::Method''   as3_obj_events_mouseevent.cpp:61
namespace f4m_142b1be70 {
struct StaticDispatchReceiver_142b1be70State {};
struct StaticDispatchReceiver_142b1be70Target {};
class StaticDispatchReceiver_142b1be70 : public StaticDispatchReceiver_142b1be70State, public StaticDispatchReceiver_142b1be70Target {
public:
    void fl_events_MouseEvent_buttonDownGet(void* event);
};

extern void (StaticDispatchReceiver_142b1be70::*AS3_ThunkFunc0_Method_73)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_60() {
    AS3_ThunkFunc0_Method_73 = &StaticDispatchReceiver_142b1be70::fl_events_MouseEvent_buttonDownGet;
}
}   // namespace f4m_142b1be70

// @f4 0x142b1be90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,4,long>::Method''   as3_obj_events_mouseevent.cpp:63
namespace f4m_142b1bea0 {
struct StaticDispatchReceiver_142b1bea0State {};
struct StaticDispatchReceiver_142b1bea0Target {};
class StaticDispatchReceiver_142b1bea0 : public StaticDispatchReceiver_142b1bea0State, public StaticDispatchReceiver_142b1bea0Target {
public:
    void fl_events_MouseEvent_clickCountGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bea0::*AS3_ThunkFunc0_Method_74)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_61() {
    AS3_ThunkFunc0_Method_74 = &StaticDispatchReceiver_142b1bea0::fl_events_MouseEvent_clickCountGet;
}
}   // namespace f4m_142b1bea0

// @f4 0x142b1bec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,5,bool>::Method''   as3_obj_events_mouseevent.cpp:64
namespace f4m_142b1bed0 {
struct StaticDispatchReceiver_142b1bed0State {};
struct StaticDispatchReceiver_142b1bed0Target {};
class StaticDispatchReceiver_142b1bed0 : public StaticDispatchReceiver_142b1bed0State, public StaticDispatchReceiver_142b1bed0Target {
public:
    void fl_events_MouseEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bed0::*AS3_ThunkFunc0_Method_75)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_62() {
    AS3_ThunkFunc0_Method_75 = &StaticDispatchReceiver_142b1bed0::fl_events_MouseEvent_commandKeyGet;
}
}   // namespace f4m_142b1bed0

// @f4 0x142b1bef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,7,bool>::Method''   as3_obj_events_mouseevent.cpp:66
namespace f4m_142b1bf00 {
struct StaticDispatchReceiver_142b1bf00State {};
struct StaticDispatchReceiver_142b1bf00Target {};
class StaticDispatchReceiver_142b1bf00 : public StaticDispatchReceiver_142b1bf00State, public StaticDispatchReceiver_142b1bf00Target {
public:
    void fl_events_MouseEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bf00::*AS3_ThunkFunc0_Method_76)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_63() {
    AS3_ThunkFunc0_Method_76 = &StaticDispatchReceiver_142b1bf00::fl_events_MouseEvent_controlKeyGet;
}
}   // namespace f4m_142b1bf00

// @f4 0x142b1bf20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,9,bool>::Method''   as3_obj_events_mouseevent.cpp:68
namespace f4m_142b1bf30 {
struct StaticDispatchReceiver_142b1bf30State {};
struct StaticDispatchReceiver_142b1bf30Target {};
class StaticDispatchReceiver_142b1bf30 : public StaticDispatchReceiver_142b1bf30State, public StaticDispatchReceiver_142b1bf30Target {
public:
    void fl_events_MouseEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bf30::*AS3_ThunkFunc0_Method_77)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_64() {
    AS3_ThunkFunc0_Method_77 = &StaticDispatchReceiver_142b1bf30::fl_events_MouseEvent_ctrlKeyGet;
}
}   // namespace f4m_142b1bf30

// @f4 0x142b1bf50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,0,bool>::Method''   as3_obj_events_mouseevent.cpp:59
namespace f4m_142b1bf60 {
struct StaticDispatchReceiver_142b1bf60State {};
struct StaticDispatchReceiver_142b1bf60Target {};
class StaticDispatchReceiver_142b1bf60 : public StaticDispatchReceiver_142b1bf60State, public StaticDispatchReceiver_142b1bf60Target {
public:
    void fl_events_MouseEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bf60::*AS3_ThunkFunc0_Method_78)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_65() {
    AS3_ThunkFunc0_Method_78 = &StaticDispatchReceiver_142b1bf60::fl_events_MouseEvent_altKeyGet;
}
}   // namespace f4m_142b1bf60

// @f4 0x142b1bf80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,17,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObje   as3_obj_events_mouseevent.cpp:76
namespace f4m_142b1bf90 {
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
    void fl_events_MouseEvent_relatedObjectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_79)();

// stores a pointer to member
void init_Method_66()
{
    AS3_ThunkFunc0_Method_79 = &PmfOwner::fl_events_MouseEvent_relatedObjectGet;
}
}   // namespace f4m_142b1bf90

// @f4 0x142b1bfb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,19,bool>::Method''   as3_obj_events_mouseevent.cpp:78
namespace f4m_142b1bfc0 {
struct StaticDispatchReceiver_142b1bfc0State {};
struct StaticDispatchReceiver_142b1bfc0Target {};
class StaticDispatchReceiver_142b1bfc0 : public StaticDispatchReceiver_142b1bfc0State, public StaticDispatchReceiver_142b1bfc0Target {
public:
    void fl_events_MouseEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1bfc0::*AS3_ThunkFunc0_Method_80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_67() {
    AS3_ThunkFunc0_Method_80 = &StaticDispatchReceiver_142b1bfc0::fl_events_MouseEvent_shiftKeyGet;
}
}   // namespace f4m_142b1bfc0

// @f4 0x142b1bfe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,21,double>::Method''   as3_obj_events_mouseevent.cpp:80
namespace f4m_142b1bff0 {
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
    void fl_events_MouseEvent_stageXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_81)();

// stores a pointer to member
void init_Method_68()
{
    AS3_ThunkFunc0_Method_81 = &PmfOwner::fl_events_MouseEvent_stageXGet;
}
}   // namespace f4m_142b1bff0

// @f4 0x142b1c010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,22,double>::Method''   as3_obj_events_mouseevent.cpp:81
namespace f4m_142b1c020 {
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
    void fl_events_MouseEvent_stageYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_82)();

// stores a pointer to member
void init_Method_69()
{
    AS3_ThunkFunc0_Method_82 = &PmfOwner::fl_events_MouseEvent_stageYGet;
}
}   // namespace f4m_142b1c020

// @f4 0x142b1c040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,23,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method   as3_obj_events_mouseevent.cpp:82
namespace f4m_142b1c050 {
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
    void fl_events_MouseEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_83)();

// stores a pointer to member
void init_Method_70()
{
    AS3_ThunkFunc0_Method_83 = &PmfOwner::fl_events_MouseEvent_clone;
}
}   // namespace f4m_142b1c050

// @f4 0x142b1c070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,24,Scaleform::GFx::ASString>::Method''   as3_obj_events_mouseevent.cpp:83
namespace f4m_142b1c080 {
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
    void fl_events_MouseEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_84)();

// stores a pointer to member
void init_Method_71()
{
    AS3_ThunkFunc0_Method_84 = &PmfOwner::fl_events_MouseEvent_toString;
}
}   // namespace f4m_142b1c080

// @f4 0x142b1c0a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,25,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_mouseevent.cpp:84
namespace f4m_142b1c0b0 {
struct StaticDispatchReceiver_142b1c0b0State {};
struct StaticDispatchReceiver_142b1c0b0Target {};
class StaticDispatchReceiver_142b1c0b0 : public StaticDispatchReceiver_142b1c0b0State, public StaticDispatchReceiver_142b1c0b0Target {
public:
    void fl_events_MouseEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver_142b1c0b0::*AS3_ThunkFunc0_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_72() {
    AS3_ThunkFunc0_Method_2 = &StaticDispatchReceiver_142b1c0b0::fl_events_MouseEvent_updateAfterEvent;
}
}   // namespace f4m_142b1c0b0

// @f4 0x142b1c0d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,11,long>::Method''   as3_obj_events_mouseevent.cpp:70
namespace f4m_142b1c0e0 {
struct StaticDispatchReceiver_142b1c0e0State {};
struct StaticDispatchReceiver_142b1c0e0Target {};
class StaticDispatchReceiver_142b1c0e0 : public StaticDispatchReceiver_142b1c0e0State, public StaticDispatchReceiver_142b1c0e0Target {
public:
    void fl_events_MouseEvent_deltaGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c0e0::*AS3_ThunkFunc0_Method_85)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_73() {
    AS3_ThunkFunc0_Method_85 = &StaticDispatchReceiver_142b1c0e0::fl_events_MouseEvent_deltaGet;
}
}   // namespace f4m_142b1c0e0

// @f4 0x142b1c100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,13,double>::Method''   as3_obj_events_mouseevent.cpp:72
namespace f4m_142b1c110 {
struct StaticDispatchReceiver_142b1c110State {};
struct StaticDispatchReceiver_142b1c110Target {};
class StaticDispatchReceiver_142b1c110 : public StaticDispatchReceiver_142b1c110State, public StaticDispatchReceiver_142b1c110Target {
public:
    void fl_events_MouseEvent_localXGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c110::*AS3_ThunkFunc0_Method_86)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_74() {
    AS3_ThunkFunc0_Method_86 = &StaticDispatchReceiver_142b1c110::fl_events_MouseEvent_localXGet;
}
}   // namespace f4m_142b1c110

// @f4 0x142b1c130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,15,double>::Method''   as3_obj_events_mouseevent.cpp:74
namespace f4m_142b1c140 {
// A callback entry: the function and the value pair it carries.  src: reasoned name
struct CallbackEntry {
    void* fn;       // 0x00
    int32_t value;  // 0x08
    int32_t kind;   // 0x0c
};

extern "C" CallbackEntry AS3_ThunkFunc0_Method_87;
extern "C" void fl_events_MouseEvent_localYGet_2();

// Builds the entry and installs it.  src: reasoned name
void InitCallbackEntry()
{
    CallbackEntry entry;
    entry.value = 0;
    entry.fn = (void*)&fl_events_MouseEvent_localYGet_2;
    AS3_ThunkFunc0_Method_87 = entry;
}
}   // namespace f4m_142b1c140

// @f4 0x142b1c160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Met   as3_obj_events_netstatusevent.cpp:37
namespace f4m_142b1c170 {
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
    void fl_events_NetStatusEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_88)();

// stores a pointer to member
void init_Method_75()
{
    AS3_ThunkFunc0_Method_88 = &PmfOwner::fl_events_NetStatusEvent_clone;
}
}   // namespace f4m_142b1c170

// @f4 0x142b1c190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent,3,Scaleform::GFx::ASString>::Method''   as3_obj_events_netstatusevent.cpp:38
namespace f4m_142b1c1a0 {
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
    void fl_events_NetStatusEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_89)();

// stores a pointer to member
void init_Method_76()
{
    AS3_ThunkFunc0_Method_89 = &PmfOwner::fl_events_NetStatusEvent_toString;
}
}   // namespace f4m_142b1c1a0

// @f4 0x142b1c1c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_events_netstatusevent.cpp:35
namespace f4m_142b1c1d0 {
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
    void fl_events_NetStatusEvent_infoGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_90)();

// stores a pointer to member
void init_Method_77()
{
    AS3_ThunkFunc0_Method_90 = &PmfOwner::fl_events_NetStatusEvent_infoGet;
}
}   // namespace f4m_142b1c1d0

// @f4 0x142b1c1f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,2,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:42
namespace f4m_142b1c200 {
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
    void fl_events_PressAndTapGestureEvent_tapLocalYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_91)();

// stores a pointer to member
void init_Method_78()
{
    AS3_ThunkFunc0_Method_91 = &PmfOwner::fl_events_PressAndTapGestureEvent_tapLocalYGet;
}
}   // namespace f4m_142b1c200

// @f4 0x142b1c220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,4,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:44
namespace f4m_142b1c230 {
struct StaticDispatchReceiver_142b1c230State {};
struct StaticDispatchReceiver_142b1c230Target {};
class StaticDispatchReceiver_142b1c230 : public StaticDispatchReceiver_142b1c230State, public StaticDispatchReceiver_142b1c230Target {
public:
    void fl_events_PressAndTapGestureEvent_tapStageXGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c230::*AS3_ThunkFunc0_Method_92)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_79() {
    AS3_ThunkFunc0_Method_92 = &StaticDispatchReceiver_142b1c230::fl_events_PressAndTapGestureEvent_tapStageXGet;
}
}   // namespace f4m_142b1c230

// @f4 0x142b1c250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,5,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:45
namespace f4m_142b1c260 {
struct StaticDispatchReceiver_142b1c260State {};
struct StaticDispatchReceiver_142b1c260Target {};
class StaticDispatchReceiver_142b1c260 : public StaticDispatchReceiver_142b1c260State, public StaticDispatchReceiver_142b1c260Target {
public:
    void fl_events_PressAndTapGestureEvent_tapStageYGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c260::*AS3_ThunkFunc0_Method_93)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_80() {
    AS3_ThunkFunc0_Method_93 = &StaticDispatchReceiver_142b1c260::fl_events_PressAndTapGestureEvent_tapStageYGet;
}
}   // namespace f4m_142b1c260

// @f4 0x142b1c280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Even   as3_obj_events_pressandtapgestureevent.cpp:46
namespace f4m_142b1c290 {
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
    void fl_events_PressAndTapGestureEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_94)();

// stores a pointer to member
void init_Method_81()
{
    AS3_ThunkFunc0_Method_94 = &PmfOwner::fl_events_PressAndTapGestureEvent_clone;
}
}   // namespace f4m_142b1c290

// @f4 0x142b1c2b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,7,Scaleform::GFx::ASString>::Method''   as3_obj_events_pressandtapgestureevent.cpp:47
namespace f4m_142b1c2c0 {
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
    void fl_events_PressAndTapGestureEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_95)();

// stores a pointer to member
void init_Method_82()
{
    AS3_ThunkFunc0_Method_95 = &PmfOwner::fl_events_PressAndTapGestureEvent_toString;
}
}   // namespace f4m_142b1c2c0

// @f4 0x142b1c2e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,0,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:40
namespace f4m_142b1c2f0 {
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
    void fl_events_PressAndTapGestureEvent_tapLocalXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_96)();

// stores a pointer to member
void init_Method_83()
{
    AS3_ThunkFunc0_Method_96 = &PmfOwner::fl_events_PressAndTapGestureEvent_tapLocalXGet;
}
}   // namespace f4m_142b1c2f0

// @f4 0x142b1c310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,2,double>::Method''   as3_obj_events_progressevent.cpp:40
namespace f4m_142b1c320 {
struct StaticDispatchReceiver_142b1c320State {};
struct StaticDispatchReceiver_142b1c320Target {};
class StaticDispatchReceiver_142b1c320 : public StaticDispatchReceiver_142b1c320State, public StaticDispatchReceiver_142b1c320Target {
public:
    void fl_events_ProgressEvent_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c320::*AS3_ThunkFunc0_Method_97)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_84() {
    AS3_ThunkFunc0_Method_97 = &StaticDispatchReceiver_142b1c320::fl_events_ProgressEvent_bytesTotalGet;
}
}   // namespace f4m_142b1c320

// @f4 0x142b1c340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Meth   as3_obj_events_progressevent.cpp:42
namespace f4m_142b1c350 {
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
    void fl_events_ProgressEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_98)();

// stores a pointer to member
void init_Method_85()
{
    AS3_ThunkFunc0_Method_98 = &PmfOwner::fl_events_ProgressEvent_clone;
}
}   // namespace f4m_142b1c350

// @f4 0x142b1c370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,5,Scaleform::GFx::ASString>::Method''   as3_obj_events_progressevent.cpp:43
namespace f4m_142b1c380 {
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
    void fl_events_ProgressEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_99)();

// stores a pointer to member
void init_Method_86()
{
    AS3_ThunkFunc0_Method_99 = &PmfOwner::fl_events_ProgressEvent_toString;
}
}   // namespace f4m_142b1c380

// @f4 0x142b1c3a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,0,double>::Method''   as3_obj_events_progressevent.cpp:38
namespace f4m_142b1c3b0 {
struct StaticDispatchReceiver_142b1c3b0State {};
struct StaticDispatchReceiver_142b1c3b0Target {};
class StaticDispatchReceiver_142b1c3b0 : public StaticDispatchReceiver_142b1c3b0State, public StaticDispatchReceiver_142b1c3b0Target {
public:
    void fl_events_ProgressEvent_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c3b0::*AS3_ThunkFunc0_Method_100)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_87() {
    AS3_ThunkFunc0_Method_100 = &StaticDispatchReceiver_142b1c3b0::fl_events_ProgressEvent_bytesLoadedGet;
}
}   // namespace f4m_142b1c3b0

// @f4 0x142b1c3d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent,1,Scaleform::GFx::ASString>::Method''   as3_obj_events_stageorientationevent.cpp:37
namespace f4m_142b1c3e0 {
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
    void fl_events_StageOrientationEvent_beforeOrientationGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_101)();

// stores a pointer to member
void init_Method_88()
{
    AS3_ThunkFunc0_Method_101 = &PmfOwner::fl_events_StageOrientationEvent_beforeOrientationGet;
}
}   // namespace f4m_142b1c3e0

// @f4 0x142b1c400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>   as3_obj_events_stageorientationevent.cpp:38
namespace f4m_142b1c410 {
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
    void fl_events_StageOrientationEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_102)();

// stores a pointer to member
void init_Method_89()
{
    AS3_ThunkFunc0_Method_102 = &PmfOwner::fl_events_StageOrientationEvent_clone;
}
}   // namespace f4m_142b1c410

// @f4 0x142b1c430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent,3,Scaleform::GFx::ASString>::Method''   as3_obj_events_stageorientationevent.cpp:39
namespace f4m_142b1c440 {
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
    void fl_events_StageOrientationEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_103)();

// stores a pointer to member
void init_Method_90()
{
    AS3_ThunkFunc0_Method_103 = &PmfOwner::fl_events_StageOrientationEvent_toString;
}
}   // namespace f4m_142b1c440

// @f4 0x142b1c460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent,0,Scaleform::GFx::ASString>::Method''   as3_obj_events_stageorientationevent.cpp:36
namespace f4m_142b1c470 {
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
    void fl_events_StageOrientationEvent_afterOrientationGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_104)();

// stores a pointer to member
void init_Method_91()
{
    AS3_ThunkFunc0_Method_104 = &PmfOwner::fl_events_StageOrientationEvent_afterOrientationGet;
}
}   // namespace f4m_142b1c470

// @f4 0x142b1c490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,2,Scaleform::GFx::ASString>::Method''   as3_obj_events_statusevent.cpp:40
namespace f4m_142b1c4a0 {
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
    void fl_events_StatusEvent_levelGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_105)();

// stores a pointer to member
void init_Method_92()
{
    AS3_ThunkFunc0_Method_105 = &PmfOwner::fl_events_StatusEvent_levelGet;
}
}   // namespace f4m_142b1c4a0

// @f4 0x142b1c4c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method   as3_obj_events_statusevent.cpp:42
namespace f4m_142b1c4d0 {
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
    void fl_events_StatusEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_106)();

// stores a pointer to member
void init_Method_93()
{
    AS3_ThunkFunc0_Method_106 = &PmfOwner::fl_events_StatusEvent_clone;
}
}   // namespace f4m_142b1c4d0

// @f4 0x142b1c4f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,5,Scaleform::GFx::ASString>::Method''   as3_obj_events_statusevent.cpp:43
namespace f4m_142b1c500 {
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
    void fl_events_StatusEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_107)();

// stores a pointer to member
void init_Method_94()
{
    AS3_ThunkFunc0_Method_107 = &PmfOwner::fl_events_StatusEvent_toString;
}
}   // namespace f4m_142b1c500

// @f4 0x142b1c520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,0,Scaleform::GFx::ASString>::Method''   as3_obj_events_statusevent.cpp:38
namespace f4m_142b1c530 {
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
    void fl_events_StatusEvent_codeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_108)();

// stores a pointer to member
void init_Method_95()
{
    AS3_ThunkFunc0_Method_108 = &PmfOwner::fl_events_StatusEvent_codeGet;
}
}   // namespace f4m_142b1c530

// @f4 0x142b1c550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TextEvent,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method''   as3_obj_events_textevent.cpp:38
namespace f4m_142b1c560 {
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
    void fl_events_TextEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_109)();

// stores a pointer to member
void init_Method_96()
{
    AS3_ThunkFunc0_Method_109 = &PmfOwner::fl_events_TextEvent_clone;
}
}   // namespace f4m_142b1c560

// @f4 0x142b1c580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TextEvent,3,Scaleform::GFx::ASString>::Method''   as3_obj_events_textevent.cpp:39
namespace f4m_142b1c590 {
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
    void fl_events_TextEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_110)();

// stores a pointer to member
void init_Method_97()
{
    AS3_ThunkFunc0_Method_110 = &PmfOwner::fl_events_TextEvent_toString;
}
}   // namespace f4m_142b1c590

// @f4 0x142b1c5b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TextEvent,0,Scaleform::GFx::ASString>::Method''   as3_obj_events_textevent.cpp:36
namespace f4m_142b1c5c0 {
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
    void fl_events_TextEvent_textGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_111)();

// stores a pointer to member
void init_Method_98()
{
    AS3_ThunkFunc0_Method_111 = &PmfOwner::fl_events_TextEvent_textGet;
}
}   // namespace f4m_142b1c5c0

// @f4 0x142b1c5e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent,1,Scaleform::GFx::ASString>::Method''   as3_obj_events_timerevent.cpp:36
namespace f4m_142b1c5f0 {
struct StaticDispatchReceiver_142b1c5f0State {};
struct StaticDispatchReceiver_142b1c5f0Target {};
class StaticDispatchReceiver_142b1c5f0 : public StaticDispatchReceiver_142b1c5f0State, public StaticDispatchReceiver_142b1c5f0Target {
public:
    void fl_events_TimerEvent_toString(void* event);
};

extern void (StaticDispatchReceiver_142b1c5f0::*AS3_ThunkFunc0_Method_112)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_99() {
    AS3_ThunkFunc0_Method_112 = &StaticDispatchReceiver_142b1c5f0::fl_events_TimerEvent_toString;
}
}   // namespace f4m_142b1c5f0

// @f4 0x142b1c610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent,2,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_timerevent.cpp:37
namespace f4m_142b1c620 {
struct StaticDispatchReceiver_142b1c620State {};
struct StaticDispatchReceiver_142b1c620Target {};
class StaticDispatchReceiver_142b1c620 : public StaticDispatchReceiver_142b1c620State, public StaticDispatchReceiver_142b1c620Target {
public:
    void fl_events_TimerEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver_142b1c620::*AS3_ThunkFunc0_Method_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_100() {
    AS3_ThunkFunc0_Method_9 = &StaticDispatchReceiver_142b1c620::fl_events_TimerEvent_updateAfterEvent;
}
}   // namespace f4m_142b1c620

// @f4 0x142b1c640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method'   as3_obj_events_timerevent.cpp:35
namespace f4m_142b1c650 {
struct StaticDispatchReceiver_142b1c650State {};
struct StaticDispatchReceiver_142b1c650Target {};
class StaticDispatchReceiver_142b1c650 : public StaticDispatchReceiver_142b1c650State, public StaticDispatchReceiver_142b1c650Target {
public:
    void fl_events_TimerEvent_clone_2(void* event);
};

extern void (StaticDispatchReceiver_142b1c650::*AS3_ThunkFunc0_Method_113)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_101() {
    AS3_ThunkFunc0_Method_113 = &StaticDispatchReceiver_142b1c650::fl_events_TimerEvent_clone_2;
}
}   // namespace f4m_142b1c650

// @f4 0x142b1c670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,2,bool>::Method''   as3_obj_events_touchevent.cpp:68
namespace f4m_142b1c680 {
struct StaticDispatchReceiver_142b1c680State {};
struct StaticDispatchReceiver_142b1c680Target {};
class StaticDispatchReceiver_142b1c680 : public StaticDispatchReceiver_142b1c680State, public StaticDispatchReceiver_142b1c680Target {
public:
    void fl_events_TouchEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c680::*AS3_ThunkFunc0_Method_114)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_102() {
    AS3_ThunkFunc0_Method_114 = &StaticDispatchReceiver_142b1c680::fl_events_TouchEvent_commandKeyGet;
}
}   // namespace f4m_142b1c680

// @f4 0x142b1c6a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,4,bool>::Method''   as3_obj_events_touchevent.cpp:70
namespace f4m_142b1c6b0 {
struct StaticDispatchReceiver_142b1c6b0State {};
struct StaticDispatchReceiver_142b1c6b0Target {};
class StaticDispatchReceiver_142b1c6b0 : public StaticDispatchReceiver_142b1c6b0State, public StaticDispatchReceiver_142b1c6b0Target {
public:
    void fl_events_TouchEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c6b0::*AS3_ThunkFunc0_Method_115)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_103() {
    AS3_ThunkFunc0_Method_115 = &StaticDispatchReceiver_142b1c6b0::fl_events_TouchEvent_controlKeyGet;
}
}   // namespace f4m_142b1c6b0

// @f4 0x142b1c6d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,6,bool>::Method''   as3_obj_events_touchevent.cpp:72
namespace f4m_142b1c6e0 {
struct StaticDispatchReceiver_142b1c6e0State {};
struct StaticDispatchReceiver_142b1c6e0Target {};
class StaticDispatchReceiver_142b1c6e0 : public StaticDispatchReceiver_142b1c6e0State, public StaticDispatchReceiver_142b1c6e0Target {
public:
    void fl_events_TouchEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c6e0::*AS3_ThunkFunc0_Method_116)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_104() {
    AS3_ThunkFunc0_Method_116 = &StaticDispatchReceiver_142b1c6e0::fl_events_TouchEvent_ctrlKeyGet;
}
}   // namespace f4m_142b1c6e0

// @f4 0x142b1c700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,8,bool>::Method''   as3_obj_events_touchevent.cpp:74
namespace f4m_142b1c710 {
struct StaticDispatchReceiver_142b1c710State {};
struct StaticDispatchReceiver_142b1c710Target {};
class StaticDispatchReceiver_142b1c710 : public StaticDispatchReceiver_142b1c710State, public StaticDispatchReceiver_142b1c710Target {
public:
    void fl_events_TouchEvent_isPrimaryTouchPointGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c710::*AS3_ThunkFunc0_Method_117)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_105() {
    AS3_ThunkFunc0_Method_117 = &StaticDispatchReceiver_142b1c710::fl_events_TouchEvent_isPrimaryTouchPointGet;
}
}   // namespace f4m_142b1c710

// @f4 0x142b1c730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,10,bool>::Method''   as3_obj_events_touchevent.cpp:76
namespace f4m_142b1c740 {
struct StaticDispatchReceiver_142b1c740State {};
struct StaticDispatchReceiver_142b1c740Target {};
class StaticDispatchReceiver_142b1c740 : public StaticDispatchReceiver_142b1c740State, public StaticDispatchReceiver_142b1c740Target {
public:
    void fl_events_TouchEvent_isRelatedObjectInaccessibleGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c740::*AS3_ThunkFunc0_Method_118)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_106() {
    AS3_ThunkFunc0_Method_118 = &StaticDispatchReceiver_142b1c740::fl_events_TouchEvent_isRelatedObjectInaccessibleGet;
}
}   // namespace f4m_142b1c740

// @f4 0x142b1c760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,0,bool>::Method''   as3_obj_events_touchevent.cpp:66
namespace f4m_142b1c770 {
struct StaticDispatchReceiver_142b1c770State {};
struct StaticDispatchReceiver_142b1c770Target {};
class StaticDispatchReceiver_142b1c770 : public StaticDispatchReceiver_142b1c770State, public StaticDispatchReceiver_142b1c770Target {
public:
    void fl_events_TouchEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c770::*AS3_ThunkFunc0_Method_119)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_107() {
    AS3_ThunkFunc0_Method_119 = &StaticDispatchReceiver_142b1c770::fl_events_TouchEvent_altKeyGet;
}
}   // namespace f4m_142b1c770

// @f4 0x142b1c790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,16,double>::Method''   as3_obj_events_touchevent.cpp:82
namespace f4m_142b1c7a0 {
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
    void fl_events_TouchEvent_pressureGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_120)();

// stores a pointer to member
void init_Method_108()
{
    AS3_ThunkFunc0_Method_120 = &PmfOwner::fl_events_TouchEvent_pressureGet;
}
}   // namespace f4m_142b1c7a0

// @f4 0x142b1c7c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObje   as3_obj_events_touchevent.cpp:84
namespace f4m_142b1c7d0 {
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
    void fl_events_TouchEvent_relatedObjectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_121)();

// stores a pointer to member
void init_Method_109()
{
    AS3_ThunkFunc0_Method_121 = &PmfOwner::fl_events_TouchEvent_relatedObjectGet;
}
}   // namespace f4m_142b1c7d0

// @f4 0x142b1c7f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,20,bool>::Method''   as3_obj_events_touchevent.cpp:86
namespace f4m_142b1c800 {
struct StaticDispatchReceiver_142b1c800State {};
struct StaticDispatchReceiver_142b1c800Target {};
class StaticDispatchReceiver_142b1c800 : public StaticDispatchReceiver_142b1c800State, public StaticDispatchReceiver_142b1c800Target {
public:
    void fl_events_TouchEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c800::*AS3_ThunkFunc0_Method_122)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_110() {
    AS3_ThunkFunc0_Method_122 = &StaticDispatchReceiver_142b1c800::fl_events_TouchEvent_shiftKeyGet;
}
}   // namespace f4m_142b1c800

// @f4 0x142b1c820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,22,double>::Method''   as3_obj_events_touchevent.cpp:88
namespace f4m_142b1c830 {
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
    void fl_events_TouchEvent_sizeXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_123)();

// stores a pointer to member
void init_Method_111()
{
    AS3_ThunkFunc0_Method_123 = &PmfOwner::fl_events_TouchEvent_sizeXGet;
}
}   // namespace f4m_142b1c830

// @f4 0x142b1c850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,24,double>::Method''   as3_obj_events_touchevent.cpp:90
namespace f4m_142b1c860 {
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
    void fl_events_TouchEvent_sizeYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_124)();

// stores a pointer to member
void init_Method_112()
{
    AS3_ThunkFunc0_Method_124 = &PmfOwner::fl_events_TouchEvent_sizeYGet;
}
}   // namespace f4m_142b1c860

// @f4 0x142b1c880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,26,double>::Method''   as3_obj_events_touchevent.cpp:92
namespace f4m_142b1c890 {
struct StaticDispatchReceiver_142b1c890State {};
struct StaticDispatchReceiver_142b1c890Target {};
class StaticDispatchReceiver_142b1c890 : public StaticDispatchReceiver_142b1c890State, public StaticDispatchReceiver_142b1c890Target {
public:
    void fl_events_TouchEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c890::*AS3_ThunkFunc0_Method_125)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_113() {
    AS3_ThunkFunc0_Method_125 = &StaticDispatchReceiver_142b1c890::fl_events_TouchEvent_stageXGet;
}
}   // namespace f4m_142b1c890

// @f4 0x142b1c8b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,27,double>::Method''   as3_obj_events_touchevent.cpp:93
namespace f4m_142b1c8c0 {
struct StaticDispatchReceiver_142b1c8c0State {};
struct StaticDispatchReceiver_142b1c8c0Target {};
class StaticDispatchReceiver_142b1c8c0 : public StaticDispatchReceiver_142b1c8c0State, public StaticDispatchReceiver_142b1c8c0Target {
public:
    void fl_events_TouchEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c8c0::*AS3_ThunkFunc0_Method_126)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_114() {
    AS3_ThunkFunc0_Method_126 = &StaticDispatchReceiver_142b1c8c0::fl_events_TouchEvent_stageYGet;
}
}   // namespace f4m_142b1c8c0

// @f4 0x142b1c8e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,28,long>::Method''   as3_obj_events_touchevent.cpp:94
namespace f4m_142b1c8f0 {
struct StaticDispatchReceiver_142b1c8f0State {};
struct StaticDispatchReceiver_142b1c8f0Target {};
class StaticDispatchReceiver_142b1c8f0 : public StaticDispatchReceiver_142b1c8f0State, public StaticDispatchReceiver_142b1c8f0Target {
public:
    void fl_events_TouchEvent_touchPointIDGet(void* event);
};

extern void (StaticDispatchReceiver_142b1c8f0::*AS3_ThunkFunc0_Method_127)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_115() {
    AS3_ThunkFunc0_Method_127 = &StaticDispatchReceiver_142b1c8f0::fl_events_TouchEvent_touchPointIDGet;
}
}   // namespace f4m_142b1c8f0

// @f4 0x142b1c910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,30,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Method   as3_obj_events_touchevent.cpp:96
namespace f4m_142b1c920 {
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
    void fl_events_TouchEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_128)();

// stores a pointer to member
void init_Method_116()
{
    AS3_ThunkFunc0_Method_128 = &PmfOwner::fl_events_TouchEvent_clone;
}
}   // namespace f4m_142b1c920

// @f4 0x142b1c940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,31,Scaleform::GFx::ASString>::Method''   as3_obj_events_touchevent.cpp:97
namespace f4m_142b1c950 {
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
    void fl_events_TouchEvent_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_129)();

// stores a pointer to member
void init_Method_117()
{
    AS3_ThunkFunc0_Method_129 = &PmfOwner::fl_events_TouchEvent_toString;
}
}   // namespace f4m_142b1c950

// @f4 0x142b1c970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,32,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_events_touchevent.cpp:98
namespace f4m_142b1c980 {
struct StaticDispatchReceiver_142b1c980State {};
struct StaticDispatchReceiver_142b1c980Target {};
class StaticDispatchReceiver_142b1c980 : public StaticDispatchReceiver_142b1c980State, public StaticDispatchReceiver_142b1c980Target {
public:
    void fl_events_TouchEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver_142b1c980::*AS3_ThunkFunc0_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_118() {
    AS3_ThunkFunc0_Method_8 = &StaticDispatchReceiver_142b1c980::fl_events_TouchEvent_updateAfterEvent;
}
}   // namespace f4m_142b1c980

// @f4 0x142b1c9a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,12,double>::Method''   as3_obj_events_touchevent.cpp:78
namespace f4m_142b1c9b0 {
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
    void fl_events_TouchEvent_localXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_130)();

// stores a pointer to member
void init_Method_119()
{
    AS3_ThunkFunc0_Method_130 = &PmfOwner::fl_events_TouchEvent_localXGet;
}
}   // namespace f4m_142b1c9b0

// @f4 0x142b1c9d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,14,double>::Method''   as3_obj_events_touchevent.cpp:80
namespace f4m_142b1c9e0 {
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
    void fl_events_TouchEvent_localYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_131)();

// stores a pointer to member
void init_Method_120()
{
    AS3_ThunkFunc0_Method_131 = &PmfOwner::fl_events_TouchEvent_localYGet;
}
}   // namespace f4m_142b1c9e0

// @f4 0x142b1ca00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,2,double>::Method''   as3_obj_events_transformgestureevent.cpp:46
namespace f4m_142b1ca10 {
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
    void fl_events_TransformGestureEvent_offsetYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_132)();

// stores a pointer to member
void init_Method_121()
{
    AS3_ThunkFunc0_Method_132 = &PmfOwner::fl_events_TransformGestureEvent_offsetYGet;
}
}   // namespace f4m_142b1ca10

// @f4 0x142b1ca30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,4,double>::Method''   as3_obj_events_transformgestureevent.cpp:48
namespace f4m_142b1ca40 {
struct StaticDispatchReceiver_142b1ca40State {};
struct StaticDispatchReceiver_142b1ca40Target {};
class StaticDispatchReceiver_142b1ca40 : public StaticDispatchReceiver_142b1ca40State, public StaticDispatchReceiver_142b1ca40Target {
public:
    void fl_events_TransformGestureEvent_rotationGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ca40::*AS3_ThunkFunc0_Method_133)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_122() {
    AS3_ThunkFunc0_Method_133 = &StaticDispatchReceiver_142b1ca40::fl_events_TransformGestureEvent_rotationGet;
}
}   // namespace f4m_142b1ca40

// @f4 0x142b1ca60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,6,double>::Method''   as3_obj_events_transformgestureevent.cpp:50
namespace f4m_142b1ca70 {
struct StaticDispatchReceiver_142b1ca70State {};
struct StaticDispatchReceiver_142b1ca70Target {};
class StaticDispatchReceiver_142b1ca70 : public StaticDispatchReceiver_142b1ca70State, public StaticDispatchReceiver_142b1ca70Target {
public:
    void fl_events_TransformGestureEvent_scaleXGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ca70::*AS3_ThunkFunc0_Method_134)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_123() {
    AS3_ThunkFunc0_Method_134 = &StaticDispatchReceiver_142b1ca70::fl_events_TransformGestureEvent_scaleXGet;
}
}   // namespace f4m_142b1ca70

// @f4 0x142b1ca90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,8,double>::Method''   as3_obj_events_transformgestureevent.cpp:52
namespace f4m_142b1caa0 {
struct StaticDispatchReceiver_142b1caa0State {};
struct StaticDispatchReceiver_142b1caa0Target {};
class StaticDispatchReceiver_142b1caa0 : public StaticDispatchReceiver_142b1caa0State, public StaticDispatchReceiver_142b1caa0Target {
public:
    void fl_events_TransformGestureEvent_scaleYGet(void* event);
};

extern void (StaticDispatchReceiver_142b1caa0::*AS3_ThunkFunc0_Method_135)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_124() {
    AS3_ThunkFunc0_Method_135 = &StaticDispatchReceiver_142b1caa0::fl_events_TransformGestureEvent_scaleYGet;
}
}   // namespace f4m_142b1caa0

// @f4 0x142b1cac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event   as3_obj_events_transformgestureevent.cpp:54
namespace f4m_142b1cad0 {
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
    void fl_events_TransformGestureEvent_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_136)();

// stores a pointer to member
void init_Method_125()
{
    AS3_ThunkFunc0_Method_136 = &PmfOwner::fl_events_TransformGestureEvent_clone;
}
}   // namespace f4m_142b1cad0

// @f4 0x142b1caf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,0,double>::Method''   as3_obj_events_transformgestureevent.cpp:44
namespace f4m_142b1cb00 {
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
    void fl_events_TransformGestureEvent_offsetXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_137)();

// stores a pointer to member
void init_Method_126()
{
    AS3_ThunkFunc0_Method_137 = &PmfOwner::fl_events_TransformGestureEvent_offsetXGet;
}
}   // namespace f4m_142b1cb00

// @f4 0x142b1cb20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,11,Scaleform::GFx::ASString>::Method''   as3_obj_events_transformgestureevent.cpp:55
namespace f4m_142b1cb30 {
// One slot of the static dispatch table: a target function and the offset
// that its caller adds to the this pointer before calling it.
struct DispatchEntry {
    void (*target)();
    int32_t thisOffset;
};

extern DispatchEntry AS3_ThunkFunc0_Method_138;
extern "C" void fl_events_TransformGestureEvent_toString();

// Initialize the dispatch slot for the TransformGestureEvent handler.
// src: reasoned name - the installed function reads "TransformGestureEvent"
void InitTransformGestureEventDispatchEntry()
{
    DispatchEntry entry;
    entry.thisOffset = 0;
    entry.target = &fl_events_TransformGestureEvent_toString;
    AS3_ThunkFunc0_Method_138 = entry;
}
}   // namespace f4m_142b1cb30

// @f4 0x142b1cb50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_accelerometerevent.cpp:43
namespace f4m_142b1cb60 {
struct StaticDispatchReceiver_142b1cb60State {};
struct StaticDispatchReceiver_142b1cb60Target {};
class StaticDispatchReceiver_142b1cb60 : public StaticDispatchReceiver_142b1cb60State, public StaticDispatchReceiver_142b1cb60Target {
public:
    void fl_events_AccelerometerEvent_accelerationXSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cb60::*AS3_ThunkFunc1_Method_52)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_127() {
    AS3_ThunkFunc1_Method_52 = &StaticDispatchReceiver_142b1cb60::fl_events_AccelerometerEvent_accelerationXSet;
}
}   // namespace f4m_142b1cb60

// @f4 0x142b1cb80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_accelerometerevent.cpp:45
namespace f4m_142b1cb90 {
struct StaticDispatchReceiver_142b1cb90State {};
struct StaticDispatchReceiver_142b1cb90Target {};
class StaticDispatchReceiver_142b1cb90 : public StaticDispatchReceiver_142b1cb90State, public StaticDispatchReceiver_142b1cb90Target {
public:
    void fl_events_AccelerometerEvent_accelerationYSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cb90::*AS3_ThunkFunc1_Method_58)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_128() {
    AS3_ThunkFunc1_Method_58 = &StaticDispatchReceiver_142b1cb90::fl_events_AccelerometerEvent_accelerationYSet;
}
}   // namespace f4m_142b1cb90

// @f4 0x142b1cbb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_accelerometerevent.cpp:47
namespace f4m_142b1cbc0 {
struct StaticDispatchReceiver_142b1cbc0State {};
struct StaticDispatchReceiver_142b1cbc0Target {};
class StaticDispatchReceiver_142b1cbc0 : public StaticDispatchReceiver_142b1cbc0State, public StaticDispatchReceiver_142b1cbc0Target {
public:
    void fl_events_AccelerometerEvent_accelerationZSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cbc0::*AS3_ThunkFunc1_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_129() {
    AS3_ThunkFunc1_Method_4 = &StaticDispatchReceiver_142b1cbc0::fl_events_AccelerometerEvent_accelerationZSet;
}
}   // namespace f4m_142b1cbc0

// @f4 0x142b1cbe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_accelerometerevent.cpp:49
namespace f4m_142b1cbf0 {
struct StaticDispatchReceiver_142b1cbf0State {};
struct StaticDispatchReceiver_142b1cbf0Target {};
class StaticDispatchReceiver_142b1cbf0 : public StaticDispatchReceiver_142b1cbf0State, public StaticDispatchReceiver_142b1cbf0Target {
public:
    void fl_events_AccelerometerEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cbf0::*AS3_ThunkFunc1_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_130() {
    AS3_ThunkFunc1_Method_10 = &StaticDispatchReceiver_142b1cbf0::fl_events_AccelerometerEvent_timestampSet;
}
}   // namespace f4m_142b1cbf0

// @f4 0x142b1cc10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,1,bool,Scaleform::GFx::AS3::Instances::fl_events::Event *>::Method''   as3_obj_events_eventdispatcher.cpp:65
namespace f4m_142b1cc20 {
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
    void fl_events_EventDispatcher_dispatchEvent();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_61)();

// stores a pointer to member
void init_Method_131()
{
    AS3_ThunkFunc1_Method_61 = &PmfOwner::fl_events_EventDispatcher_dispatchEvent;
}
}   // namespace f4m_142b1cc20

// @f4 0x142b1cc40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,2,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_eventdispatcher.cpp:66
namespace f4m_142b1cc50 {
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
    void fl_events_EventDispatcher_hasEventListener();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_62)();

// stores a pointer to member
void init_Method_132()
{
    AS3_ThunkFunc1_Method_62 = &PmfOwner::fl_events_EventDispatcher_hasEventListener;
}
}   // namespace f4m_142b1cc50

// @f4 0x142b1cc70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,4,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_eventdispatcher.cpp:68
namespace f4m_142b1cc80 {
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
    void fl_events_EventDispatcher_willTrigger();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_63)();

// stores a pointer to member
void init_Method_133()
{
    AS3_ThunkFunc1_Method_63 = &PmfOwner::fl_events_EventDispatcher_willTrigger;
}
}   // namespace f4m_142b1cc80

// @f4 0x142b1cca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_focusevent.cpp:44
namespace f4m_142b1ccb0 {
struct StaticDispatchReceiver_142b1ccb0State {};
struct StaticDispatchReceiver_142b1ccb0Target {};
class StaticDispatchReceiver_142b1ccb0 : public StaticDispatchReceiver_142b1ccb0State, public StaticDispatchReceiver_142b1ccb0Target {
public:
    void fl_events_FocusEvent_directionSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ccb0::*AS3_ThunkFunc1_Method_64)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_134() {
    AS3_ThunkFunc1_Method_64 = &StaticDispatchReceiver_142b1ccb0::fl_events_FocusEvent_directionSet;
}
}   // namespace f4m_142b1ccb0

// @f4 0x142b1ccd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_events_focusevent.cpp:46
namespace f4m_142b1cce0 {
struct StaticDispatchReceiver_142b1cce0State {};
struct StaticDispatchReceiver_142b1cce0Target {};
class StaticDispatchReceiver_142b1cce0 : public StaticDispatchReceiver_142b1cce0State, public StaticDispatchReceiver_142b1cce0Target {
public:
    void fl_events_FocusEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cce0::*AS3_ThunkFunc1_Method_53)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_135() {
    AS3_ThunkFunc1_Method_53 = &StaticDispatchReceiver_142b1cce0::fl_events_FocusEvent_keyCodeSet;
}
}   // namespace f4m_142b1cce0

// @f4 0x142b1cd00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interact   as3_obj_events_focusevent.cpp:48
namespace f4m_142b1cd10 {
struct StaticDispatchReceiver_142b1cd10State {};
struct StaticDispatchReceiver_142b1cd10Target {};
class StaticDispatchReceiver_142b1cd10 : public StaticDispatchReceiver_142b1cd10State, public StaticDispatchReceiver_142b1cd10Target {
public:
    void fl_events_FocusEvent_relatedObjectSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cd10::*AS3_ThunkFunc1_Method_65)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_136() {
    AS3_ThunkFunc1_Method_65 = &StaticDispatchReceiver_142b1cd10::fl_events_FocusEvent_relatedObjectSet;
}
}   // namespace f4m_142b1cd10

// @f4 0x142b1cd30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::FocusEvent,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_focusevent.cpp:50
namespace f4m_142b1cd40 {
struct StaticDispatchReceiver_142b1cd40State {};
struct StaticDispatchReceiver_142b1cd40Target {};
class StaticDispatchReceiver_142b1cd40 : public StaticDispatchReceiver_142b1cd40State, public StaticDispatchReceiver_142b1cd40Target {
public:
    void fl_events_FocusEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cd40::*AS3_ThunkFunc1_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_137() {
    AS3_ThunkFunc1_Method_5 = &StaticDispatchReceiver_142b1cd40::fl_events_FocusEvent_shiftKeySet;
}
}   // namespace f4m_142b1cd40

// @f4 0x142b1cd60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:51
namespace f4m_142b1cd70 {
struct StaticDispatchReceiver_142b1cd70State {};
struct StaticDispatchReceiver_142b1cd70Target {};
class StaticDispatchReceiver_142b1cd70 : public StaticDispatchReceiver_142b1cd70State, public StaticDispatchReceiver_142b1cd70Target {
public:
    void fl_events_GeolocationEvent_altitudeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cd70::*AS3_ThunkFunc1_Method_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_138() {
    AS3_ThunkFunc1_Method_26 = &StaticDispatchReceiver_142b1cd70::fl_events_GeolocationEvent_altitudeSet;
}
}   // namespace f4m_142b1cd70

// @f4 0x142b1cd90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:53
namespace f4m_142b1cda0 {
struct StaticDispatchReceiver_142b1cda0State {};
struct StaticDispatchReceiver_142b1cda0Target {};
class StaticDispatchReceiver_142b1cda0 : public StaticDispatchReceiver_142b1cda0State, public StaticDispatchReceiver_142b1cda0Target {
public:
    void fl_events_GeolocationEvent_headingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1cda0::*AS3_ThunkFunc1_Method_29)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_139() {
    AS3_ThunkFunc1_Method_29 = &StaticDispatchReceiver_142b1cda0::fl_events_GeolocationEvent_headingSet;
}
}   // namespace f4m_142b1cda0

// @f4 0x142b1cdc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:55
namespace f4m_142b1cdd0 {
struct StaticDispatchReceiver_142b1cdd0State {};
struct StaticDispatchReceiver_142b1cdd0Target {};
class StaticDispatchReceiver_142b1cdd0 : public StaticDispatchReceiver_142b1cdd0State, public StaticDispatchReceiver_142b1cdd0Target {
public:
    void fl_events_GeolocationEvent_horizontalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cdd0::*AS3_ThunkFunc1_Method_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_140() {
    AS3_ThunkFunc1_Method_33 = &StaticDispatchReceiver_142b1cdd0::fl_events_GeolocationEvent_horizontalAccuracySet;
}
}   // namespace f4m_142b1cdd0

// @f4 0x142b1cdf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:57
namespace f4m_142b1ce00 {
struct StaticDispatchReceiver_142b1ce00State {};
struct StaticDispatchReceiver_142b1ce00Target {};
class StaticDispatchReceiver_142b1ce00 : public StaticDispatchReceiver_142b1ce00State, public StaticDispatchReceiver_142b1ce00Target {
public:
    void fl_events_GeolocationEvent_latitudeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ce00::*AS3_ThunkFunc1_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_141() {
    AS3_ThunkFunc1_Method_38 = &StaticDispatchReceiver_142b1ce00::fl_events_GeolocationEvent_latitudeSet;
}
}   // namespace f4m_142b1ce00

// @f4 0x142b1ce20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:59
namespace f4m_142b1ce30 {
struct StaticDispatchReceiver_142b1ce30State {};
struct StaticDispatchReceiver_142b1ce30Target {};
class StaticDispatchReceiver_142b1ce30 : public StaticDispatchReceiver_142b1ce30State, public StaticDispatchReceiver_142b1ce30Target {
public:
    void fl_events_GeolocationEvent_longitudeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ce30::*AS3_ThunkFunc1_Method_43)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_142() {
    AS3_ThunkFunc1_Method_43 = &StaticDispatchReceiver_142b1ce30::fl_events_GeolocationEvent_longitudeSet;
}
}   // namespace f4m_142b1ce30

// @f4 0x142b1ce50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:61
namespace f4m_142b1ce60 {
struct StaticDispatchReceiver_142b1ce60State {};
struct StaticDispatchReceiver_142b1ce60Target {};
class StaticDispatchReceiver_142b1ce60 : public StaticDispatchReceiver_142b1ce60State, public StaticDispatchReceiver_142b1ce60Target {
public:
    void fl_events_GeolocationEvent_speedSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ce60::*AS3_ThunkFunc1_Method_47)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_143() {
    AS3_ThunkFunc1_Method_47 = &StaticDispatchReceiver_142b1ce60::fl_events_GeolocationEvent_speedSet;
}
}   // namespace f4m_142b1ce60

// @f4 0x142b1ce80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,13,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:63
namespace f4m_142b1ce90 {
struct StaticDispatchReceiver_142b1ce90State {};
struct StaticDispatchReceiver_142b1ce90Target {};
class StaticDispatchReceiver_142b1ce90 : public StaticDispatchReceiver_142b1ce90State, public StaticDispatchReceiver_142b1ce90Target {
public:
    void fl_events_GeolocationEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ce90::*AS3_ThunkFunc1_Method_54)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_144() {
    AS3_ThunkFunc1_Method_54 = &StaticDispatchReceiver_142b1ce90::fl_events_GeolocationEvent_timestampSet;
}
}   // namespace f4m_142b1ce90

// @f4 0x142b1ceb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent,15,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_geolocationevent.cpp:65
namespace f4m_142b1cec0 {
struct StaticDispatchReceiver_142b1cec0State {};
struct StaticDispatchReceiver_142b1cec0Target {};
class StaticDispatchReceiver_142b1cec0 : public StaticDispatchReceiver_142b1cec0State, public StaticDispatchReceiver_142b1cec0Target {
public:
    void fl_events_GeolocationEvent_verticalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cec0::*AS3_ThunkFunc1_Method_59)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_145() {
    AS3_ThunkFunc1_Method_59 = &StaticDispatchReceiver_142b1cec0::fl_events_GeolocationEvent_verticalAccuracySet;
}
}   // namespace f4m_142b1cec0

// @f4 0x142b1cee0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_gestureevent.cpp:54
namespace f4m_142b1cef0 {
struct StaticDispatchReceiver_142b1cef0State {};
struct StaticDispatchReceiver_142b1cef0Target {};
class StaticDispatchReceiver_142b1cef0 : public StaticDispatchReceiver_142b1cef0State, public StaticDispatchReceiver_142b1cef0Target {
public:
    void fl_events_GestureEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cef0::*AS3_ThunkFunc1_Method_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_146() {
    AS3_ThunkFunc1_Method_19 = &StaticDispatchReceiver_142b1cef0::fl_events_GestureEvent_altKeySet;
}
}   // namespace f4m_142b1cef0

// @f4 0x142b1cf10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_gestureevent.cpp:56
namespace f4m_142b1cf20 {
struct StaticDispatchReceiver_142b1cf20State {};
struct StaticDispatchReceiver_142b1cf20Target {};
class StaticDispatchReceiver_142b1cf20 : public StaticDispatchReceiver_142b1cf20State, public StaticDispatchReceiver_142b1cf20Target {
public:
    void fl_events_GestureEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cf20::*AS3_ThunkFunc1_Method_23)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_147() {
    AS3_ThunkFunc1_Method_23 = &StaticDispatchReceiver_142b1cf20::fl_events_GestureEvent_commandKeySet;
}
}   // namespace f4m_142b1cf20

// @f4 0x142b1cf40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,5,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_gestureevent.cpp:58
namespace f4m_142b1cf50 {
struct StaticDispatchReceiver_142b1cf50State {};
struct StaticDispatchReceiver_142b1cf50Target {};
class StaticDispatchReceiver_142b1cf50 : public StaticDispatchReceiver_142b1cf50State, public StaticDispatchReceiver_142b1cf50Target {
public:
    void fl_events_GestureEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cf50::*AS3_ThunkFunc1_Method_27)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_148() {
    AS3_ThunkFunc1_Method_27 = &StaticDispatchReceiver_142b1cf50::fl_events_GestureEvent_controlKeySet;
}
}   // namespace f4m_142b1cf50

// @f4 0x142b1cf70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_gestureevent.cpp:60
namespace f4m_142b1cf80 {
struct StaticDispatchReceiver_142b1cf80State {};
struct StaticDispatchReceiver_142b1cf80Target {};
class StaticDispatchReceiver_142b1cf80 : public StaticDispatchReceiver_142b1cf80State, public StaticDispatchReceiver_142b1cf80Target {
public:
    void fl_events_GestureEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1cf80::*AS3_ThunkFunc1_Method_31)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_149() {
    AS3_ThunkFunc1_Method_31 = &StaticDispatchReceiver_142b1cf80::fl_events_GestureEvent_ctrlKeySet;
}
}   // namespace f4m_142b1cf80

// @f4 0x142b1cfa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_gestureevent.cpp:62
namespace f4m_142b1cfb0 {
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
    void fl_events_GestureEvent_localXSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_35)();

// stores a pointer to member
void init_Method_150()
{
    AS3_ThunkFunc1_Method_35 = &PmfOwner::fl_events_GestureEvent_localXSet;
}
}   // namespace f4m_142b1cfb0

// @f4 0x142b1cfd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_gestureevent.cpp:64
namespace f4m_142b1cfe0 {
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
    void fl_events_GestureEvent_localYSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_40)();

// stores a pointer to member
void init_Method_151()
{
    AS3_ThunkFunc1_Method_40 = &PmfOwner::fl_events_GestureEvent_localYSet;
}
}   // namespace f4m_142b1cfe0

// @f4 0x142b1d000
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_gestureevent.cpp:66
namespace f4m_142b1d010 {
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
    void fl_events_GestureEvent_phaseSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_66)();

// stores a pointer to member
void init_Method_152()
{
    AS3_ThunkFunc1_Method_66 = &PmfOwner::fl_events_GestureEvent_phaseSet;
}
}   // namespace f4m_142b1d010

// @f4 0x142b1d030
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::GestureEvent,15,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_gestureevent.cpp:68
namespace f4m_142b1d040 {
struct StaticDispatchReceiver_142b1d040State {};
struct StaticDispatchReceiver_142b1d040Target {};
class StaticDispatchReceiver_142b1d040 : public StaticDispatchReceiver_142b1d040State, public StaticDispatchReceiver_142b1d040Target {
public:
    void fl_events_GestureEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d040::*AS3_ThunkFunc1_Method_49)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_153() {
    AS3_ThunkFunc1_Method_49 = &StaticDispatchReceiver_142b1d040::fl_events_GestureEvent_shiftKeySet;
}
}   // namespace f4m_142b1d040

// @f4 0x142b1d060
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_ioerrorevent.cpp:37
namespace f4m_142b1d070 {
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
    void fl_events_IOErrorEvent_textSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_67)();

// stores a pointer to member
void init_Method_154()
{
    AS3_ThunkFunc1_Method_67 = &PmfOwner::fl_events_IOErrorEvent_textSet;
}
}   // namespace f4m_142b1d070

// @f4 0x142b1d090
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_keyboardevent.cpp:52
namespace f4m_142b1d0a0 {
struct StaticDispatchReceiver_142b1d0a0State {};
struct StaticDispatchReceiver_142b1d0a0Target {};
class StaticDispatchReceiver_142b1d0a0 : public StaticDispatchReceiver_142b1d0a0State, public StaticDispatchReceiver_142b1d0a0Target {
public:
    void fl_events_KeyboardEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d0a0::*AS3_ThunkFunc1_Method_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_155() {
    AS3_ThunkFunc1_Method_36 = &StaticDispatchReceiver_142b1d0a0::fl_events_KeyboardEvent_altKeySet;
}
}   // namespace f4m_142b1d0a0

// @f4 0x142b1d0c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:54
namespace f4m_142b1d0d0 {
struct StaticDispatchReceiver_142b1d0d0State {};
struct StaticDispatchReceiver_142b1d0d0Target {};
class StaticDispatchReceiver_142b1d0d0 : public StaticDispatchReceiver_142b1d0d0State, public StaticDispatchReceiver_142b1d0d0Target {
public:
    void fl_events_KeyboardEvent_charCodeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1d0d0::*AS3_ThunkFunc1_Method_41)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_156() {
    AS3_ThunkFunc1_Method_41 = &StaticDispatchReceiver_142b1d0d0::fl_events_KeyboardEvent_charCodeSet;
}
}   // namespace f4m_142b1d0d0

// @f4 0x142b1d0f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,5,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_keyboardevent.cpp:56
namespace f4m_142b1d100 {
struct StaticDispatchReceiver_142b1d100State {};
struct StaticDispatchReceiver_142b1d100Target {};
class StaticDispatchReceiver_142b1d100 : public StaticDispatchReceiver_142b1d100State, public StaticDispatchReceiver_142b1d100Target {
public:
    void fl_events_KeyboardEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d100::*AS3_ThunkFunc1_Method_45)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_157() {
    AS3_ThunkFunc1_Method_45 = &StaticDispatchReceiver_142b1d100::fl_events_KeyboardEvent_commandKeySet;
}
}   // namespace f4m_142b1d100

// @f4 0x142b1d120
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_keyboardevent.cpp:58
namespace f4m_142b1d130 {
struct StaticDispatchReceiver_142b1d130State {};
struct StaticDispatchReceiver_142b1d130Target {};
class StaticDispatchReceiver_142b1d130 : public StaticDispatchReceiver_142b1d130State, public StaticDispatchReceiver_142b1d130Target {
public:
    void fl_events_KeyboardEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d130::*AS3_ThunkFunc1_Method_50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_158() {
    AS3_ThunkFunc1_Method_50 = &StaticDispatchReceiver_142b1d130::fl_events_KeyboardEvent_controlKeySet;
}
}   // namespace f4m_142b1d130

// @f4 0x142b1d150
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,9,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_keyboardevent.cpp:60
namespace f4m_142b1d160 {
struct StaticDispatchReceiver_142b1d160State {};
struct StaticDispatchReceiver_142b1d160Target {};
class StaticDispatchReceiver_142b1d160 : public StaticDispatchReceiver_142b1d160State, public StaticDispatchReceiver_142b1d160Target {
public:
    void fl_events_KeyboardEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d160::*AS3_ThunkFunc1_Method_57)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_159() {
    AS3_ThunkFunc1_Method_57 = &StaticDispatchReceiver_142b1d160::fl_events_KeyboardEvent_ctrlKeySet;
}
}   // namespace f4m_142b1d160

// @f4 0x142b1d180
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,11,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:62
namespace f4m_142b1d190 {
struct StaticDispatchReceiver_142b1d190State {};
struct StaticDispatchReceiver_142b1d190Target {};
class StaticDispatchReceiver_142b1d190 : public StaticDispatchReceiver_142b1d190State, public StaticDispatchReceiver_142b1d190Target {
public:
    void fl_events_KeyboardEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1d190::*AS3_ThunkFunc1_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_160() {
    AS3_ThunkFunc1_Method_2 = &StaticDispatchReceiver_142b1d190::fl_events_KeyboardEvent_keyCodeSet;
}
}   // namespace f4m_142b1d190

// @f4 0x142b1d1b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,13,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_events_keyboardevent.cpp:64
namespace f4m_142b1d1c0 {
struct StaticDispatchReceiver_142b1d1c0State {};
struct StaticDispatchReceiver_142b1d1c0Target {};
class StaticDispatchReceiver_142b1d1c0 : public StaticDispatchReceiver_142b1d1c0State, public StaticDispatchReceiver_142b1d1c0Target {
public:
    void fl_events_KeyboardEvent_keyLocationSet(void* event);
};

extern void (StaticDispatchReceiver_142b1d1c0::*AS3_ThunkFunc1_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_161() {
    AS3_ThunkFunc1_Method_8 = &StaticDispatchReceiver_142b1d1c0::fl_events_KeyboardEvent_keyLocationSet;
}
}   // namespace f4m_142b1d1c0

// @f4 0x142b1d1e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent,15,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_keyboardevent.cpp:66
namespace f4m_142b1d1f0 {
struct StaticDispatchReceiver_142b1d1f0State {};
struct StaticDispatchReceiver_142b1d1f0Target {};
class StaticDispatchReceiver_142b1d1f0 : public StaticDispatchReceiver_142b1d1f0State, public StaticDispatchReceiver_142b1d1f0Target {
public:
    void fl_events_KeyboardEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d1f0::*AS3_ThunkFunc1_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_162() {
    AS3_ThunkFunc1_Method_11 = &StaticDispatchReceiver_142b1d1f0::fl_events_KeyboardEvent_shiftKeySet;
}
}   // namespace f4m_142b1d1f0

// @f4 0x142b1d210
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:60
namespace f4m_142b1d220 {
struct StaticDispatchReceiver_142b1d220State {};
struct StaticDispatchReceiver_142b1d220Target {};
class StaticDispatchReceiver_142b1d220 : public StaticDispatchReceiver_142b1d220State, public StaticDispatchReceiver_142b1d220Target {
public:
    void fl_events_MouseEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d220::*AS3_ThunkFunc1_Method_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_163() {
    AS3_ThunkFunc1_Method_21 = &StaticDispatchReceiver_142b1d220::fl_events_MouseEvent_altKeySet;
}
}   // namespace f4m_142b1d220

// @f4 0x142b1d240
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:62
namespace f4m_142b1d250 {
struct StaticDispatchReceiver_142b1d250State {};
struct StaticDispatchReceiver_142b1d250Target {};
class StaticDispatchReceiver_142b1d250 : public StaticDispatchReceiver_142b1d250State, public StaticDispatchReceiver_142b1d250Target {
public:
    void fl_events_MouseEvent_buttonDownSet(void* event);
};

extern void (StaticDispatchReceiver_142b1d250::*AS3_ThunkFunc1_Method_25)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_164() {
    AS3_ThunkFunc1_Method_25 = &StaticDispatchReceiver_142b1d250::fl_events_MouseEvent_buttonDownSet;
}
}   // namespace f4m_142b1d250

// @f4 0x142b1d270
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,6,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:65
namespace f4m_142b1d280 {
struct StaticDispatchReceiver_142b1d280State {};
struct StaticDispatchReceiver_142b1d280Target {};
class StaticDispatchReceiver_142b1d280 : public StaticDispatchReceiver_142b1d280State, public StaticDispatchReceiver_142b1d280Target {
public:
    void fl_events_MouseEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d280::*AS3_ThunkFunc1_Method_30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_165() {
    AS3_ThunkFunc1_Method_30 = &StaticDispatchReceiver_142b1d280::fl_events_MouseEvent_commandKeySet;
}
}   // namespace f4m_142b1d280

// @f4 0x142b1d2a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,8,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:67
namespace f4m_142b1d2b0 {
struct StaticDispatchReceiver_142b1d2b0State {};
struct StaticDispatchReceiver_142b1d2b0Target {};
class StaticDispatchReceiver_142b1d2b0 : public StaticDispatchReceiver_142b1d2b0State, public StaticDispatchReceiver_142b1d2b0Target {
public:
    void fl_events_MouseEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d2b0::*AS3_ThunkFunc1_Method_34)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_166() {
    AS3_ThunkFunc1_Method_34 = &StaticDispatchReceiver_142b1d2b0::fl_events_MouseEvent_controlKeySet;
}
}   // namespace f4m_142b1d2b0

// @f4 0x142b1d2d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,10,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:69
namespace f4m_142b1d2e0 {
struct StaticDispatchReceiver_142b1d2e0State {};
struct StaticDispatchReceiver_142b1d2e0Target {};
class StaticDispatchReceiver_142b1d2e0 : public StaticDispatchReceiver_142b1d2e0State, public StaticDispatchReceiver_142b1d2e0Target {
public:
    void fl_events_MouseEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver_142b1d2e0::*AS3_ThunkFunc1_Method_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_167() {
    AS3_ThunkFunc1_Method_39 = &StaticDispatchReceiver_142b1d2e0::fl_events_MouseEvent_ctrlKeySet;
}
}   // namespace f4m_142b1d2e0

// @f4 0x142b1d300
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,16,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_mouseevent.cpp:75
namespace f4m_142b1d310 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_MouseEvent_localYSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_56)();

void init_Method_168()
{
    AS3_ThunkFunc1_Method_56 = &Handler::fl_events_MouseEvent_localYSet;
}
}   // namespace f4m_142b1d310

// @f4 0x142b1d330
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interac   as3_obj_events_mouseevent.cpp:77
namespace f4m_142b1d340 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_MouseEvent_relatedObjectSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_68)();

void init_Method_169()
{
    AS3_ThunkFunc1_Method_68 = &Handler::fl_events_MouseEvent_relatedObjectSet;
}
}   // namespace f4m_142b1d340

// @f4 0x142b1d360
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,20,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_mouseevent.cpp:79
namespace f4m_142b1d370 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_MouseEvent_shiftKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_7)();

void init_Method_170()
{
    AS3_ThunkFunc1_Method_7 = &Handler::fl_events_MouseEvent_shiftKeySet;
}
}   // namespace f4m_142b1d370

// @f4 0x142b1d390
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,12,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_events_mouseevent.cpp:71
namespace f4m_142b1d3a0 {
struct HandlerBase
{
    virtual void HandleEvent();
};

struct EventReceiver
{
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver
{
    void fl_events_MouseEvent_deltaSet();
};

typedef void (CallbackTarget::*EventCallback)();
extern EventCallback AS3_ThunkFunc1_Method_44;

void init_Method_171()
{
    AS3_ThunkFunc1_Method_44 = &CallbackTarget::fl_events_MouseEvent_deltaSet;
}
}   // namespace f4m_142b1d3a0

// @f4 0x142b1d3c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::MouseEvent,14,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_mouseevent.cpp:73
namespace f4m_142b1d3d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_MouseEvent_localXSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_48)();

void init_Method_172()
{
    AS3_ThunkFunc1_Method_48 = &Handler::fl_events_MouseEvent_localXSet;
}
}   // namespace f4m_142b1d3d0

// @f4 0x142b1d3f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_events_netstatusevent.cpp:36
namespace f4m_142b1d400 {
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
    void fl_events_NetStatusEvent_infoSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_69)();

// stores a pointer to member
void init_Method_173()
{
    AS3_ThunkFunc1_Method_69 = &PmfOwner::fl_events_NetStatusEvent_infoSet;
}
}   // namespace f4m_142b1d400

// @f4 0x142b1d420
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:41
namespace f4m_142b1d430 {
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
    void fl_events_PressAndTapGestureEvent_tapLocalXSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method)();

// stores a pointer to member
void init_Method_174()
{
    AS3_ThunkFunc1_Method = &PmfOwner::fl_events_PressAndTapGestureEvent_tapLocalXSet;
}
}   // namespace f4m_142b1d430

// @f4 0x142b1d450
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_pressandtapgestureevent.cpp:43
namespace f4m_142b1d460 {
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
    void fl_events_PressAndTapGestureEvent_tapLocalYSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_6)();

// stores a pointer to member
void init_Method_175()
{
    AS3_ThunkFunc1_Method_6 = &PmfOwner::fl_events_PressAndTapGestureEvent_tapLocalYSet;
}
}   // namespace f4m_142b1d460

// @f4 0x142b1d480
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_progressevent.cpp:39
namespace f4m_142b1d490 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_ProgressEvent_bytesLoadedSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_55)();

void init_Method_176()
{
    AS3_ThunkFunc1_Method_55 = &Handler::fl_events_ProgressEvent_bytesLoadedSet;
}
}   // namespace f4m_142b1d490

// @f4 0x142b1d4b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_progressevent.cpp:41
namespace f4m_142b1d4c0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_ProgressEvent_bytesTotalSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_60)();

void init_Method_177()
{
    AS3_ThunkFunc1_Method_60 = &Handler::fl_events_ProgressEvent_bytesTotalSet;
}
}   // namespace f4m_142b1d4c0

// @f4 0x142b1d4e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_statusevent.cpp:39
namespace f4m_142b1d4f0 {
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
    void fl_events_StatusEvent_codeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_70)();

// stores a pointer to member
void init_Method_178()
{
    AS3_ThunkFunc1_Method_70 = &PmfOwner::fl_events_StatusEvent_codeSet;
}
}   // namespace f4m_142b1d4f0

// @f4 0x142b1d510
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::StatusEvent,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_statusevent.cpp:41
namespace f4m_142b1d520 {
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
    void fl_events_StatusEvent_levelSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_71)();

// stores a pointer to member
void init_Method_179()
{
    AS3_ThunkFunc1_Method_71 = &PmfOwner::fl_events_StatusEvent_levelSet;
}
}   // namespace f4m_142b1d520

// @f4 0x142b1d540
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TextEvent,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_events_textevent.cpp:37
namespace f4m_142b1d550 {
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
    void fl_events_TextEvent_textSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_72)();

// stores a pointer to member
void init_Method_180()
{
    AS3_ThunkFunc1_Method_72 = &PmfOwner::fl_events_TextEvent_textSet;
}
}   // namespace f4m_142b1d550

// @f4 0x142b1d570
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:67
namespace f4m_142b1d580 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_altKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_17)();

void init_Method_181()
{
    AS3_ThunkFunc1_Method_17 = &Handler::fl_events_TouchEvent_altKeySet;
}
}   // namespace f4m_142b1d580

// @f4 0x142b1d5a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:69
namespace f4m_142b1d5b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_commandKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_20)();

void init_Method_182()
{
    AS3_ThunkFunc1_Method_20 = &Handler::fl_events_TouchEvent_commandKeySet;
}
}   // namespace f4m_142b1d5b0

// @f4 0x142b1d5d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,5,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:71
namespace f4m_142b1d5e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_controlKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_24)();

void init_Method_183()
{
    AS3_ThunkFunc1_Method_24 = &Handler::fl_events_TouchEvent_controlKeySet;
}
}   // namespace f4m_142b1d5e0

// @f4 0x142b1d600
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:73
namespace f4m_142b1d610 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_ctrlKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_28)();

void init_Method_184()
{
    AS3_ThunkFunc1_Method_28 = &Handler::fl_events_TouchEvent_ctrlKeySet;
}
}   // namespace f4m_142b1d610

// @f4 0x142b1d630
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,9,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:75
namespace f4m_142b1d640 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_isPrimaryTouchPointSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_32)();

void init_Method_185()
{
    AS3_ThunkFunc1_Method_32 = &Handler::fl_events_TouchEvent_isPrimaryTouchPointSet;
}
}   // namespace f4m_142b1d640

// @f4 0x142b1d660
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,17,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_touchevent.cpp:83
namespace f4m_142b1d670 {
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
    void fl_events_TouchEvent_pressureSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_51)();

// stores a pointer to member
void init_Method_186()
{
    AS3_ThunkFunc1_Method_51 = &PmfOwner::fl_events_TouchEvent_pressureSet;
}
}   // namespace f4m_142b1d670

// @f4 0x142b1d690
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,19,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interac   as3_obj_events_touchevent.cpp:85
namespace f4m_142b1d6a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_relatedObjectSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_73)();

void init_Method_187()
{
    AS3_ThunkFunc1_Method_73 = &Handler::fl_events_TouchEvent_relatedObjectSet;
}
}   // namespace f4m_142b1d6a0

// @f4 0x142b1d6c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,21,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:87
namespace f4m_142b1d6d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_shiftKeySet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_3)();

void init_Method_188()
{
    AS3_ThunkFunc1_Method_3 = &Handler::fl_events_TouchEvent_shiftKeySet;
}
}   // namespace f4m_142b1d6d0

// @f4 0x142b1d6f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,23,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_touchevent.cpp:89
namespace f4m_142b1d700 {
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
    void fl_events_TouchEvent_sizeXSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_9)();

// stores a pointer to member
void init_Method_189()
{
    AS3_ThunkFunc1_Method_9 = &PmfOwner::fl_events_TouchEvent_sizeXSet;
}
}   // namespace f4m_142b1d700

// @f4 0x142b1d720
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,25,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_touchevent.cpp:91
namespace f4m_142b1d730 {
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
    void fl_events_TouchEvent_sizeYSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_12)();

// stores a pointer to member
void init_Method_190()
{
    AS3_ThunkFunc1_Method_12 = &PmfOwner::fl_events_TouchEvent_sizeYSet;
}
}   // namespace f4m_142b1d730

// @f4 0x142b1d750
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,29,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_events_touchevent.cpp:95
namespace f4m_142b1d760 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_touchPointIDSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_13)();

void init_Method_191()
{
    AS3_ThunkFunc1_Method_13 = &Handler::fl_events_TouchEvent_touchPointIDSet;
}
}   // namespace f4m_142b1d760

// @f4 0x142b1d780
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_events_touchevent.cpp:77
namespace f4m_142b1d790 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TouchEvent_isRelatedObjectInaccessibleSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_37)();

void init_Method_192()
{
    AS3_ThunkFunc1_Method_37 = &Handler::fl_events_TouchEvent_isRelatedObjectInaccessibleSet;
}
}   // namespace f4m_142b1d790

// @f4 0x142b1d7b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,13,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_touchevent.cpp:79
namespace f4m_142b1d7c0 {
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
    void fl_events_TouchEvent_localXSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_42)();

// stores a pointer to member
void init_Method_193()
{
    AS3_ThunkFunc1_Method_42 = &PmfOwner::fl_events_TouchEvent_localXSet;
}
}   // namespace f4m_142b1d7c0

// @f4 0x142b1d7e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TouchEvent,15,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_touchevent.cpp:81
namespace f4m_142b1d7f0 {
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
    void fl_events_TouchEvent_localYSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_46)();

// stores a pointer to member
void init_Method_194()
{
    AS3_ThunkFunc1_Method_46 = &PmfOwner::fl_events_TouchEvent_localYSet;
}
}   // namespace f4m_142b1d7f0

// @f4 0x142b1d810
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_transformgestureevent.cpp:45
namespace f4m_142b1d820 {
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
    void fl_events_TransformGestureEvent_offsetXSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_14)();

// stores a pointer to member
void init_Method_195()
{
    AS3_ThunkFunc1_Method_14 = &PmfOwner::fl_events_TransformGestureEvent_offsetXSet;
}
}   // namespace f4m_142b1d820

// @f4 0x142b1d840
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_transformgestureevent.cpp:47
namespace f4m_142b1d850 {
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
    void fl_events_TransformGestureEvent_offsetYSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_15)();

// stores a pointer to member
void init_Method_196()
{
    AS3_ThunkFunc1_Method_15 = &PmfOwner::fl_events_TransformGestureEvent_offsetYSet;
}
}   // namespace f4m_142b1d850

// @f4 0x142b1d870
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_transformgestureevent.cpp:49
namespace f4m_142b1d880 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TransformGestureEvent_rotationSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_16)();

void init_Method_197()
{
    AS3_ThunkFunc1_Method_16 = &Handler::fl_events_TransformGestureEvent_rotationSet;
}
}   // namespace f4m_142b1d880

// @f4 0x142b1d8a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_transformgestureevent.cpp:51
namespace f4m_142b1d8b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TransformGestureEvent_scaleXSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_18)();

void init_Method_198()
{
    AS3_ThunkFunc1_Method_18 = &Handler::fl_events_TransformGestureEvent_scaleXSet;
}
}   // namespace f4m_142b1d8b0

// @f4 0x142b1d8d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_events_transformgestureevent.cpp:53
namespace f4m_142b1d8e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_events_TransformGestureEvent_scaleYSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_22)();

void init_Method_199()
{
    AS3_ThunkFunc1_Method_22 = &Handler::fl_events_TransformGestureEvent_scaleYSet;
}
}   // namespace f4m_142b1d8e0

// @f4 0x142b1d900
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_events::Event,7,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_events_event.cpp:52
namespace f4m_142b1d910 {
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
    void fl_events_Event_formatToString();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method)();

// stores a pointer to member
void init_Method_200()
{
    AS3_ThunkFunc2_Method = &PmfOwner::fl_events_Event_formatToString;
}
}   // namespace f4m_142b1d910

// @f4 0x142b1d930
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx   as3_obj_events_eventdispatcher.cpp:67
namespace f4m_142b1d940 {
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
    void fl_events_EventDispatcher_removeEventListener();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method)();

// stores a pointer to member
void init_Method_201()
{
    AS3_ThunkFunc3_Method = &PmfOwner::fl_events_EventDispatcher_removeEventListener;
}
}   // namespace f4m_142b1d940

// @f4 0x142b1d960
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx   as3_obj_events_eventdispatcher.cpp:64
namespace f4m_142b1d970 {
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
    void fl_events_EventDispatcher_addEventListener();
};

extern void (PmfOwner::*AS3_ThunkFunc5_Method)();

// stores a pointer to member
void init_Method_202()
{
    AS3_ThunkFunc5_Method = &PmfOwner::fl_events_EventDispatcher_addEventListener;
}
}   // namespace f4m_142b1d970
