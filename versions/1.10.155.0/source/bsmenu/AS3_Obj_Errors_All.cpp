#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422cfc20
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::MakeClassTraits   as3_obj_errors_ioerror.cpp:44
namespace f4m_1422cfc30 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfc30)

struct Heap_1422cfc30 {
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

struct VM_1422cfc30 {
    uint64_t f0[6];
    Heap_1422cfc30* MHeap;
};

struct Traits_1422cfc30 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfc30 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfc30 {
    uint8_t data[80];
};

struct Pickable_1422cfc30 {
    Traits_1422cfc30* p;
    Pickable_1422cfc30(Traits_1422cfc30* q) : p(q) {}
    Pickable_1422cfc30(const Pickable_1422cfc30& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_IOErrorCI;
extern "C" void* DAT_142ee67a0;
extern "C" void fl_Error_ctor(Traits_1422cfc30* t, VM_1422cfc30* vm, void* ci);
extern "C" InstTraits_1422cfc30* fl_Error_ctor_2(InstTraits_1422cfc30* t, VM_1422cfc30* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422cfc30* t, InstTraits_1422cfc30* it);
extern "C" void AS3_Class_ctor(Ctor_1422cfc30* c, Traits_1422cfc30* t);

Pickable_1422cfc30 fl_errors_IOError_MakeClassTraits(VM_1422cfc30& vm) {
    Heap_1422cfc30* heap = vm.MHeap;
    Traits_1422cfc30* mem = static_cast<Traits_1422cfc30*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfc30 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_IOErrorCI), mem->vftable = &DAT_142ee67a0, mem) : nullptr);
    InstTraits_1422cfc30* mem2 = static_cast<InstTraits_1422cfc30*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_IOErrorCI) : nullptr);
    Ctor_1422cfc30* mem3 = static_cast<Ctor_1422cfc30*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfc30

// @f4 0x1422cfd00
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::MakeClassTraits   as3_obj_errors_eoferror.cpp:44
namespace f4m_1422cfd10 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfd10)

struct Heap_1422cfd10 {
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

struct VM_1422cfd10 {
    uint64_t f0[6];
    Heap_1422cfd10* MHeap;
};

struct Traits_1422cfd10 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfd10 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfd10 {
    uint8_t data[80];
};

struct Pickable_1422cfd10 {
    Traits_1422cfd10* p;
    Pickable_1422cfd10(Traits_1422cfd10* q) : p(q) {}
    Pickable_1422cfd10(const Pickable_1422cfd10& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_EOFErrorCI;
extern "C" void* DAT_142ee6800;
extern "C" void fl_Error_ctor(Traits_1422cfd10* t, VM_1422cfd10* vm, void* ci);
extern "C" InstTraits_1422cfd10* fl_Error_ctor_2(InstTraits_1422cfd10* t, VM_1422cfd10* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422cfd10* t, InstTraits_1422cfd10* it);
extern "C" void AS3_Class_ctor(Ctor_1422cfd10* c, Traits_1422cfd10* t);

Pickable_1422cfd10 fl_errors_EOFError_MakeClassTraits(VM_1422cfd10& vm) {
    Heap_1422cfd10* heap = vm.MHeap;
    Traits_1422cfd10* mem = static_cast<Traits_1422cfd10*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfd10 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_EOFErrorCI), mem->vftable = &DAT_142ee6800, mem) : nullptr);
    InstTraits_1422cfd10* mem2 = static_cast<InstTraits_1422cfd10*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_EOFErrorCI) : nullptr);
    Ctor_1422cfd10* mem3 = static_cast<Ctor_1422cfd10*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfd10

// @f4 0x1422cfde0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::MakeClassTraits   as3_obj_errors_illegaloperationerror.cpp:44
namespace f4m_1422cfdf0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfdf0)

struct Heap_1422cfdf0 {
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

struct VM_1422cfdf0 {
    uint64_t f0[6];
    Heap_1422cfdf0* MHeap;
};

struct Traits_1422cfdf0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfdf0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfdf0 {
    uint8_t data[80];
};

struct Pickable_1422cfdf0 {
    Traits_1422cfdf0* p;
    Pickable_1422cfdf0(Traits_1422cfdf0* q) : p(q) {}
    Pickable_1422cfdf0(const Pickable_1422cfdf0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_IllegalOperationErrorCI;
extern "C" void* DAT_142ee66e0;
extern "C" void fl_Error_ctor(Traits_1422cfdf0* t, VM_1422cfdf0* vm, void* ci);
extern "C" InstTraits_1422cfdf0* fl_Error_ctor_2(InstTraits_1422cfdf0* t, VM_1422cfdf0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422cfdf0* t, InstTraits_1422cfdf0* it);
extern "C" void AS3_Class_ctor(Ctor_1422cfdf0* c, Traits_1422cfdf0* t);

Pickable_1422cfdf0 fl_errors_IllegalOperationError_MakeClassTraits(VM_1422cfdf0& vm) {
    Heap_1422cfdf0* heap = vm.MHeap;
    Traits_1422cfdf0* mem = static_cast<Traits_1422cfdf0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfdf0 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_IllegalOperationErrorCI), mem->vftable = &DAT_142ee66e0, mem) : nullptr);
    InstTraits_1422cfdf0* mem2 = static_cast<InstTraits_1422cfdf0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_IllegalOperationErrorCI) : nullptr);
    Ctor_1422cfdf0* mem3 = static_cast<Ctor_1422cfdf0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfdf0

// @f4 0x1422cfec0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::MakeClassTraits   as3_obj_errors_memoryerror.cpp:44
namespace f4m_1422cfed0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfed0)

struct Heap_1422cfed0 {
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

struct VM_1422cfed0 {
    uint64_t f0[6];
    Heap_1422cfed0* MHeap;
};

struct Traits_1422cfed0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cfed0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cfed0 {
    uint8_t data[80];
};

struct Pickable_1422cfed0 {
    Traits_1422cfed0* p;
    Pickable_1422cfed0(Traits_1422cfed0* q) : p(q) {}
    Pickable_1422cfed0(const Pickable_1422cfed0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_MemoryErrorCI;
extern "C" void* DAT_142ee6860;
extern "C" void fl_Error_ctor(Traits_1422cfed0* t, VM_1422cfed0* vm, void* ci);
extern "C" InstTraits_1422cfed0* fl_Error_ctor_2(InstTraits_1422cfed0* t, VM_1422cfed0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422cfed0* t, InstTraits_1422cfed0* it);
extern "C" void AS3_Class_ctor(Ctor_1422cfed0* c, Traits_1422cfed0* t);

Pickable_1422cfed0 fl_errors_MemoryError_MakeClassTraits(VM_1422cfed0& vm) {
    Heap_1422cfed0* heap = vm.MHeap;
    Traits_1422cfed0* mem = static_cast<Traits_1422cfed0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cfed0 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_MemoryErrorCI), mem->vftable = &DAT_142ee6860, mem) : nullptr);
    InstTraits_1422cfed0* mem2 = static_cast<InstTraits_1422cfed0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_MemoryErrorCI) : nullptr);
    Ctor_1422cfed0* mem3 = static_cast<Ctor_1422cfed0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cfed0

// @f4 0x1422cffa0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::MakeClassTraits   as3_obj_errors_scripttimeouterror.cpp:44
namespace f4m_1422cffb0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cffb0)

struct Heap_1422cffb0 {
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

struct VM_1422cffb0 {
    uint64_t f0[6];
    Heap_1422cffb0* MHeap;
};

struct Traits_1422cffb0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422cffb0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422cffb0 {
    uint8_t data[80];
};

struct Pickable_1422cffb0 {
    Traits_1422cffb0* p;
    Pickable_1422cffb0(Traits_1422cffb0* q) : p(q) {}
    Pickable_1422cffb0(const Pickable_1422cffb0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_ScriptTimeoutErrorCI;
extern "C" void* DAT_142ee68c0;
extern "C" void fl_Error_ctor(Traits_1422cffb0* t, VM_1422cffb0* vm, void* ci);
extern "C" InstTraits_1422cffb0* fl_Error_ctor_2(InstTraits_1422cffb0* t, VM_1422cffb0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422cffb0* t, InstTraits_1422cffb0* it);
extern "C" void AS3_Class_ctor(Ctor_1422cffb0* c, Traits_1422cffb0* t);

Pickable_1422cffb0 fl_errors_ScriptTimeoutError_MakeClassTraits(VM_1422cffb0& vm) {
    Heap_1422cffb0* heap = vm.MHeap;
    Traits_1422cffb0* mem = static_cast<Traits_1422cffb0*>(heap->Alloc(0xd0, 0));
    Pickable_1422cffb0 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_ScriptTimeoutErrorCI), mem->vftable = &DAT_142ee68c0, mem) : nullptr);
    InstTraits_1422cffb0* mem2 = static_cast<InstTraits_1422cffb0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_ScriptTimeoutErrorCI) : nullptr);
    Ctor_1422cffb0* mem3 = static_cast<Ctor_1422cffb0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422cffb0

// @f4 0x1422d0080
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::MakeClassTraits   as3_obj_errors_stackoverflowerror.cpp:44
namespace f4m_1422d0090 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0090)

struct Heap_1422d0090 {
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

struct VM_1422d0090 {
    uint64_t f0[6];
    Heap_1422d0090* MHeap;
};

struct Traits_1422d0090 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422d0090 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422d0090 {
    uint8_t data[80];
};

struct Pickable_1422d0090 {
    Traits_1422d0090* p;
    Pickable_1422d0090(Traits_1422d0090* q) : p(q) {}
    Pickable_1422d0090(const Pickable_1422d0090& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_StackOverflowErrorCI;
extern "C" void* DAT_142ee6920;
extern "C" void fl_Error_ctor(Traits_1422d0090* t, VM_1422d0090* vm, void* ci);
extern "C" InstTraits_1422d0090* fl_Error_ctor_2(InstTraits_1422d0090* t, VM_1422d0090* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422d0090* t, InstTraits_1422d0090* it);
extern "C" void AS3_Class_ctor(Ctor_1422d0090* c, Traits_1422d0090* t);

Pickable_1422d0090 fl_errors_StackOverflowError_MakeClassTraits(VM_1422d0090& vm) {
    Heap_1422d0090* heap = vm.MHeap;
    Traits_1422d0090* mem = static_cast<Traits_1422d0090*>(heap->Alloc(0xd0, 0));
    Pickable_1422d0090 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_StackOverflowErrorCI), mem->vftable = &DAT_142ee6920, mem) : nullptr);
    InstTraits_1422d0090* mem2 = static_cast<InstTraits_1422d0090*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_StackOverflowErrorCI) : nullptr);
    Ctor_1422d0090* mem3 = static_cast<Ctor_1422d0090*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422d0090

// @f4 0x1422d0160
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::MakeClassTraits   as3_obj_errors_invalidswferror.cpp:44
namespace f4m_1422d0170 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0170)

struct Heap_1422d0170 {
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

struct VM_1422d0170 {
    uint64_t f0[6];
    Heap_1422d0170* MHeap;
};

struct Traits_1422d0170 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422d0170 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422d0170 {
    uint8_t data[80];
};

struct Pickable_1422d0170 {
    Traits_1422d0170* p;
    Pickable_1422d0170(Traits_1422d0170* q) : p(q) {}
    Pickable_1422d0170(const Pickable_1422d0170& o) : p(o.p) {}
};

extern "C" void* AS3_fl_errors_InvalidSWFErrorCI;
extern "C" void* DAT_142ee6740;
extern "C" void fl_Error_ctor(Traits_1422d0170* t, VM_1422d0170* vm, void* ci);
extern "C" InstTraits_1422d0170* fl_Error_ctor_2(InstTraits_1422d0170* t, VM_1422d0170* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422d0170* t, InstTraits_1422d0170* it);
extern "C" void AS3_Class_ctor(Ctor_1422d0170* c, Traits_1422d0170* t);

Pickable_1422d0170 fl_errors_InvalidSWFError_MakeClassTraits(VM_1422d0170& vm) {
    Heap_1422d0170* heap = vm.MHeap;
    Traits_1422d0170* mem = static_cast<Traits_1422d0170*>(heap->Alloc(0xd0, 0));
    Pickable_1422d0170 result(mem ? (fl_Error_ctor(mem, &vm, &AS3_fl_errors_InvalidSWFErrorCI), mem->vftable = &DAT_142ee6740, mem) : nullptr);
    InstTraits_1422d0170* mem2 = static_cast<InstTraits_1422d0170*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Error_ctor_2(mem2, &vm, &AS3_fl_errors_InvalidSWFErrorCI) : nullptr);
    Ctor_1422d0170* mem3 = static_cast<Ctor_1422d0170*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422d0170

// @f4 0x1422d0240
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::EOFError   as3_obj_errors_eoferror.cpp:37
namespace f4m_1422d0250 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Error_ctor(ConstructedObject* object);

extern const char DAT_142ee6800;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_errors_EOFError_ctor(ConstructedObject* object)
{
    fl_Error_ctor(object);
    object->vtable = &DAT_142ee6800;
    return object;
}
}   // namespace f4m_1422d0250

// @f4 0x1422d0270
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::IOError   as3_obj_errors_ioerror.cpp:37
namespace f4m_1422d0280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee67a0[];
void fl_Error_ctor(void*);

void* fl_errors_IOError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee67a0;
    return apArg1;
}
}   // namespace f4m_1422d0280

// @f4 0x1422d02a0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::IllegalOperationError   as3_obj_errors_illegaloperationerror.cpp:37
namespace f4m_1422d02b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee66e0[];
void fl_Error_ctor(void*);

void* fl_errors_IllegalOperationError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee66e0;
    return apArg1;
}
}   // namespace f4m_1422d02b0

// @f4 0x1422d02d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::InvalidSWFError   as3_obj_errors_invalidswferror.cpp:37
namespace f4m_1422d02e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6740[];
void fl_Error_ctor(void*);

void* fl_errors_InvalidSWFError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6740;
    return apArg1;
}
}   // namespace f4m_1422d02e0

// @f4 0x1422d0300
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::MemoryError   as3_obj_errors_memoryerror.cpp:37
namespace f4m_1422d0310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6860[];
void fl_Error_ctor(void*);

void* fl_errors_MemoryError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6860;
    return apArg1;
}
}   // namespace f4m_1422d0310

// @f4 0x1422d0330
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::ScriptTimeoutError   as3_obj_errors_scripttimeouterror.cpp:37
namespace f4m_1422d0340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee68c0[];
void fl_Error_ctor(void*);

void* fl_errors_ScriptTimeoutError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee68c0;
    return apArg1;
}
}   // namespace f4m_1422d0340

// @f4 0x1422d0360
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::StackOverflowError   as3_obj_errors_stackoverflowerror.cpp:37
namespace f4m_1422d0370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6920[];
void fl_Error_ctor(void*);

void* fl_errors_StackOverflowError_ctor(Object* apArg1)
{
    fl_Error_ctor(apArg1);
    apArg1->m0 = DAT_142ee6920;
    return apArg1;
}
}   // namespace f4m_1422d0370

// @f4 0x1422d0390
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::~EOFError
namespace f4m_1422d03a0 {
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

struct __declspec(novtable) TraitsSub_1422d03a0 : public Traits {
    virtual ~TraitsSub_1422d03a0();
};

TraitsSub_1422d03a0::~TraitsSub_1422d03a0() {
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
}   // namespace f4m_1422d03a0

// @f4 0x1422d03f0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::~IOError
namespace f4m_1422d0400 {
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

struct __declspec(novtable) TraitsSub_1422d0400 : public Traits {
    virtual ~TraitsSub_1422d0400();
};

TraitsSub_1422d0400::~TraitsSub_1422d0400() {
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
}   // namespace f4m_1422d0400

// @f4 0x1422d0450
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::~IllegalOperationError
namespace f4m_1422d0460 {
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

struct __declspec(novtable) TraitsSub_1422d0460 : public Traits {
    virtual ~TraitsSub_1422d0460();
};

TraitsSub_1422d0460::~TraitsSub_1422d0460() {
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
}   // namespace f4m_1422d0460

// @f4 0x1422d04b0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::~InvalidSWFError
namespace f4m_1422d04c0 {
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

struct __declspec(novtable) TraitsSub_1422d04c0 : public Traits {
    virtual ~TraitsSub_1422d04c0();
};

TraitsSub_1422d04c0::~TraitsSub_1422d04c0() {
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
}   // namespace f4m_1422d04c0

// @f4 0x1422d0510
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::~MemoryError
namespace f4m_1422d0520 {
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

struct __declspec(novtable) TraitsSub_1422d0520 : public Traits {
    virtual ~TraitsSub_1422d0520();
};

TraitsSub_1422d0520::~TraitsSub_1422d0520() {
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
}   // namespace f4m_1422d0520

// @f4 0x1422d0570
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::~ScriptTimeoutError
namespace f4m_1422d0580 {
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

struct __declspec(novtable) TraitsSub_1422d0580 : public Traits {
    virtual ~TraitsSub_1422d0580();
};

TraitsSub_1422d0580::~TraitsSub_1422d0580() {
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
}   // namespace f4m_1422d0580

// @f4 0x1422d05d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::~StackOverflowError
namespace f4m_1422d05e0 {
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

struct __declspec(novtable) TraitsSub_1422d05e0 : public Traits {
    virtual ~TraitsSub_1422d05e0();
};

TraitsSub_1422d05e0::~TraitsSub_1422d05e0() {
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
}   // namespace f4m_1422d05e0

// @f4 0x1422d0630
// Scaleform::GFx::AS3::ClassTraits::fl_errors::EOFError::`scalar deleting destructor'
namespace f4m_1422d0640 {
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

Traits* target_1422d0640(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0640

// @f4 0x1422d06a0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IOError::`scalar deleting destructor'
namespace f4m_1422d06b0 {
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

Traits* target_1422d06b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d06b0

// @f4 0x1422d0710
// Scaleform::GFx::AS3::ClassTraits::fl_errors::IllegalOperationError::`scalar deleting destructor'
namespace f4m_1422d0720 {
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

Traits* target_1422d0720(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0720

// @f4 0x1422d0780
// Scaleform::GFx::AS3::ClassTraits::fl_errors::InvalidSWFError::`scalar deleting destructor'
namespace f4m_1422d0790 {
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

Traits* target_1422d0790(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0790

// @f4 0x1422d07f0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::MemoryError::`scalar deleting destructor'
namespace f4m_1422d0800 {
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

Traits* target_1422d0800(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0800

// @f4 0x1422d0860
// Scaleform::GFx::AS3::ClassTraits::fl_errors::ScriptTimeoutError::`scalar deleting destructor'
namespace f4m_1422d0870 {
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

Traits* target_1422d0870(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0870

// @f4 0x1422d08d0
// Scaleform::GFx::AS3::ClassTraits::fl_errors::StackOverflowError::`scalar deleting destructor'
namespace f4m_1422d08e0 {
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

Traits* target_1422d08e0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d08e0
