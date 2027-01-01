#include "f4_common.h"
#include <new>
#include <cstdint>
#include <string.h>

// @f4 0x14229bb40
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,4,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14229bb50 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bb50
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method)(args.Result, args.a0);
}
}   // namespace f4m_14229bb50

// @f4 0x14229bc20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14229bc30 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_2)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bc30
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_2)(args.Result, args.a0);
}
}   // namespace f4m_14229bc30

// @f4 0x14229bd00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,8,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14229bd10 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_3)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bd10
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_3)(args.Result, args.a0);
}
}   // namespace f4m_14229bd10

// @f4 0x14229bd70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,9,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14229bd80 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580c48;
extern void (*AS3_ThunkFunc0_Method)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method(DAT_146580c48 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229bd80

// @f4 0x14229bd90
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14229bda0 {
extern "C" int32_t DAT_146580c58;
extern "C" void (*AS3_ThunkFunc2_Method)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method(DAT_146580c58 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229bda0

// @f4 0x14229bdb0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::MakeClassTraits   as3_obj_utils_endian.cpp:64
namespace f4m_14229bdc0 {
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
extern const ClassInfo AS3_fl_utils_EndianCI;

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
extern const void* const DAT_142ee23a0[];
extern const void* const DAT_142ee2400[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Endian : public Traits
{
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

namespace fl_utils
{
class Endian : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Endian(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee23a0;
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
class EndianClass : public Class
{
public:
    __declspec(nothrow) explicit EndianClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee2400;
        bigEndian = "bigEndian";
        littleEndian = "littleEndian";
    }

private:
    const char* bigEndian;
    const char* littleEndian;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229bdc0
Pickable<Traits> Endian::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Endian), 0)) Endian(vm, AS3_fl_utils_EndianCI));
    InstanceTraits::fl_utils::Endian* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Endian), 0)) InstanceTraits::fl_utils::Endian;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_utils_EndianCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EndianClass), 0)) EndianClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229bdc0

// @f4 0x14229bf20
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,0,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14229bf30 {
extern "C" int32_t DAT_146580e88;
extern "C" void (*AS3_ThunkFunc2_Method_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_2(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_2(DAT_146580e88 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229bf30

// @f4 0x14229c150
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::MakeClassTraits   as3_obj_utils_idatainput.cpp:95
namespace f4m_14229c160 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c160)

struct Heap_14229c160 {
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

struct VM_14229c160 {
    uint64_t f0[6];
    Heap_14229c160* MHeap;
};

struct Traits_14229c160 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c160 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c160 {
    uint8_t data[80];
};

struct Pickable_14229c160 {
    Traits_14229c160* p;
    Pickable_14229c160(Traits_14229c160* q) : p(q) {}
    Pickable_14229c160(const Pickable_14229c160& o) : p(o.p) {}
};

extern "C" void* AS3_fl_utils_IDataInputCI;
extern "C" void* DAT_142ee24d0;
extern "C" void fl_Object_ctor(Traits_14229c160* t, VM_14229c160* vm, void* ci);
extern "C" InstTraits_14229c160* InstanceTraits_Interface_ctor(InstTraits_14229c160* t, VM_14229c160* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14229c160* t, InstTraits_14229c160* it);
extern "C" void AS3_Class_ctor(Ctor_14229c160* c, Traits_14229c160* t);

Pickable_14229c160 fl_utils_IDataInput_MakeClassTraits(VM_14229c160& vm) {
    Heap_14229c160* heap = vm.MHeap;
    Traits_14229c160* mem = static_cast<Traits_14229c160*>(heap->Alloc(0xd0, 0));
    Pickable_14229c160 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_utils_IDataInputCI), mem->vftable = &DAT_142ee24d0, mem) : nullptr);
    InstTraits_14229c160* mem2 = static_cast<InstTraits_14229c160*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_utils_IDataInputCI) : nullptr);
    Ctor_14229c160* mem3 = static_cast<Ctor_14229c160*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c160

// @f4 0x14229c4a0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::MakeClassTraits   as3_obj_utils_idataoutput.cpp:89
namespace f4m_14229c4b0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c4b0)

struct Heap_14229c4b0 {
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

struct VM_14229c4b0 {
    uint64_t f0[6];
    Heap_14229c4b0* MHeap;
};

struct Traits_14229c4b0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c4b0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c4b0 {
    uint8_t data[80];
};

struct Pickable_14229c4b0 {
    Traits_14229c4b0* p;
    Pickable_14229c4b0(Traits_14229c4b0* q) : p(q) {}
    Pickable_14229c4b0(const Pickable_14229c4b0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_utils_IDataOutputCI;
extern "C" void* DAT_142ee2530;
extern "C" void fl_Object_ctor(Traits_14229c4b0* t, VM_14229c4b0* vm, void* ci);
extern "C" InstTraits_14229c4b0* InstanceTraits_Interface_ctor(InstTraits_14229c4b0* t, VM_14229c4b0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14229c4b0* t, InstTraits_14229c4b0* it);
extern "C" void AS3_Class_ctor(Ctor_14229c4b0* c, Traits_14229c4b0* t);

Pickable_14229c4b0 fl_utils_IDataOutput_MakeClassTraits(VM_14229c4b0& vm) {
    Heap_14229c4b0* heap = vm.MHeap;
    Traits_14229c4b0* mem = static_cast<Traits_14229c4b0*>(heap->Alloc(0xd0, 0));
    Pickable_14229c4b0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_utils_IDataOutputCI), mem->vftable = &DAT_142ee2530, mem) : nullptr);
    InstTraits_14229c4b0* mem2 = static_cast<InstTraits_14229c4b0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_utils_IDataOutputCI) : nullptr);
    Ctor_14229c4b0* mem3 = static_cast<Ctor_14229c4b0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c4b0

// @f4 0x14229c580
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,20,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_14229c590 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580cf8;
extern void (*AS3_ThunkFunc0_Method_2)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_2(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_2(DAT_146580cf8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229c590

// @f4 0x14229c680
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::MakeClassTraits   as3_obj_utils_iexternalizable.cpp:62
namespace f4m_14229c690 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c690)

struct Heap_14229c690 {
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

struct VM_14229c690 {
    uint64_t f0[6];
    Heap_14229c690* MHeap;
};

struct Traits_14229c690 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c690 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c690 {
    uint8_t data[80];
};

struct Pickable_14229c690 {
    Traits_14229c690* p;
    Pickable_14229c690(Traits_14229c690* q) : p(q) {}
    Pickable_14229c690(const Pickable_14229c690& o) : p(o.p) {}
};

extern "C" void* AS3_fl_utils_IExternalizableCI;
extern "C" void* DAT_142ee2590;
extern "C" void fl_Object_ctor(Traits_14229c690* t, VM_14229c690* vm, void* ci);
extern "C" InstTraits_14229c690* InstanceTraits_Interface_ctor(InstTraits_14229c690* t, VM_14229c690* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14229c690* t, InstTraits_14229c690* it);
extern "C" void AS3_Class_ctor(Ctor_14229c690* c, Traits_14229c690* t);

Pickable_14229c690 fl_utils_IExternalizable_MakeClassTraits(VM_14229c690& vm) {
    Heap_14229c690* heap = vm.MHeap;
    Traits_14229c690* mem = static_cast<Traits_14229c690*>(heap->Alloc(0xd0, 0));
    Pickable_14229c690 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_utils_IExternalizableCI), mem->vftable = &DAT_142ee2590, mem) : nullptr);
    InstTraits_14229c690* mem2 = static_cast<InstTraits_14229c690*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_utils_IExternalizableCI) : nullptr);
    Ctor_14229c690* mem3 = static_cast<Ctor_14229c690*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c690

// @f4 0x14229ca00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Timer,2,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14229ca10 {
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

struct ThunkInfo_14229ca10 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229ca10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229ca10 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14229ca10 AS3_ThunkFunc1_Method_4;

struct UnboxArg_14229ca10 {
    VM_14229ca10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229ca10(VM_14229ca10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229ca10
void AS3_ThunkFunc1_Func(
    const void*,
    VM_14229ca10& vm,
    const ThunkInfo_14229ca10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229ca10 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_4.adj;
        AS3_ThunkFunc1_Method_4.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229ca10

// @f4 0x14229cc20
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary::MakeClassTraits   as3_obj_utils_dictionary.cpp:430
namespace f4m_14229cc30 {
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
extern const ClassInfo AS3_fl_utils_DictionaryCI;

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
extern const void* const DAT_142ee2340[];
extern const void* const DAT_142ee22c0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Dictionary : public Traits
{
public:
    Dictionary(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        mFlags |= 1;
        VirtualTable = DAT_142ee22c0;
        mField = 10;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    int mField;
    char Tail[0x74];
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

namespace fl_utils
{
class Dictionary;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Dictionary(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        mField = 10;
        VirtualTable = DAT_142ee2340;
    }

    char TraitState[0x70];
    int mField;
    char Tail[0x54];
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

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cc30
Pickable<Traits> Dictionary::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Dictionary), 0)) Dictionary(vm, AS3_fl_utils_DictionaryCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Dictionary), 0)) InstanceTraits::fl_utils::Dictionary(vm, AS3_fl_utils_DictionaryCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229cc30

// @f4 0x14229cd10
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Timer,4,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_14229cd20 {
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

namespace Instances { namespace fl_utils { 
class Timer : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*AS3_ThunkFunc1_Method_5)(Value& result, long a0);

// src: PC_PDB_2019 0x14229cd20
template <>
void ThunkFunc1<Instances::fl_utils::Timer, 4, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Timer* obj = static_cast<Instances::fl_utils::Timer*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_5)(args.Result, args.a0);
}
}   // namespace f4m_14229cd20

// @f4 0x14229ce60
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,28,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14229ce70 {
extern "C" int32_t DAT_146580d78;
extern "C" void (*AS3_ThunkFunc2_Method_3)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_3(DAT_146580d78 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229ce70

// @f4 0x14229ce80
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,6,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14229ce90 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580f88;
extern void (*AS3_ThunkFunc0_Method_3)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_3(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_3(DAT_146580f88 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229ce90

// @f4 0x14229cea0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,29,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14229ceb0 {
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
extern int32_t DAT_146580d88;
extern void (*AS3_ThunkFunc1_Method_6)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_2(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_6(target + DAT_146580d88, context, flag);
}
}   // namespace f4m_14229ceb0

// @f4 0x14229cf00
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::MakeClassTraits   as3_obj_utils_bytearray.cpp:1267
namespace f4m_14229cf10 {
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
extern const ClassInfo AS3_fl_utils_ByteArrayCI;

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
extern const void* const DAT_142ee2010[];
extern const void* const DAT_142ee1f90[];
extern const void* const DAT_142ee2070[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class ByteArray : public Traits
{
public:
    ByteArray(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        mFlags |= 1;
        VirtualTable = DAT_142ee1f90;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    char Tail[0x78];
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

namespace fl_utils
{
class ByteArray;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ByteArray(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee2010;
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
class ByteArrayClass : public Class
{
public:
    __declspec(nothrow) explicit ByteArrayClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee2070;
        mValue = 3;
    }

private:
    int mValue;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cf10
Pickable<Traits> ByteArray::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ByteArray), 0)) ByteArray(vm, AS3_fl_utils_ByteArrayCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::ByteArray), 0)) InstanceTraits::fl_utils::ByteArray(vm, AS3_fl_utils_ByteArrayCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ByteArrayClass), 0)) ByteArrayClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229cf10

// @f4 0x14229cff0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,7,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14229d000 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580f98;
extern void (*AS3_ThunkFunc0_Method_4)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_4(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_4(DAT_146580f98 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229d000

// @f4 0x14229d010
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,30,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_14229d020 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_7)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d020
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_7)(args.Result, args.a0);
}
}   // namespace f4m_14229d020

// @f4 0x14229d080
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,8,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14229d090 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580fa8;
extern void (*AS3_ThunkFunc0_Method_5)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_5(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_5(DAT_146580fa8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229d090

// @f4 0x14229d0a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_utils::ByteArray,0,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14229d0b0 {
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

namespace Classes { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_8)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d0b0
template <>
void ThunkFunc1<Classes::fl_utils::ByteArray, 0, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_utils::ByteArray* obj = static_cast<Classes::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_8)(args.Result, args.a0);
}
}   // namespace f4m_14229d0b0

// @f4 0x14229d2b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,32,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14229d2c0 {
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

struct ThunkInfo_14229d2c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229d2c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229d2c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14229d2c0 AS3_ThunkFunc1_Method_9;

struct UnboxArg_14229d2c0 {
    VM_14229d2c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229d2c0(VM_14229d2c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d2c0
void AS3_ThunkFunc1_Func_3(
    const void*,
    VM_14229d2c0& vm,
    const ThunkInfo_14229d2c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229d2c0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_9.adj;
        AS3_ThunkFunc1_Method_9.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229d2c0

// @f4 0x14229d450
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,33,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14229d460 {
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

struct ThunkInfo_14229d460 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229d460 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14229d460 AS3_ThunkFunc1_Method_10;

struct UnboxArg_14229d460 {
    VM_14229d460* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229d460(VM_14229d460& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d460
void AS3_ThunkFunc1_Func_4(
    const void*,
    VM_14229d460& vm,
    const ThunkInfo_14229d460& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229d460 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_10.adj;
        AS3_ThunkFunc1_Method_10.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229d460

// @f4 0x14229d4e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,34,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_14229d4f0 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_11)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d4f0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 34, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_11)(args.Result, args.a0);
}
}   // namespace f4m_14229d4f0

// @f4 0x14229d670
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::MakeClassTraits   as3_obj_utils_proxy.cpp:593
namespace f4m_14229d680 {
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
extern const ClassInfo AS3_fl_utils_ProxyCI;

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
extern const void* const DAT_142ee2710[];
extern const void* const DAT_142ee2690[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Proxy : public Traits
{
public:
    Proxy(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ee2690;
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

namespace fl_utils
{
class Proxy;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Proxy : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Proxy(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee2710;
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

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229d680
Pickable<Traits> Proxy::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Proxy), 0)) Proxy(vm, AS3_fl_utils_ProxyCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Proxy), 0)) InstanceTraits::fl_utils::Proxy(vm, AS3_fl_utils_ProxyCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229d680

// @f4 0x14229d890
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,37,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_14229d8a0 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_12)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d8a0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 37, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_12)(args.Result, args.a0);
}
}   // namespace f4m_14229d8a0

// @f4 0x14229d900
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,38,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_14229d910 {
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

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*AS3_ThunkFunc1_Method_13)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d910
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 38, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_13)(args.Result, args.a0);
}
}   // namespace f4m_14229d910

// @f4 0x14229dd20
// Scaleform::GFx::AS3::Value::Value<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>   as3_value.h:1489
namespace f4m_14229dd30 {
struct Value_14229dd30
{
    uint32_t flags;      
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
};

void AS3_Value_AddRefWeakRef(Value_14229dd30* value);
void AS3_Value_AddRefInternal(Value_14229dd30* value);

Value_14229dd30* AS3_Value_ctor(Value_14229dd30* dest, Value_14229dd30* src)
{
    dest->flags = src->flags;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    uint32_t flags = src->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            AS3_Value_AddRefWeakRef(src);
        else
            AS3_Value_AddRefInternal(src);
    }

    return dest;
}
}   // namespace f4m_14229dd30

// @f4 0x14229dd80
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>   as3_value.h:712
namespace f4m_14229dd90 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14229dd90

// @f4 0x14229dda0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>   as3_value.h:712
namespace f4m_14229ddb0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddb0

// @f4 0x14229ddc0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_utils::Proxy>   as3_value.h:712
namespace f4m_14229ddd0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_3(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddd0

// @f4 0x14229dde0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_utils::Timer>   as3_value.h:712
namespace f4m_14229ddf0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddf0

// @f4 0x14229de00
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::operator==<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value   sf_hash.h:1156
namespace f4m_14229de10 {
struct Value_14229dd30;

struct Object_14229de10;

struct Variant_14229de10 {
    int32_t bits;        
    uint64_t value;      
    uint64_t extra1;     
    uint64_t extra2;     
};
void AS3_Value_AddRefWeakRef(Value_14229dd30*);
void AS3_Value_AddRefInternal(Value_14229dd30*);
void AS3_Value_ReleaseWeakRef(void*);
void AS3_Value_ReleaseInternal(void*);
bool GFx_AS3_StrictEqual(Object_14229de10* object, Variant_14229de10* value);

static inline void ReleaseSource_14229de10(Variant_14229de10* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_AddRefWeakRef((Value_14229dd30*)value);
        else
            AS3_Value_AddRefInternal((Value_14229dd30*)value);
    }
}

static inline void ReleaseLocal_14229de10(Variant_14229de10* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((void*)value);
        else
            AS3_Value_ReleaseInternal((void*)value);
    }
}

bool Scaleform_HashNode_op_equals(Object_14229de10* object, Variant_14229de10* value)
{
    Variant_14229de10 local;
    local.value = value->value;
    local.bits = value->bits;
    local.extra1 = value->extra1;
    local.extra2 = value->extra2;
    ReleaseSource_14229de10(value);
    bool result = GFx_AS3_StrictEqual(object, &local);
    ReleaseLocal_14229de10(&local);
    return result;
}
}   // namespace f4m_14229de10

// @f4 0x14229dec0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::NodeHashF::operator()<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:1167
namespace f4m_14229ded0 {
struct S { bool f; };
uint32_t Value_HashFunctor_op_call(S* p);

uint32_t HashNode_NodeHashF_op_call(void* unused)
{
    S s = S();
    return Value_HashFunctor_op_call(&s);
}
}   // namespace f4m_14229ded0

// @f4 0x14229dee0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::NodeHashF::operator()<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:1167
namespace f4m_14229def0 {
struct NodeRef
{
    void* m_p;
};

struct SmallFlag
{
    char m_value;
};

unsigned __int64 Value_HashFunctor_op_call(void* pThis, const void* pData);

unsigned __int64 HashNode_NodeHashF_op_call_2(void* pThis, const NodeRef& data)
{
    char temp[1] = {};
    return Value_HashFunctor_op_call(&temp, data.m_p);
}
}   // namespace f4m_14229def0

// @f4 0x14229df00
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::NodeAltHashF::operator()<Scaleform::GFx::AS3::Value>   sf_hash.h:1172
namespace f4m_14229df10 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        bool state;
    };
    uint32_t Flags;
    uint32_t pad04;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
}}}

uint64_t Value_HashFunctor_op_call(Scaleform::GFx::AS3::Value::HashFunctor* functor, const Scaleform::GFx::AS3::Value* key);

namespace Scaleform {

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeAltHashF
    {
        template <class T>
        uint64_t operator()(const T& data) const;
    };
    C First;
    U Second;
};

// src: PC_PDB_2019 0x14229df10
template <>
template <>
uint64_t HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::NodeAltHashF::operator()<GFx::AS3::Value>(const GFx::AS3::Value& data) const
{
    GFx::AS3::Value::HashFunctor hash = GFx::AS3::Value::HashFunctor();
    return Value_HashFunctor_op_call(&hash, &data);
}

}
}   // namespace f4m_14229df10

// @f4 0x14229df20
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:283
namespace f4m_14229df30 {
// src: PC_PDB_2019 0x14229df30
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::Add: hashes the node's key and adds the node.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Value_HashFunctor_op_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Value_HashFunctor_op_call(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
void HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::Add<ValueNode>(
    void* pmemAddr, const ValueNode& key)
{
    const unsigned __int64 hashValue = ValueNode::NodeHashF()(key);
    add(pmemAddr, key, hashValue);
}
}
}   // namespace f4m_14229df30

// @f4 0x14229df70
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3   sf_hash.h:933
namespace f4m_14229df80 {
namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        char state;
        uint64_t Value_HashFunctor_op_call(const Value& v) const throw();
    };
    char data[0x20];
};
}}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class R> uint64_t operator()(const R& data) const
        {
            GFx::AS3::Value::HashFunctor h = GFx::AS3::Value::HashFunctor();
            return h.Value_HashFunctor_op_call(*data.pFirst);
        }
    };
    struct NodeAltHashF {};
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
};

template <class T, int Id>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void* pTable;

private:
    friend class HashSet<C, HashF, AltHashF, Allocator, Entry>;
    template <class K>
    void add(void* pheapAddr, const K& key, uint64_t hashValue);
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    template <class K>
    void Add(const K& key);
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSet<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
    AllocatorLH<GFx::AS3::Value, 2>, HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSet;

// src: PC_PDB_2019 0x14229df80
template <>
template <>
void ValueHashSet::Add<ValueNode::NodeRef>(const ValueNode::NodeRef& key)
{
    uint64_t hashValue = ValueNode::NodeHashF()(key);
    this->add(this, key, hashValue);
}

}
}   // namespace f4m_14229df80

// @f4 0x14229dfb0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:283
namespace f4m_14229dfc0 {
struct Value_14229dfc0
{
    char data[0x20];
};

struct HashFunctor_14229dfc0
{
    
    uint64_t Value_HashFunctor_op_call(const Value_14229dfc0& v) const throw();
};

struct NodeRef_14229dfc0
{
    const Value_14229dfc0* pFirst;
    const Value_14229dfc0* pSecond;
};

struct NodeHashF_14229dfc0
{
    uint64_t operator()(const NodeRef_14229dfc0& data) const
    {
        return HashFunctor_14229dfc0().Value_HashFunctor_op_call(*data.pFirst);
    }
};

class HashSet_14229dfc0
{
public:
    void Scaleform_HashSetBase_add(void* pmemAddr, const NodeRef_14229dfc0& key, uint64_t hashValue) throw();   // add
    void Scaleform_HashSetBase_Add(void* pmemAddr, const NodeRef_14229dfc0& key);                        // Add
    void* pTable;
};

void HashSet_14229dfc0::Scaleform_HashSetBase_Add(void* pmemAddr, const NodeRef_14229dfc0& key)
{
    uint64_t hashValue = NodeHashF_14229dfc0()(key);
    Scaleform_HashSetBase_add(pmemAddr, key, hashValue);
}
}   // namespace f4m_14229dfc0

// @f4 0x14229e110
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::AdjustByteOrder<double>   as3_obj_utils_bytearray.h:140
namespace f4m_14229e120 {
namespace Scaleform { namespace Alg { namespace ByteUtil {
double SwapOrder(double value);
} } }

// Stand-in for the byte-array object: the inherited portion occupies the
// first 64 bytes, and the endian bitfields sit at offset 64.
class ByteOrderHelper {
    unsigned int unk00, unk04, unk08, unk0C;
    unsigned int unk10, unk14, unk18, unk1C;
    unsigned int unk20, unk24, unk28, unk2C;
    unsigned int unk30, unk34, unk38, unk3C;
public:
    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    void fl_utils_ByteArray_AdjustByteOrder(double& v) const;
};

// src: PC_PDB_2019 0x14229e120
void ByteOrderHelper::fl_utils_ByteArray_AdjustByteOrder(double& v) const
{
    // Endian value 1 means native order; anything else needs a byte swap.
    if (Endian != 1)
        v = Scaleform::Alg::ByteUtil::SwapOrder(v);
}
}   // namespace f4m_14229e120

// @f4 0x14229e140
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::CalcHash<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,S   sf_hash.h:1159
namespace f4m_14229e150 {
struct Value_14229dd30;

struct Variant_14229e150 {
    int32_t bits;      
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
};

struct Result_14229e150 {
    uint8_t flag;      
};
void AS3_Value_AddRefWeakRef(Value_14229dd30*);
void AS3_Value_AddRefInternal(Value_14229dd30*);
void* Value_HashFunctor_op_call(Result_14229e150* result, Variant_14229e150* value);
void AS3_Value_ReleaseWeakRef(void*);
void AS3_Value_ReleaseInternal(void*);

void* Scaleform_HashNode_CalcHash(Variant_14229e150* source)
{
    Variant_14229e150 local;
    local.unk08 = source->unk08;
    int bits = source->bits;
    local.bits = bits;
    local.unk10 = source->unk10;
    local.unk18 = source->unk18;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            AS3_Value_AddRefWeakRef((Value_14229dd30*)source);
        else
            AS3_Value_AddRefInternal((Value_14229dd30*)source);
    }

    Result_14229e150 result = {};
    void* ret = Value_HashFunctor_op_call(&result, &local);

    int localBits = local.bits;
    if ((localBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)localBits >> 9) & 1)
            AS3_Value_ReleaseWeakRef((void*)&local);
        else
            AS3_Value_ReleaseInternal((void*)&local);
    }

    return ret;
}
}   // namespace f4m_14229e150

// @f4 0x14229e1e0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::CalcHash<Scaleform::GFx::AS3::Value>   sf_hash.h:1159
namespace f4m_14229e1f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 Value_HashFunctor_op_call(const HashFunctor* pFunctor, const Scaleform::GFx::AS3::Value& data);

// src: PC_PDB_2019 0x14229e1f0
unsigned __int64 Scaleform_HashNode_CalcHash_2(const Scaleform::GFx::AS3::Value& data)
{
    HashFunctor h = HashFunctor();
    return Value_HashFunctor_op_call(&h, data);
}
}   // namespace f4m_14229e1f0

// @f4 0x14229e200
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl::XMLList>   as3_vm.h:2400
namespace f4m_14229e210 {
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
namespace fl
{
class XMLList : public Object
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

// src: PC_PDB_2019 0x14229e210
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl::XMLList>(SPtr<Instances::fl::XMLList>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14229e210

// @f4 0x14229e240
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:664
namespace f4m_14229e250 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;                // 0x00
    uint64_t HashValue;                 // 0x08
    C Value;                            // 0x10
};

namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        uint64_t Value_HashFunctor_op_call(const Value& key) const;
        uint64_t operator()(const Value& key) const { return Value_HashFunctor_op_call(key); }
    };

    uint32_t Flags;
    char pad04[0x1c];
};

} }

template <class K, class C, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const GFx::AS3::Value& key) const { return HashF()(key); }
    };

    K First;
    C Second;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct Iterator
    {
        Iterator(HashSetBase* pset, int64_t index) : pSet(pset), Index(index) {}
        HashSetBase* pSet;
        int64_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key);

private:
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<GFx::AS3::Value, 2>,
                    HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSetBase;

// src: PC_PDB_2019 0x14229e250
template <>
template <>
ValueHashSetBase::Iterator ValueHashSetBase::FindAlt<GFx::AS3::Value>(const GFx::AS3::Value& key)
{
    if (pTable)
    {
        int64_t index = findIndexCore(key, ValueNode::NodeAltHashF()(key) & pTable->SizeMask);
        if (index >= 0)
            return Iterator(this, index);
    }
    return Iterator(0, 0);
}

} // namespace Scaleform
}   // namespace f4m_14229e250

// @f4 0x14229e430
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,36,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e440 {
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

namespace Instances { namespace fl_utils { 
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e440
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e440

// @f4 0x14229e4d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,40,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e4e0 {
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

namespace Instances { namespace fl_utils { 
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e4e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 40, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e4e0

// @f4 0x14229e580
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,1,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e590 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e590
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e590

// @f4 0x14229e5e0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,2,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e5f0 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e5f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 2, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e5f0

// @f4 0x14229e640
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,3,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e650 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e650
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 3, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e650

// @f4 0x14229e6a0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,4,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e6b0 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e6b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 4, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e6b0

// @f4 0x14229e700
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,5,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e710 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e710
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e710

// @f4 0x14229e790
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,9,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e7a0 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e7a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e7a0

// @f4 0x14229e7f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14229e800 {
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

namespace Instances { namespace fl_utils { 
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e800
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14229e800

// @f4 0x14229e880
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>   as3_value.h:675
namespace f4m_14229e890 {
// src: PC_PDB_2019 0x14229e890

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
namespace fl_utils
{

class Proxy : public Object
{
};

}   // namespace fl_utils
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_utils::Proxy>(Pickable<Instances::fl_utils::Proxy>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14229e890

// @f4 0x14229e890
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>   as3_value.h:675
namespace f4m_14229e8a0 {
// src: PC_PDB_2019 0x14229e8a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>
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
namespace fl_utils
{

class Dictionary : public Object
{
};

}   // namespace fl_utils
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>);
}   // namespace f4m_14229e8a0

// @f4 0x14229e8a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Proxy>   as3_value.h:675
namespace f4m_14229e8b0 {
// src: REASONED: the 14-byte Value::Pick forwarder that every named neighbour in this
// unit instantiates; this address itself is unnamed in the symbol map.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);
};

} // namespace AS3
} // namespace GFx

// The handle the generated accessors pass the object in.
template <class T>
class Pickable
{
public:
    T* pObject;
};

} // namespace Scaleform

void AS3_Value_Pick_2(Scaleform::GFx::AS3::Value* self,
                   Scaleform::Pickable<Scaleform::GFx::AS3::Object> v)
{
    self->Pick(v.pObject);
}
}   // namespace f4m_14229e8b0

// @f4 0x14229e8b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Timer>   as3_value.h:675
namespace f4m_14229e8c0 {
// src: PC_PDB_2019 0x14229e8c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Timer>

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

namespace Instances { namespace fl_utils {

class Timer : public Object
{
};

} } // namespace Instances::fl_utils

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_utils::Timer>(
    Pickable<GFx::AS3::Instances::fl_utils::Timer> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14229e8c0

// @f4 0x14229ed00
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:690
namespace f4m_14229ed10 {
// src: PC_PDB_2019 0x14229ed10
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::findIndexAlt<Value>: -1 for an empty table, otherwise
// hashes the value and searches its bucket chain.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Value_HashFunctor_op_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Value_HashFunctor_op_call(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
__int64 HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::findIndexAlt<AS3Value>(
    const AS3Value& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = ValueNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_14229ed10

// @f4 0x14229ed60
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:700
namespace f4m_14229ed70 {
namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    struct HashFunctor
    {
        size_t operator()(const Value& value) const { return 0; }
    };

private:
    char storage[32];
};

bool StrictEqual(const Value& left, const Value& right);

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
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

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
                    AllocatorLH<GFx::AS3::Value, 2>, ValueEntry> ValueHashSet;

// src: PC_PDB_2019 0x14229ed70
template <>
template <>
intptr_t ValueHashSet::findIndexCore<GFx::AS3::Value>(const GFx::AS3::Value& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const ValueEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != ValueEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && GFx::AS3::StrictEqual(entry->Value.First, key))
                return index;

            index = entry->NextInChain;
            if (index == ValueEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return ValueEntry::EndOfChain;
}
}
}   // namespace f4m_14229ed70

// @f4 0x14229ee20
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::   sf_hash.h:1147
namespace f4m_14229ee30 {
struct Value_14229dd30;

struct Variant_14229ee30 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
    uint64_t extra2;

    inline void Release();
};

struct Object_14229ee30 {
    Variant_14229ee30 first;
    Variant_14229ee30 second;
};
void AS3_Value_AddRefWeakRef(Value_14229dd30*);
void AS3_Value_AddRefInternal(Value_14229dd30*);

inline void Variant_14229ee30::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_AddRefWeakRef((Value_14229dd30*)this);
        else
            AS3_Value_AddRefInternal((Value_14229dd30*)this);
    }
}

Object_14229ee30* Scaleform_HashNode_ctor(Object_14229ee30* self, Object_14229ee30* source)
{
    self->first.bits = source->first.bits;
    self->first.value = source->first.value;
    self->first.extra = source->first.extra;
    self->first.extra2 = source->first.extra2;
    source->first.Release();

    Variant_14229ee30* src2 = &source->second;
    self->second.bits = src2->bits;
    self->second.value = src2->value;
    self->second.extra = src2->extra;
    self->second.extra2 = src2->extra2;
    src2->Release();

    return self;
}
}   // namespace f4m_14229ee30

// @f4 0x14229eed0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::   sf_hash.h:1148
namespace f4m_14229eee0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

    Value(const Value& src);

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

} } }

namespace Scaleform {

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src);

    C First;
    U Second;
};

// src: PC_PDB_2019 0x14229eee0
template <class C, class U, class HashF>
HashNode<C, U, HashF>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template struct HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>;

}
}   // namespace f4m_14229eee0

// @f4 0x14229efa0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scal   sf_hash.h:1234
namespace f4m_14229efb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_ctor(void*, void*, void*);

void* Scaleform_HashsetCachedNodeEntry_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_HashNode_ctor(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14229efb0

// @f4 0x14229efc0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scal   sf_hash.h:1236
namespace f4m_14229efd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_ctor_2(void*, void*, void*);

void* Scaleform_HashsetCachedNodeEntry_ctor_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_HashNode_ctor_2(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14229efd0

// @f4 0x14229efe0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scal   sf_hash.h:1232
namespace f4m_14229eff0 {
// src: PC_PDB_2019 0x14229eff0
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        unsigned int operator()(const Value &v) const;
    };
};

} // AS3
} // GFx

template<class K, class V, class H>
struct HashNode
{
    struct NodeHashF { };

    K Key;
    V Value;

    HashNode();
    HashNode(const HashNode &other);
};

template<class Node, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e);

    long long          NextInChain;
    unsigned long long HashValue;
    Node               Value;
};

typedef HashNode<Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value::HashFunctor> AS3HashNode;
typedef HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF> AS3CachedEntry;

template<class Node, class HashF>
HashsetCachedNodeEntry<Node, HashF>::HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e)
    : NextInChain(e.NextInChain)
    , HashValue(e.HashValue)
    , Value(e.Value)
{
}

template class HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF>;

} // Scaleform
}   // namespace f4m_14229eff0

// @f4 0x14229f050
// Scaleform::Ptr<Scaleform::GFx::AS3::IntervalTimer>::Ptr<Scaleform::GFx::AS3::IntervalTimer>   sf_refcount.h:397
namespace f4m_14229f060 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14229f060

// @f4 0x14229f0d0
// Scaleform::GFx::AS3::UnboxArgV1<long,long>::UnboxArgV1<long,long>   as3_marshalling.h:2268
namespace f4m_14229f0e0 {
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

struct UnboxArgV1_29f0e0 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult AS3_Value_Convert2Int32(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x14229f0e0
UnboxArgV1_29f0e0::UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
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
}   // namespace f4m_14229f0e0

// @f4 0x14229f1d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value,long>::UnboxArgV1<Scaleform::GFx::AS3::Value,long>   as3_marshalling.h:2268
namespace f4m_14229f1e0 {
struct CheckResult {
};

struct Value {
    unsigned long Flags;
    unsigned long long extra;
    unsigned long long value;
    void AS3_Value_Convert2Int32(CheckResult* cr, long* out) const;
};

struct DefArgs1_long {
    long _0;
};

class UnboxArgV1 {
public:
    void* m_base;
    void* m_base2;
    long a0;
    // src: PC_PDB_2019 0x14229f1e0
    UnboxArgV1(void* vm, Value& result, unsigned int argc,
               Value const* argv, DefArgs1_long const& da);
};

UnboxArgV1::UnboxArgV1(void* vm, Value& result, unsigned int argc,
                       Value const* argv, DefArgs1_long const& da)
    : m_base(vm), m_base2(&result), a0(da._0) {
    if (argc) {
        CheckResult cr;
        argv[0].AS3_Value_Convert2Int32(&cr, &a0);
    }
}
}   // namespace f4m_14229f1e0

// @f4 0x14229f210
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:1260
namespace f4m_14229f220 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee2010;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_utils_ByteArray_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee2010;
    return object;
}
}   // namespace f4m_14229f220

// @f4 0x14229f240
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:1162
namespace f4m_14229f250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
};

extern unsigned char DAT_142ee2070[];
void AS3_Class_ctor(void*);

void* fl_utils_ByteArray_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee2070;
    apArg1->m50 = 3;
    return apArg1;
}
}   // namespace f4m_14229f250

// @f4 0x14229f270
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:1141
namespace f4m_14229f280 {
extern uint8_t DAT_142ee1f90[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_utils_ByteArray_ctor_3(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee1f90);
  return argument1;
}
}   // namespace f4m_14229f280

// @f4 0x14229f2a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:200
namespace f4m_14229f2b0 {
struct Object_14229f2b0
{
    void* vtable;                       
    uint8_t unk08[0x40 - 0x08];         
    uint32_t flags;                     
    uint32_t unk44;                     
    uint32_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
};

struct OtherObject_14229f2b0
{
    uint8_t unk00[0x50];                
    uint32_t unk50;                     
};

extern char DAT_142ee1ef0;

void fl_Object_ctor_3(Object_14229f2b0* object);
OtherObject_14229f2b0* AS3_Traits_GetConstructor(void* arg);

Object_14229f2b0* fl_utils_ByteArray_ctor_4(Object_14229f2b0* object, void* arg)
{
    fl_Object_ctor_3(object);
    object->vtable = &DAT_142ee1ef0;
    OtherObject_14229f2b0* other = AS3_Traits_GetConstructor(arg);

    uint32_t lowBits = other->unk50;
    uint32_t currentFlags = object->flags;
    currentFlags &= 0xffffffe0;
    lowBits &= 7;
    uint32_t newFlags = lowBits | currentFlags;

    object->unk44 = 0;
    object->unk48 = 0;
    object->flags = newFlags;
    (&object->unk50)[0] = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    return object;
}
}   // namespace f4m_14229f2b0

// @f4 0x14229f300
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ByteArray   as3_obj_utils_bytearray.cpp:817
namespace f4m_14229f310 {
extern const unsigned char DAT_142ee1ef0[];

// The traits object is only passed through.
struct Traits_14229f310;

struct ByteArray_14229f310
{
	void* m_vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int m_encoding : 3;
	unsigned int m_endian : 2;
	unsigned int m_flagsRest : 27;
	unsigned int Position;
	unsigned int Length;
	unsigned char unk48;
	unsigned char unk49;
	unsigned char unk4a;
	unsigned char unk4b;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
};

void fl_Object_ctor_3(ByteArray_14229f310* self, Traits_14229f310* t);

// src: PC_PDB_2019 0x14229f310
void* fl_utils_ByteArray_ctor_5(ByteArray_14229f310* self, Traits_14229f310* t, unsigned int enc)
{
	fl_Object_ctor_3(self, t);
	self->m_vtable = (void*)DAT_142ee1ef0;
	self->m_encoding = enc & 7;
	self->m_endian = 0;
	self->Position = 0;
	self->m_word50 = 0;
	self->m_word58 = 0;
	self->m_word60 = 0;
	return self;
}
}   // namespace f4m_14229f310

// @f4 0x14229f360
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary::Dictionary   as3_obj_utils_dictionary.cpp:422
namespace f4m_14229f370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ee2340[];
void fl_Object_ctor(void*);

void* fl_utils_Dictionary_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2340;
    apArg1->m78 = 0xa;
    return apArg1;
}
}   // namespace f4m_14229f370

// @f4 0x14229f390
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary::Dictionary   as3_obj_utils_dictionary.cpp:396
namespace f4m_14229f3a0 {
extern uint8_t DAT_142ee22c0[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_utils_Dictionary_ctor_2(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *(uint32_t *)(argument1 + 0xf) = 10;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee22c0);
  return argument1;
}
}   // namespace f4m_14229f3a0

// @f4 0x14229f3c0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::Dictionary   as3_obj_utils_dictionary.cpp:153
namespace f4m_14229f3d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee2220[];
void fl_Object_ctor_3(void*);

void* fl_utils_Dictionary_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee2220;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_14229f3d0

// @f4 0x14229f3f0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::Endian   as3_obj_utils_endian.cpp:57
namespace f4m_14229f400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee23a0[];
void fl_Object_ctor(void*);

void* fl_utils_Endian_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee23a0;
    return apArg1;
}
}   // namespace f4m_14229f400

// @f4 0x14229f420
// Scaleform::GFx::AS3::Classes::fl_utils::Endian::Endian   as3_obj_utils_endian.cpp:37
namespace f4m_14229f430 {
extern uint8_t DAT_142ee2400[];
extern void AS3_Class_ctor(void);

uint64_t * fl_utils_Endian_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee2400);
  argument1[10] = (uint64_t)"bigEndian";
  argument1[0xb] = (uint64_t)"littleEndian";
  return argument1;
}
}   // namespace f4m_14229f430

// @f4 0x14229f460
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::IDataInput   as3_obj_utils_idatainput.cpp:88
namespace f4m_14229f470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee24d0[];
void fl_Object_ctor(void*);

void* fl_utils_IDataInput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee24d0;
    return apArg1;
}
}   // namespace f4m_14229f470

// @f4 0x14229f490
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::IDataOutput   as3_obj_utils_idataoutput.cpp:82
namespace f4m_14229f4a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2530[];
void fl_Object_ctor(void*);

void* fl_utils_IDataOutput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2530;
    return apArg1;
}
}   // namespace f4m_14229f4a0

// @f4 0x14229f4c0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::IExternalizable   as3_obj_utils_iexternalizable.cpp:55
namespace f4m_14229f4d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2590[];
void fl_Object_ctor(void*);

void* fl_utils_IExternalizable_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2590;
    return apArg1;
}
}   // namespace f4m_14229f4d0

// @f4 0x14229f520
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:586
namespace f4m_14229f530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2710[];
void fl_Object_ctor(void*);

void* fl_utils_Proxy_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee2710;
    return apArg1;
}
}   // namespace f4m_14229f530

// @f4 0x14229f550
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:564
namespace f4m_14229f560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2690[];
void fl_Object_ctor_2(void*);

void* fl_utils_Proxy_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee2690;
    return apArg1;
}
}   // namespace f4m_14229f560

// @f4 0x14229f580
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::Proxy   as3_obj_utils_proxy.cpp:74
namespace f4m_14229f590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char DAT_142ee25f0[];
void fl_Object_ctor_3(void*);

void* fl_utils_Proxy_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee25f0;
    apArg1->m40 = -1;
    apArg1->m48 = -1;
    apArg1->m50 = -1;
    apArg1->m58 = -1;
    apArg1->m60 = -1;
    return apArg1;
}
}   // namespace f4m_14229f590

// @f4 0x14229f5d0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:255
namespace f4m_14229f5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2960[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_utils_Timer_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ee2960;
    return apArg1;
}
}   // namespace f4m_14229f5e0

// @f4 0x14229f600
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:233
namespace f4m_14229f610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee28e0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_utils_Timer_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee28e0;
    return apArg1;
}
}   // namespace f4m_14229f610

// @f4 0x14229f630
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::Timer   as3_obj_utils_timer.cpp:59
namespace f4m_14229f640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142ee2840[];
void fl_events_EventDispatcher_ctor_3(void*);

void* fl_utils_Timer_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee2840;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_14229f640

// @f4 0x14229f680
// Scaleform::GFx::AS3::ZStream::ZStream   as3_obj_utils_bytearray.cpp:90
namespace f4m_14229f690 {
void inflateInit(void* self, const char* version, size_t size);

struct PluginInfo_14229f690
{
    uint8_t unk00[0x58];
};

PluginInfo_14229f690* AS3_ZStream_ctor(PluginInfo_14229f690* self)
{
    memset(self, 0, 0x58);
    inflateInit(self, "1.2.7", 0x58);
    return self;
}
}   // namespace f4m_14229f690

// @f4 0x14229f6e0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::~HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3:
namespace f4m_14229f6f0 {
struct Node_14229f6f0
{
    uint32_t flags;              
    uint8_t unk04[28];           
};

struct Holder_14229f6f0
{
    Node_14229f6f0 first;        
    Node_14229f6f0 second;       
};

void AS3_Value_ReleaseWeakRef(void* node);
void AS3_Value_ReleaseInternal(void* node);

static inline void processNode_14229f6f0(Node_14229f6f0* node)
{
    uint32_t flags = node->flags;
    if ((int32_t)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef(node);
        else
            AS3_Value_ReleaseInternal(node);
    }
}

void Scaleform_HashNode_dtor(Holder_14229f6f0* holder)
{
    processNode_14229f6f0(&holder->second);
    processNode_14229f6f0(&holder->first);
}
}   // namespace f4m_14229f6f0

// @f4 0x14229f750
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:202
namespace f4m_14229f760 {
struct Manager_142290290;

class MemoryManager_14229f760 {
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
    virtual void unk60(void* block);
};

extern Manager_142290290* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear(void* entry);

struct Table_14229f760 {
    uint64_t unk00;
    uint64_t lastIndex;
    uint8_t slots[1];
};

void Scaleform_HashSetBase_dtor(Table_14229f760** self)
{
    Table_14229f760* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            uint8_t* slot = (uint8_t*)(*self) + 0x10 + index * 0x50;
            if (*(int64_t*)slot != -2)
                Scaleform_HashsetCachedNodeEntry_Clear(slot);
        }
        (*reinterpret_cast<MemoryManager_14229f760**>(&Scaleform_Memory_pGlobalHeap))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_14229f760

// @f4 0x14229f800
// Scaleform::GFx::AS3::UnboxArgV1<long,long>::~UnboxArgV1<long,long>
namespace f4m_14229f810 {
// src: PC_PDB_2019 0x14229f810
// Scaleform AS3 UnboxArgV1<long, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<long, long>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_14229f810

// @f4 0x14229f900
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::~ByteArray
namespace f4m_14229f910 {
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

struct __declspec(novtable) TraitsSub_14229f910 : public Traits {
    virtual ~TraitsSub_14229f910();
};

TraitsSub_14229f910::~TraitsSub_14229f910() {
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
}   // namespace f4m_14229f910

// @f4 0x14229f980
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::~ByteArray
namespace f4m_14229f990 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*);

void fl_utils_ByteArray_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m50);
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_14229f990

// @f4 0x14229f9b0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary::~Dictionary
namespace f4m_14229f9c0 {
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

struct __declspec(novtable) TraitsSub_14229f9c0 : public Traits {
    virtual ~TraitsSub_14229f9c0();
};

TraitsSub_14229f9c0::~TraitsSub_14229f9c0() {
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
}   // namespace f4m_14229f9c0

// @f4 0x14229fa20
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::~Dictionary   as3_obj_utils_dictionary.cpp:161
namespace f4m_14229fa30 {
extern "C" void* DAT_142ee2220;
extern "C" void AS3_Instance_dtor(void*);

namespace Scaleform
{
    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF {};
        struct NodeAltHashF {};
    };

    template <class T, int SID>
    struct AllocatorLH {};

    template <class T, class HashF>
    class HashsetCachedNodeEntry {};

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                struct HashFunctor {};
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    class Dictionary
                    {
                    public:
                        void* vptr;
                        unsigned char m_pad0[64 - sizeof(void*)];
                        bool WeakKeys;
                        HashSetBase<
                            HashNode<Value, Value, Value::HashFunctor>,
                            HashNode<Value, Value, Value::HashFunctor>::NodeHashF,
                            HashNode<Value, Value, Value::HashFunctor>::NodeAltHashF,
                            AllocatorLH<Value, 2>,
                            HashsetCachedNodeEntry<
                                HashNode<Value, Value, Value::HashFunctor>,
                                HashNode<Value, Value, Value::HashFunctor>::NodeHashF
                            >
                        > ValueH;
                    };
                }
            }
        }
    }
}

extern "C" void fl_utils_Dictionary_dtor(Scaleform::GFx::AS3::Instances::fl_utils::Dictionary* self)
{
    self->vptr = &DAT_142ee2220;
    self->ValueH.~HashSetBase();
    AS3_Instance_dtor(self);
}
}   // namespace f4m_14229fa30

// @f4 0x14229fa50
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::~Endian
namespace f4m_14229fa60 {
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

struct __declspec(novtable) TraitsSub_14229fa60 : public Traits {
    virtual ~TraitsSub_14229fa60();
};

TraitsSub_14229fa60::~TraitsSub_14229fa60() {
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
}   // namespace f4m_14229fa60

// @f4 0x14229fac0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::~IDataInput
namespace f4m_14229fad0 {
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

struct __declspec(novtable) TraitsSub_14229fad0 : public Traits {
    virtual ~TraitsSub_14229fad0();
};

TraitsSub_14229fad0::~TraitsSub_14229fad0() {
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
}   // namespace f4m_14229fad0

// @f4 0x14229fb20
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::~IDataOutput
namespace f4m_14229fb30 {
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

struct __declspec(novtable) TraitsSub_14229fb30 : public Traits {
    virtual ~TraitsSub_14229fb30();
};

TraitsSub_14229fb30::~TraitsSub_14229fb30() {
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
}   // namespace f4m_14229fb30

// @f4 0x14229fb80
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::~IExternalizable
namespace f4m_14229fb90 {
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

struct __declspec(novtable) TraitsSub_14229fb90 : public Traits {
    virtual ~TraitsSub_14229fb90();
};

TraitsSub_14229fb90::~TraitsSub_14229fb90() {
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
}   // namespace f4m_14229fb90

// @f4 0x14229fbe0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::~Proxy
namespace f4m_14229fbf0 {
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

struct __declspec(novtable) TraitsSub_14229fbf0 : public Traits {
    virtual ~TraitsSub_14229fbf0();
};

TraitsSub_14229fbf0::~TraitsSub_14229fbf0() {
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
}   // namespace f4m_14229fbf0

// @f4 0x14229fc60
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::~Timer
namespace f4m_14229fc70 {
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

struct __declspec(novtable) TraitsSub_14229fc70 : public Traits {
    virtual ~TraitsSub_14229fc70();
};

TraitsSub_14229fc70::~TraitsSub_14229fc70() {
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
}   // namespace f4m_14229fc70

// @f4 0x14229fcd0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::~Timer
namespace f4m_14229fce0 {
struct Object_14229fce0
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
    void* unk68;
};

void Scaleform_RefCountImpl_Release(void* ptr);
void fl_events_EventDispatcher_dtor(Object_14229fce0* self);

void fl_utils_Timer_dtor(Object_14229fce0* self)
{
    if (self->unk68)
        Scaleform_RefCountImpl_Release(self->unk68);
    fl_events_EventDispatcher_dtor(self);
}
}   // namespace f4m_14229fce0

// @f4 0x14229fd10
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::operator=
namespace f4m_14229fd20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void AS3_Value_Assign(void*, void*);

void* Scaleform_HashNode_op_assign(Object2* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2);
    AS3_Value_Assign(&apArg1->m20, &apArg2->m20);
    return apArg1;
}
}   // namespace f4m_14229fd20

// @f4 0x14229fd40
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::operator=   sf_hash.h:1149
namespace f4m_14229fd50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void AS3_Value_Assign(void*, void*);

void Scaleform_HashNode_op_assign_2(Object2* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    AS3_Value_Assign(&apArg1->m20, apArg2->m8);
}
}   // namespace f4m_14229fd50

// @f4 0x14229fd70
// Scaleform::Ptr<Scaleform::GFx::AS3::IntervalTimer>::operator=   sf_refcount.h:462
namespace f4m_14229fd80 {
// src: PC_PDB_2019 0x14229fd80
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class IntervalTimer;
		}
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

	template class Ptr<GFx::AS3::IntervalTimer>;
}
}   // namespace f4m_14229fd80

// @f4 0x14229fdb0
// Scaleform::Ptr<Scaleform::GFx::AS3::IntervalTimer>::operator=   sf_refcount.h:455
namespace f4m_14229fdc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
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
}   // namespace f4m_14229fdc0

// @f4 0x14229fdf0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>::operator=   as3_abc_type.h:201
namespace f4m_14229fe00 {
// src: PC_PDB_2019 0x14229fe00
// Scaleform AS3 SPtr<ByteArray>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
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
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_utils
{
class ByteArray : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_utils::ByteArray>& SPtr<Instances::fl_utils::ByteArray>::operator=(Pickable<Instances::fl_utils::ByteArray> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_14229fe00

// @f4 0x14229ff50
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::`scalar deleting destructor'
namespace f4m_14229ff60 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x1c];
    unsigned int m20; // +0x20
};

void op_delete(Object*);
void AS3_Value_ReleaseInternal(void*);
void AS3_Value_ReleaseWeakRef(void*);

Object* Scaleform_HashNode_scalar_deleting_destructor(Object* apArg1, unsigned int apArg2)
{
    if (((int)(apArg1->m20 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m20 >> 9) & 1)) != 0)
        {
            AS3_Value_ReleaseWeakRef(&apArg1->m20);
        }
        else
        {
            AS3_Value_ReleaseInternal(&apArg1->m20);
        }
    }
    if (((int)(apArg1->m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m0 >> 9) & 1)) != 0)
        {
            AS3_Value_ReleaseWeakRef(apArg1);
        }
        else
        {
            AS3_Value_ReleaseInternal(apArg1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14229ff60

// @f4 0x14229ffd0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::ByteArray::`scalar deleting destructor'
namespace f4m_14229ffe0 {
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

Traits* target_14229ffe0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14229ffe0

// @f4 0x1422a0040
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::`scalar deleting destructor'
namespace f4m_1422a0050 {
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

void* fl_utils_ByteArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0050

// @f4 0x1422a0080
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::`scalar deleting destructor'
namespace f4m_1422a0090 {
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

void* fl_utils_ByteArray_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0090

// @f4 0x1422a00c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::`scalar deleting destructor'
namespace f4m_1422a00d0 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*);

void* fl_utils_ByteArray_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m50);
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a00d0

// @f4 0x1422a0110
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary::`scalar deleting destructor'
namespace f4m_1422a0120 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct DictionaryClassTraits;
struct Object2;
struct Object3;

struct DictionaryClassTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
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
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_Traits_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x1422a0120 (Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary scalar deleting destructor)
void* DictionaryClassTraits_ScalarDeletingDestructor(DictionaryClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, flags);
            }
        }
    }
    AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace f4m_1422a0120

// @f4 0x1422a0180
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary::`scalar deleting destructor'
namespace f4m_1422a0190 {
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

void* fl_utils_Dictionary_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0190

// @f4 0x1422a01c0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::`scalar deleting destructor'
namespace f4m_1422a01d0 {
extern void* DAT_142ee2220;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(void* object);
void AS3_Instance_dtor(void* object);

struct Object_1422a01d0
{
    void* vtable;              
    char unk08[0x40];
    void* unk48;               
};

Object_1422a01d0* fl_utils_Dictionary_scalar_deleting_destructor_2(Object_1422a01d0* self, int flags)
{
    self->vtable = &DAT_142ee2220;
    Scaleform_HashSetBase_dtor(&self->unk48);
    AS3_Instance_dtor(self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        typedef void (*FreeFn)(void*, void*);
        ((FreeFn)vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_1422a01d0

// @f4 0x1422a0210
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Endian::`scalar deleting destructor'
namespace f4m_1422a0220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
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
void AS3_Traits_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_utils_Endian_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0220

// @f4 0x1422a0280
// Scaleform::GFx::AS3::Classes::fl_utils::Endian::`scalar deleting destructor'
namespace f4m_1422a0290 {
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

void* fl_utils_Endian_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0290

// @f4 0x1422a02c0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataInput::`scalar deleting destructor'
namespace f4m_1422a02d0 {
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

Traits* target_1422a02d0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a02d0

// @f4 0x1422a03a0
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IExternalizable::`scalar deleting destructor'
namespace f4m_1422a03b0 {
// Scaleform types (not in shared headers yet)

struct Scaleform__Memory__Heap {
    void *vtable;
};
extern "C" Scaleform__Memory__Heap *Scaleform_Memory_pGlobalHeap;

struct Scaleform__GFx__AS3__RefCountBaseGC {
    char pad0[0x20];
    unsigned int RefCount;  // offset 0x20
};

struct Scaleform__GFx__AS3__Traits {
    char pad0[0xC8];
    void *pObject;  // offset 0xC8
};

void AS3_Traits_dtor(Scaleform__GFx__AS3__Traits *thisptr);  // Traits::~Traits
void AS3_RefCountBaseGC_ReleaseInternal(Scaleform__GFx__AS3__RefCountBaseGC *thisptr);  // ReleaseInternal

struct Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable : Scaleform__GFx__AS3__Traits {
};

void *fl_utils_IExternalizable_scalar_deleting_destructor(Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable *thisptr, int flags) {
    void *pObject = thisptr->pObject;
    if (pObject != nullptr) {
        if (((unsigned char)pObject & 1) != 0) {
            thisptr->pObject = (void *)((char *)pObject - 1);
        } else {
            unsigned int refCount = ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((Scaleform__GFx__AS3__RefCountBaseGC *)pObject);
            }
        }
    }
    AS3_Traits_dtor(thisptr);
    if ((flags & 1) != 0) {
        void **vftable = *(void ***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void *, void *))vftable[0x60 / 8])(Scaleform_Memory_pGlobalHeap, thisptr);
    }
    return thisptr;
}
}   // namespace f4m_1422a03b0

// @f4 0x1422a0410
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a0420 {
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

Traits* target_1422a0420(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a0420

// @f4 0x1422a0480
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a0490 {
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

void* fl_utils_Proxy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0490

// @f4 0x1422a04c0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::`scalar deleting destructor'
namespace f4m_1422a04d0 {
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
void AS3_Instance_dtor(void*, int);

void* fl_utils_Proxy_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a04d0

// @f4 0x1422a0500
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a0510 {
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

Traits* target_1422a0510(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a0510

// @f4 0x1422a0570
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a0580 {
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

void* fl_utils_Timer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a0580

// @f4 0x1422a05b0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::`scalar deleting destructor'
namespace f4m_1422a05c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*, int);
void fl_events_EventDispatcher_dtor(void*);

void* fl_utils_Timer_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68, apArg2);
    }
    fl_events_EventDispatcher_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a05c0

// @f4 0x1422a0600
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::AS3Constructor   as3_obj_utils_dictionary.cpp:382
namespace f4m_1422a0610 {
extern uint64_t AS3_Value_Convert2Boolean(uint64_t);

void fl_utils_Dictionary_AS3Constructor(int64_t argument1,int argument2,uint64_t argument3)
{
  char value1;

  if ((argument2 != 0) && (value1 = (char)AS3_Value_Convert2Boolean((uint64_t)(argument3)), value1 != '\0')) {
    *(uint8_t *)(argument1 + 0x40) = 1;
  }
  return;
}
}   // namespace f4m_1422a0610

// @f4 0x1422a0630
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::AS3Constructor   as3_obj_utils_timer.cpp:155
namespace f4m_1422a0640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    unsigned char m58;
    uint8_t pad59[0x7];
    uint8_t m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void AS3_Value_Convert2Int32(void*, void*, void*);
extern "C" void AS3_Value_Convert2Number(void*, void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void fl_utils_Timer_AS3Constructor(Object* __restrict apArg1, int apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    int tmp2;
    if ((unsigned int)apArg2 < 0x1)
    {
        void* value = apArg1->m28->m80;
        void* error = VM_Error_ctor(&tmp, 0x427, value);
        AS3_VM_ThrowArgumentError(value, error);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    AS3_Value_Convert2Number(apArg3, &tmp2, &apArg1->m60);
    if ((unsigned int)apArg2 >= 2)
    {
        AS3_Value_Convert2Int32(&apArg3->m20, &tmp2, &apArg1->m58);
    }
}
}   // namespace f4m_1422a0640

// @f4 0x1422a06d0
// Scaleform::Hash<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Value,2>,Scaleform::HashNode<Scaleform::GFx::A   sf_hash.h:1300
namespace f4m_1422a06e0 {
// src: PC_PDB_2019 0x1422a06e0
// Scaleform Hash<AS3::Value, AS3::Value>::Add: hashes the key value and adds the key/value pair to the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Value_HashFunctor_op_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Value_HashFunctor_op_call(v); }
    };

    uint8_t data[0x20];
};
}
}

// TYPES}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const unsigned __int64 hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};

// TYPEDEFS{
typedef GFx::AS3::Value AddKey;
typedef GFx::AS3::Value AddValue;
typedef GFx::AS3::Value::HashFunctor AddHashF;
typedef AllocatorLH<AddKey, 2> AddAllocator;
// }TYPEDEFS
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

template <>
void Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::Add(const AddKey& key,
                                                                                   const AddValue& value)
{
    AddNode::NodeRef e(key, value);
    mHash.Add(e);
}
}
}   // namespace f4m_1422a06e0

// @f4 0x1422a0a70
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:414
namespace f4m_1422a0a80 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422a0a80

// @f4 0x1422a0ac0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx:   sf_hash.h:236
namespace f4m_1422a0ad0 {
struct Manager_142290290;

class MemoryManager_1422a0ad0 {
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
    virtual void unk60(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear(void* entry);

struct Table_1422a0ad0 {
    uint64_t unk00;
    uint64_t lastIndex;
    uint8_t slots[1];
};

void Scaleform_HashSetBase_Clear(Table_1422a0ad0** self)
{
    Table_1422a0ad0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            uint8_t* slot = (uint8_t*)(*self) + 0x10 + index * 0x50;
            if (*(int64_t*)slot != -2)
                Scaleform_HashsetCachedNodeEntry_Clear(slot);
        }
        (*reinterpret_cast<MemoryManager_1422a0ad0**>(reinterpret_cast<Manager_142290290**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1422a0ad0

// @f4 0x1422a0b40
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>,Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scal   sf_hash.h:1244
namespace f4m_1422a0b50 {
// The AS3 value keeps its type in the low five bits of its flags word and a
// weak-reference marker in bit nine.  Releasing a value of a scalar type does
// nothing; the remaining types go through one of two release paths.
extern "C" {
void AS3_Value_ReleaseInternal(void* value);       // release an owned reference
void AS3_Value_ReleaseWeakRef(void* value);       // Value::ReleaseWeakRef
}

namespace Scaleform {

struct HashValue {
    uint32_t flags;             // +0: type (low 5 bits), weak-reference flag (bit 9)
    unsigned char rest[28];     // occupy the full 32-byte value slot
};

struct HashNode {
    HashValue key;   // +0x00
    HashValue val;   // +0x20
};

struct CachedNodeEntry {
    int64_t NextInChain;   // +0x00
    uint64_t HashValue;    // +0x08
    HashNode Value;        // +0x10
};

}   // namespace Scaleform

// src: PC_PDB_2019 0x1422a0b50
void Scaleform_HashsetCachedNodeEntry_Clear(Scaleform::CachedNodeEntry* entry)
{
    Scaleform::HashValue* const first = &entry->Value.val;
    Scaleform::HashValue* const second = &entry->Value.key;

    {
        const uint32_t flags = first->flags;
        const int type = static_cast<int>(flags & 0x1Fu);
        if (type > 9) {
            const uint8_t shifted = static_cast<uint8_t>(flags >> 9);
            if (shifted & 1u)
                AS3_Value_ReleaseWeakRef(first);
            else
                AS3_Value_ReleaseInternal(first);
        }
    }
    {
        const uint32_t flags = second->flags;
        const int type = static_cast<int>(flags & 0x1Fu);
        if (type > 9) {
            const uint8_t shifted = static_cast<uint8_t>(flags >> 9);
            if (shifted & 1u)
                AS3_Value_ReleaseWeakRef(second);
            else
                AS3_Value_ReleaseInternal(second);
        }
    }
    entry->NextInChain = -2;
}
}   // namespace f4m_1422a0b50

// @f4 0x1422a0cc0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::DeleteProperty   as3_obj_utils_dictionary.cpp:324
namespace f4m_1422a0cd0 {
struct Result_1422a0cd0
{
    uint8_t flag;
};

struct Element_1422a0cd0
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
};

struct List_1422a0cd0
{
    uint64_t unk00;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    Element_1422a0cd0 unk20[1];
};

struct Holder_1422a0cd0
{
    List_1422a0cd0* list;
};

struct Found_1422a0cd0
{
    Holder_1422a0cd0* holder;
    int64_t index;
};

struct Source_1422a0cd0
{
    uint8_t unk00[0x1a8];
    void* checkValue;
};

struct Owner_1422a0cd0
{
    uint8_t unk00[0x80];
    Source_1422a0cd0* source;
};

struct Context_1422a0cd0
{
    uint8_t unk00[0x28];
    Owner_1422a0cd0* owner;
};

bool AS3_Multiname_ContainsNamespace(void* item, void* checkValue);
void fl_utils_Dictionary_FindKey(Context_1422a0cd0* context, Found_1422a0cd0* found, void* item);
void HashSetBase_Iterator_RemoveAlt(Found_1422a0cd0* found, Element_1422a0cd0* element);

Result_1422a0cd0* fl_utils_Dictionary_DeleteProperty(Context_1422a0cd0* context, Result_1422a0cd0* result, void* item)
{
    uint8_t status = 0;
    void* checkValue = context->owner->source->checkValue;
    if (AS3_Multiname_ContainsNamespace(item, checkValue))
    {
        Found_1422a0cd0 found;
        fl_utils_Dictionary_FindKey(context, &found, item);
        Holder_1422a0cd0* holder = found.holder;
        if (holder)
        {
            List_1422a0cd0* list = holder->list;
            if (list)
            {
                int64_t index = found.index;
                if (index <= list->count)
                {
                    Element_1422a0cd0* element = &list->unk20[index];
                    HashSetBase_Iterator_RemoveAlt(&found, element);
                    status = 1;
                }
            }
        }
    }
    result->flag = status;
    return result;
}
}   // namespace f4m_1422a0cd0

// @f4 0x1422a1010
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::EOFError   as3_obj_utils_bytearray.cpp:837
namespace f4m_1422a1020 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray
					{
					public:
						CheckResult EOFError();

					protected:
						void ThrowEOFError();

					public:
						uint8_t unk00[0x44];
						uint32_t Position;  // 44
						uint8_t unk48[0x10];
						size_t Length;      // 58
					};

					// src: PC_PDB_2019 0x1422a1020
					CheckResult ByteArray::EOFError()
					{
						if (Position >= Length) {
							ThrowEOFError();
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422a1020

// @f4 0x1422a1040
// Scaleform::GFx::AS3::VM::Execute   as3_vm.h:2545
namespace f4m_1422a1050 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

extern "C" void AS3_VM_ExecuteInternalUnsafe(VM* self, Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv, bool flag);
extern "C" void AS3_Value_Swap(Value* self, Value& other);
extern "C" void AS3_Value_ReleaseWeakRef(Value* self);
extern "C" void AS3_Value_ReleaseInternal(Value* self);

class Value {
public:
    int Flags;
    unsigned char _pad0[4];
    unsigned long long Bonus;
    unsigned char value[16];

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    void Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x1422a1050
void VM::Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv)
{
    Value _result;
    AS3_VM_ExecuteInternalUnsafe(this, func, _this, _result, argc, argv, false);
    AS3_Value_Swap(&_result, result);
    if ((_result.Flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)_result.Flags >> 9) & 1))
            AS3_Value_ReleaseWeakRef(&_result);
        else
            AS3_Value_ReleaseInternal(&_result);
    }
}

} } }
}   // namespace f4m_1422a1050

// @f4 0x1422a14d0
// Scaleform::Hash<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Value,2>,Scaleform::HashNode<Scaleform::GFx::A   sf_hash.h:1386
namespace f4m_1422a14e0 {
// src: PC_PDB_2019 0x1422a14e0

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value {
public:
    struct HashFunctor {
        char pad;
        unsigned __int64 operator()(const Value& key) const;
    };
};
} }

template <class T, int SID = 2>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
};

template <class N, class HF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    } TableType;
    TableType* pTable;

    struct Iterator {
        HashSetBase* pContainer;
        __int64 Index;

        Iterator() : pContainer(0), Index(0) {}
        Iterator(HashSetBase* pcont, __int64 idx) : pContainer(pcont), Index(idx) {}
    };

    template <class, class, class, class, class, class, class>
    friend class Hash;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash {
public:
    typedef typename Container::Iterator Iterator;
    Container mHash;

    Iterator Find(const C& key);
};

} // namespace Scaleform

extern "C" unsigned __int64 Value_HashFunctor_op_call(const void* hf, const Scaleform::GFx::AS3::Value& key);

inline unsigned __int64 Scaleform::GFx::AS3::Value::HashFunctor::operator()(const Scaleform::GFx::AS3::Value& key) const {
    return Value_HashFunctor_op_call(this, key);
}

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
typename Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Iterator
Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Find(const C& key)
{
    if (mHash.pTable)
    {
        __int64 index = mHash.findIndexCore(key, mHash.pTable->SizeMask & HashF()(key));
        if (index >= 0)
            return Iterator(&mHash, index);
    }
    return Iterator();
}

typedef Scaleform::GFx::AS3::Value Value_t;
typedef Value_t::HashFunctor HashFunctor_t;
typedef Scaleform::AllocatorLH<Value_t, 2> Allocator_t;
typedef Scaleform::HashNode<Value_t, Value_t, HashFunctor_t> Node_t;
typedef Node_t::NodeHashF NodeHashF_t;
typedef Node_t::NodeAltHashF NodeAltHashF_t;
typedef Scaleform::HashsetCachedNodeEntry<Node_t, NodeHashF_t> Entry_t;
typedef Scaleform::HashSet<Node_t, NodeHashF_t, NodeAltHashF_t, Allocator_t, Entry_t> Container_t;
typedef Scaleform::Hash<Value_t, Value_t, HashFunctor_t, Allocator_t, Node_t, Entry_t, Container_t> Hash_t;

template Hash_t::Iterator Hash_t::Find(const Value_t& key);
}   // namespace f4m_1422a14e0

// @f4 0x1422a1540
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::FindDynamicSlot   as3_obj_utils_dictionary.cpp:268
namespace f4m_1422a1550 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

namespace Instances {
namespace fl {
class Namespace;
}
}

class Multiname {
public:
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data0;
    uint64_t Data1;

    Value() : Flags(0), Bonus(0) {}
    Value(Object* obj);
};

class PropRef {
public:
    union {
        const void* pSI;
        Value* pValue;
        Object* pObject;
    };
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0), This() {}
    PropRef(Object* obj, Value* val)
        : pValue(reinterpret_cast<Value*>(reinterpret_cast<uintptr_t>(val) | 1))
        , This(obj)
    {
    }
};

struct DictionaryEntry {
    uint64_t NextCached;
    uint64_t CachedHash;
    Value First;
    Value Second;
};

struct DictionaryTable {
    uint64_t EntryCount;
    int64_t SizeMask;
    DictionaryEntry Entries[1];
};

struct DictionaryIterator {
    DictionaryTable** pHash;
    int64_t Index;
};

struct VM {
    uint64_t Pad00[53];
    Instances::fl::Namespace* PublicNamespace;

    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
};

struct Traits {
    uint64_t Pad00[16];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

}
}
}

extern void fl_utils_Dictionary_FindKey(const void* dict,
                          Scaleform::GFx::AS3::DictionaryIterator* outIt,
                          const Scaleform::GFx::AS3::Multiname& prop_name);
extern bool AS3_Value_IsValidWeakRef(const Scaleform::GFx::AS3::Value* value);
extern void HashSetBase_Iterator_RemoveAlt(Scaleform::GFx::AS3::DictionaryIterator* it,
                          Scaleform::GFx::AS3::Value* node);
extern void AS3_Value_ctor_2(Scaleform::GFx::AS3::Value* outValue,
                          Scaleform::GFx::AS3::Object* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline Value::Value(Object* obj)
{
    AS3_Value_ctor_2(this, obj);
}

namespace Instances {
namespace fl_utils {

class Dictionary {
public:
    uint64_t Pad08;
    uint64_t Pad10;
    uint64_t Pad18;
    uint64_t Pad20;
    Traits* pTraits;
    uint64_t Pad30;
    uint64_t Pad38;
    bool WeakKeys;

    const Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    virtual PropRef FindDynamicSlot(const Multiname& prop_name);
};

// src: PC_PDB_2019 0x1422a1550
PropRef Dictionary::FindDynamicSlot(const Multiname& prop_name)
{
    if (prop_name.ContainsNamespace(GetVM().GetPublicNamespace())) {
        DictionaryIterator it;
        fl_utils_Dictionary_FindKey(this, &it, prop_name);

        DictionaryTable** pHash = it.pHash;
        if (pHash && *pHash) {
            int64_t index = it.Index;
            if (index <= (*pHash)->SizeMask) {
                if (!WeakKeys || AS3_Value_IsValidWeakRef(&(*pHash)->Entries[index].First)) {
                    return PropRef(reinterpret_cast<Object*>(this),
                                   &(*pHash)->Entries[index].Second);
                }
                HashSetBase_Iterator_RemoveAlt(&it, &(*pHash)->Entries[index].First);
            }
        }
    }

    return PropRef();
}

}
}
}
}
}
}   // namespace f4m_1422a1550

// @f4 0x1422a1640
// Scaleform::GFx::AS3::Object::FindFixedSlot   as3_object.h:894
namespace f4m_1422a1650 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class SlotInfo;
class Multiname;
class Object;

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& name, unsigned __int64& index, Object* obj);

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;

    const SlotInfo* FindFixedSlot(const Multiname& name, unsigned __int64& index);
};

// src: PC_PDB_2019 0x1422a1650
const SlotInfo* Object::FindFixedSlot(const Multiname& name, unsigned __int64& index) {
    Traits* tr = pTraits;
    return Scaleform::GFx::AS3::FindFixedSlot(*tr->pVM, *tr, name, index, this);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a1650

// @f4 0x1422a1cd0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::ForEachChild_GC   as3_obj_utils_dictionary.cpp:342
namespace f4m_1422a1ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    unsigned char m48; // +0x48
};

void AS3_Object_ForEachChild_GC(void*, void*, void*);
void GFx_AS3_ForEachChild_GC(void*, int, void*, void*);

void fl_utils_Dictionary_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    GFx_AS3_ForEachChild_GC(apArg2, apArg1->m40, &apArg1->m48, apArg3);
}
}   // namespace f4m_1422a1ce0

// @f4 0x1422a2590
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,8,Scaleform::GFx::AS3::Value,long>::Func   as3_marshalling.h:2636
namespace f4m_1422a25a0 {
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

namespace Instances { namespace fl_utils { 
class Proxy : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Proxy::*AS3_ThunkFunc1_Method_14)(Value& result, long a0);

// src: PC_PDB_2019 0x1422a25a0
template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 8, Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Proxy* obj = static_cast<Instances::fl_utils::Proxy*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_14)(args.Result, args.a0);
}
}   // namespace f4m_1422a25a0

// @f4 0x1422a2810
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Get   as3_obj_utils_bytearray.cpp:968
namespace f4m_1422a2820 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Copies the first size bytes, independent of the read position.
            // src: PC_PDB_2019 0x1422a2820
            void ByteArray::Get(void* dst, UPInt size)
            {
                Position = 0;
                Read(dst, static_cast<UInt32>(size));
                Position = 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a2820

// @f4 0x1422a2870
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Get   as3_obj_utils_bytearray.cpp:959
namespace f4m_1422a2880 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a2880
{
    uint8_t unk00[0x18];           
    uint32_t refCount;             
};

struct StackObject_1422a2880
{
    void* unk00;                   
    RefCounted_1422a2880* obj;     
};

struct Outer_1422a2880
{
    uint8_t unk00[0x80];           
    void* unk80;                   
};

struct Container_1422a2880
{
    uint8_t unk00[0x28];           
    Outer_1422a2880* outer;        
    uint8_t unk30[0x18];           
    uint32_t count;                
    uint32_t unk4c;                
    uint8_t* data;                 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowArgumentError(void* obj, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

uint8_t fl_utils_ByteArray_Get(Container_1422a2880* container, uint32_t index)
{
    if (index < container->count)
        return container->data[index];

    StackObject_1422a2880 stack;
    Outer_1422a2880* outer = container->outer;
    void* obj = outer->unk80;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&stack, 0x5e4, obj);
    AS3_VM_ThrowArgumentError(obj, value);
    RefCounted_1422a2880* ref = stack.obj;
    if (--ref->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)ref);
    return 0;
}
}   // namespace f4m_1422a2880

// @f4 0x1422a2ba0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty   as3_obj_utils_bytearray.cpp:1028
namespace f4m_1422a2bb0 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char pad[0x18];
    unsigned int RefCount;
};

namespace AS3 {

struct AbsoluteIndex
{
    __int64 Index;
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        __int64 _0;
        __int64 _1;
    };

    unsigned int Flags;
    unsigned int pad04;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    struct Error
    {
        int ID;
        unsigned int pad04;
        struct
        {
            ASStringNode* pNode;
        } Message;
    };
};

template <typename T>
struct SPtr
{
    T* pObject;
};

struct Traits
{
    unsigned char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_utils {

struct ByteArrayData
{
    unsigned char* Data;
};

class ByteArray
{
public:
    unsigned char pad08[0x20];   // 0x08 (vptr at 0x00)
    SPtr<Traits> pTraits;        // 0x28
    unsigned char pad30[0x10];   // 0x30
    unsigned int EncodingEndian; // 0x40
    unsigned int Position;       // 0x44
    unsigned int Length;         // 0x48
    unsigned int pad4C;          // 0x4C
    ByteArrayData Data;          // 0x50

    // src: PC_PDB_2019 0x1422a2bb0
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

}} // Instances::fl_utils

}}} // Scaleform::GFx::AS3

extern "C" Scaleform::GFx::AS3::VM::Error* VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
extern "C" void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
extern "C" void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

// src: PC_PDB_2019 0x1422a2bb0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    signed char v4;
    Scaleform::GFx::AS3::VM* pVM;
    Scaleform::GFx::AS3::VM::Error v9;

    if ((unsigned int)ind.Index < this->Length)
    {
        v4 = (signed char)this->Data.Data[(unsigned int)ind.Index];
    }
    else
    {
        pVM = this->pTraits.pObject->pVM;
        AS3_VM_ThrowArgumentError(pVM, VM_Error_ctor(&v9, 1508, pVM));
        Scaleform::GFx::ASStringNode* pNode = v9.Message.pNode;
        if (--pNode->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(pNode);
        v4 = 0;
    }

    if ((int)(value.Flags & 0x1Fu) > 9)
    {
        unsigned char weakFlags = (unsigned char)(value.Flags >> 9);
        if ((weakFlags & 1) != 0)
            AS3_Value_ReleaseWeakRef(&value);
        else
            AS3_Value_ReleaseInternal(&value);
    }

    value.Flags &= 0xFFFFFFE2u;
    value.Flags |= 2u;
    v9.ID = (signed char)v4;
    value.value = *(Scaleform::GFx::AS3::Value::VU*)&v9;
}
}   // namespace f4m_1422a2bb0

// @f4 0x1422a2c50
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetDynamicProperty   as3_obj_utils_dictionary.cpp:316
namespace f4m_1422a2c60 {
struct Tag {};

struct Object_1422a2c60;
struct Object2_1422a2c60;
struct Object3_1422a2c60;
struct Object4_1422a2c60;

struct Object_1422a2c60
{
    uint8_t pad0[0x48];
    unsigned char m48; 
};

struct Object2_1422a2c60
{
    Object3_1422a2c60* m0; 
};

struct Object3_1422a2c60
{
    uint8_t pad0[0x8];
    void* m8; 
    unsigned char m10; 
};

struct Object4_1422a2c60
{
    void* m0; 
};

void AS3_Value_Assign(void*, void*, void*, Object2_1422a2c60*);

void fl_utils_Dictionary_GetDynamicProperty(Object_1422a2c60* apArg1, int apArg2, void* apArg3, Tag)
{
    Object2_1422a2c60* sub;
    Object2_1422a2c60* value7;
    void* value2;
    void* value3 = apArg3;
    __int64 cur;
    Object4_1422a2c60* cur2;
    sub = (Object2_1422a2c60*)&apArg1->m48;
    value7 = 0;
    if (sub->m0 != 0)
    {
        value2 = &sub->m0->m10;
        value3 = sub->m0->m8;
        cur = 0;
        cur2 = (Object4_1422a2c60*)value2;
        do
        {
            if ((unsigned __int64)cur2->m0 != -2)
            {
                goto L_32;
            }
            cur = cur + 1;
            cur2 = (Object4_1422a2c60*)((uint8_t*)cur2 + 0x50);
        } while (((unsigned __int64)(cur)) <= (unsigned __int64)value3);
        L_32: ;
        value7 = sub;
    }
    AS3_Value_Assign(apArg3, (uint8_t*)value7->m0 + (((((unsigned __int64)(unsigned int)apArg2) * 5) << 4) + 0x40), value3, sub);
}
}   // namespace f4m_1422a2c60

// @f4 0x1422a2cc0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::GetHash   sf_hash.h:1160
namespace f4m_1422a2cd0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The AS3 runtime value; only its size matters to the node's key slot.
class Value {
public:
    unsigned long Flags;        // +0x00
    unsigned __int64 Bonus;     // +0x08
    unsigned char m_value[16];  // +0x10
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 Value_HashFunctor_op_call(const HashFunctor* pFunctor, const void* pData);

// One node of the value hash table: its key comes first.
class NodeRef {
public:
    unsigned __int64 Scaleform_HashNode_GetHash() const;

    Scaleform::GFx::AS3::Value m_value;   // +0x00
};

// src: PC_PDB_2019 0x1422a2cd0
unsigned __int64 NodeRef::Scaleform_HashNode_GetHash() const
{
    HashFunctor h = HashFunctor();
    return Value_HashFunctor_op_call(&h, &m_value);
}
}   // namespace f4m_1422a2cd0

// @f4 0x1422a2ce0
// Scaleform::HashNode<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value::HashFunctor>::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1422a2cf0 {
struct NodeRef
{
    void* m_p;
};

unsigned __int64 Value_HashFunctor_op_call(void* pThis, const void* pData);

unsigned __int64 HashNode_NodeRef_GetHash(const NodeRef* pThis)
{
    char temp[1] = {};
    return Value_HashFunctor_op_call(&temp, pThis->m_p);
}
}   // namespace f4m_1422a2cf0

// @f4 0x1422a2df0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextDynPropIndex   as3_obj_utils_dictionary.cpp:365
namespace f4m_1422a2e00 {
// src: PC_PDB_2019 0x1422a2e00 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        T First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* GetContainer() const { return pHash; }
            __int64 GetIndex() const { return Index; }

        protected:
            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class T, class Mapped, class Hasher, class Allocation, class Node, class Element, class Storage>
    class Hash
    {
    public:
        typedef typename Storage::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Storage mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Mapped, class Hasher, int Id, class Node, class Element>
    class HashLH
        : public Hash<T, Mapped, Hasher, AllocatorLH<T, Id>, Node, Element,
                      HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF,
                              AllocatorLH<T, Id>, Element> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class GlobalSlotIndex;

            // src: PDB 1.10.155 (member, constructors, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 index) : Index(index) {}
                explicit AbsoluteIndex(GlobalSlotIndex index);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

                __int64 Index;
            };

            // src: PDB 1.10.155 (member, constructors, IsValid, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long index) : Index(index) {}
                explicit GlobalSlotIndex(AbsoluteIndex index) : Index(index.Get() + 1) {}

                bool IsValid() const { return Index != 0; }
                unsigned long Get() const { return Index; }

                unsigned long Index;
            };

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex index) : Index(index.Get() - 1) {}

            // src: PDB 1.10.155 (size, IsValidWeakRef)
            class Value
            {
            public:
                struct HashFunctor;

                bool IsValidWeakRef() const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (size; the AS3::Object virtual this class overrides)
                    class Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        uint8_t unknown008[0x38];
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members)
                    class Dictionary : public fl::Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        bool WeakKeys;
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >
                            ValueH;
                    };

                    GlobalSlotIndex Dictionary::GetNextDynPropIndex(GlobalSlotIndex ind) const
                    {
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator first = ValueH.Begin();
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator it(first.GetContainer(),
                                             ind.IsValid() ? static_cast<__int64>(AbsoluteIndex(ind).Get()) : -1);

                        if (!it.IsEnd())
                        {
                            for (++it; !it.IsEnd(); ++it)
                            {
                                if (!WeakKeys || it->First.IsValidWeakRef())
                                {
                                    return GlobalSlotIndex(AbsoluteIndex(it.GetIndex()));
                                }
                            }
                        }

                        return GlobalSlotIndex(0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a2e00

// @f4 0x1422a3170
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName   as3_obj_utils_dictionary.cpp:349
namespace f4m_1422a3180 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GlobalSlotIndex
{
public:
    unsigned long Index;

    bool IsValid() const { return Index != 0; }
    unsigned long Get() const { return Index; }
};

class Value
{
public:
    void Assign(const Value& other);
    bool MakeStrongRef();

private:
    unsigned long Flags;
    unsigned long FlagsPad;
    uint64_t Bonus;
    uint64_t ValueLow;
    uint64_t ValueHigh;
};

struct HashNode
{
    Value First;
    Value Second;
};

struct HashsetCachedNodeEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashLH
{
    TableType* pTable;

    HashsetCachedNodeEntry& E(uint64_t index) const
    {
        return ((HashsetCachedNodeEntry*)(pTable + 1))[index];
    }

    struct ConstIterator
    {
        const HashLH* pHash;
        uint64_t Index;

        ConstIterator(const HashLH* hash, uint64_t idx) : pHash(hash), Index(idx) {}

        const HashNode& operator*() const
        {
            return pHash->E(Index).Value;
        }

        const HashNode* operator->() const
        {
            return &pHash->E(Index).Value;
        }
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        uint64_t idx = 0;
        while (idx <= pTable->SizeMask && E(idx).IsEmpty())
            ++idx;
        return ConstIterator(this, idx);
    }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    uint64_t RefCount;
    uint64_t TraitsPtr;
    uint64_t DynAttrsPtr;
    uint64_t Unused0;
    uint64_t Unused1;
    uint64_t Unused2;
    uint64_t Unused3;
};
} // namespace fl

namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

private:
    bool WeakKeys;
    HashLH ValueH;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a3180
void Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (!ind.IsValid())
        return;

    Scaleform::GFx::AS3::HashLH::ConstIterator it = ValueH.Begin();
    it.Index = ind.Get() - 1;
    name.Assign(it->First);
    if (WeakKeys)
        name.MakeStrongRef();
}
}   // namespace f4m_1422a3180

// @f4 0x1422a3680
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetProperty   as3_obj_utils_dictionary.cpp:293
namespace f4m_1422a3690 {
struct Context_1422a0cd0;
struct Element_1422a0cd0;
struct Found_1422a0cd0;

struct Inner_1422a3690
{
    uint8_t unk00[0x1a8];       
    void* unk1a8;               
};

struct Holder_1422a3690
{
    uint8_t unk00[0x80];        
    Inner_1422a3690* unk80;     
};

struct Source_1422a3690
{
    uint8_t unk00[0x28];        
    Holder_1422a3690* unk28;    
    uint8_t unk30[0x10];        
    bool flag40;                
};

struct SubItem_1422a3690
{
    uint8_t unk00[0x30];        
};

struct Item_1422a3690
{
    uint8_t unk00[0x20];        
    SubItem_1422a3690 sub20;    
};

struct ItemArray_1422a3690
{
    uint8_t unk00[0x08];        
    int64_t count;              
    uint8_t unk10[0x10];        
    Item_1422a3690 items[1];    
};

struct Wrapper_1422a3690
{
    ItemArray_1422a3690* array; 
};

struct Bundle_1422a3690
{
    Wrapper_1422a3690* wrapper; 
    int64_t index;              
};

bool AS3_Multiname_ContainsNamespace(void* arg, void* value);
void fl_utils_Dictionary_FindKey(Context_1422a0cd0*,Found_1422a0cd0*,void*);
bool AS3_Value_IsValidWeakRef(Item_1422a3690* item);
void HashSetBase_Iterator_RemoveAlt(Found_1422a0cd0*,Element_1422a0cd0*);
void AS3_Value_Assign(void* arg, SubItem_1422a3690* sub);

bool* fl_utils_Dictionary_GetProperty(Source_1422a3690* source, bool* result, void* arg3, void* arg4)
{
    bool changed = false;
    Holder_1422a3690* holder = source->unk28;
    Inner_1422a3690* inner = holder->unk80;
    void* value = inner->unk1a8;
    if (AS3_Multiname_ContainsNamespace(arg3, value)) {
        Bundle_1422a3690 bundle;
        fl_utils_Dictionary_FindKey((Context_1422a0cd0*)source, (Found_1422a0cd0*)&bundle, arg3);
        Wrapper_1422a3690* wrapper = bundle.wrapper;
        if (wrapper != 0 && wrapper->array != 0) {
            int64_t index = bundle.index;
            if (index <= wrapper->array->count) {
                if (!source->flag40 || AS3_Value_IsValidWeakRef(&wrapper->array->items[index])) {
                    AS3_Value_Assign(arg4, &wrapper->array->items[index].sub20);
                    changed = true;
                } else {
                    HashSetBase_Iterator_RemoveAlt((Found_1422a0cd0*)&bundle, (Element_1422a0cd0*)(&wrapper->array->items[index]));
                }
            }
        }
    }
    *result = changed;
    return result;
}
}   // namespace f4m_1422a3690

// @f4 0x1422a3a10
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::HasProperty   as3_obj_utils_bytearray.cpp:1033
namespace f4m_1422a3a20 {
// src: PC_PDB_2019 0x1422a3a20 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result);

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PC_PDB_2019 0x1420a1d40
            CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

            class Object
            {
            public:
                // src: PC_PDB_2019 0x1420b01a0
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                uint8_t unknown008[0x38];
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

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        uint8_t unknown040[0x8];
                        unsigned long Length;
                    };

                    bool ByteArray::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        unsigned long ind;
                        if (GetArrayInd(prop_name, ind))
                        {
                            return ind < Length;
                        }
                        return AS3::Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a3a20

// @f4 0x1422a3d20
// Scaleform::DelegatedFile::LGetLength   sf_file.h:307
namespace f4m_1422a3d30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void Scaleform_DelegatedFile_LGetLength(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace f4m_1422a3d30

// @f4 0x1422a3dd0
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary::MakeInstance   as3_obj_utils_dictionary.h:139
namespace f4m_1422a3de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2220[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object*, void*);

void* fl_utils_Dictionary_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m40 = 0;
        result->m0 = DAT_142ee2220;
        apArg1->m0 = result;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422a3de0

// @f4 0x1422a3e50
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::MakeInstance   as3_obj_utils_proxy.h:220
namespace f4m_1422a3e60 {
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

extern unsigned char DAT_142ee25f0[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object*, void*);

void* fl_utils_Proxy_MakeInstance(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m40 = -1;
        result->m0 = DAT_142ee25f0;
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
}   // namespace f4m_1422a3e60

// @f4 0x1422a4080
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeObject   as3_obj_utils_bytearray.cpp:1149
namespace f4m_1422a4090 {
// src: PC_PDB_2019 0x1422a4090

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value;
namespace InstanceTraits {
struct Traits;
namespace fl_utils { struct ByteArray { void MakeObject(Value*, Traits*); }; }
}
}}}

extern "C" {
    void* AS3_Traits_Alloc(void* t);
    void* AS3_Traits_GetConstructor(void* t);
    void fl_Object_ctor_3(void* obj, void* t);
    void AS3_Value_Pick(void* result, void* obj);
}
extern "C" const unsigned char DAT_142ee1ef0[];

void Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeObject(Value* result, Traits* t) {
    void* obj = AS3_Traits_Alloc(t);
    if (obj) {
        fl_Object_ctor_3(obj, t);
        *(void**)obj = (void*)DAT_142ee1ef0;
        void* ctor = AS3_Traits_GetConstructor(t);
        uint32_t* p = (uint32_t*)((uint8_t*)obj + 0x40);
        uint32_t v = (*(uint32_t*)((uint8_t*)ctor + 0x50) & 7) | (*p & 0xffffffe0);
        *(uint64_t*)(p + 1) = 0;
        *p = v;
        *(uint64_t*)((uint8_t*)obj + 0x50) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x58) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x60) = 0;
    } else {
        obj = nullptr;
    }
    AS3_Value_Pick(result, obj);
}
}   // namespace f4m_1422a4090

// @f4 0x1422a4110
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Dictionary::MakeObject   as3_obj_utils_dictionary.cpp:407
namespace f4m_1422a4120 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee2220[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_utils_Dictionary_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142ee2220;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_1422a4120

// @f4 0x1422a4180
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::MakeObject   as3_obj_utils_proxy.cpp:571
namespace f4m_1422a4190 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char DAT_142ee25f0[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_utils_Proxy_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m40 = -1;
        result->m0 = DAT_142ee25f0;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    AS3_Value_Pick(apArg2, value3);
}
}   // namespace f4m_1422a4190

// @f4 0x1422a4200
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::MakeObject   as3_obj_utils_timer.cpp:240
namespace f4m_1422a4210 {
extern void* DAT_142ee2840;

void* AS3_Traits_Alloc(void* arg);
void fl_events_EventDispatcher_ctor_3(void* object, void* arg);
void AS3_Value_Pick(void* target, void* object);

void fl_utils_Timer_MakeObject(void* target, void* arg, void* arg3)
{
    void* object = AS3_Traits_Alloc(arg3);
    if (object != 0)
    {
        fl_events_EventDispatcher_ctor_3(object, arg3);
        *(void**)object = &DAT_142ee2840;
        *(void**)((char*)object + 0x58) = 0;
        *(void**)((char*)object + 0x60) = 0;
        *(void**)((char*)object + 0x68) = 0;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(arg, object);
}
}   // namespace f4m_1422a4210

// @f4 0x1422a4270
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>::Pick   as3_abc_type.h:223
namespace f4m_1422a4280 {
// src: PC_PDB_2019 0x1422a4280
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
				namespace fl_utils
				{
					class ByteArray : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>;
		}
	}
}
}   // namespace f4m_1422a4280

// @f4 0x1422a42d0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read   as3_obj_utils_bytearray.cpp:848
namespace f4m_1422a42e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CheckResult
{
    bool Result;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    CheckResult Read(void* dest, unsigned long buff_size);

private:
    char pad00[0x44];
    uint32_t Position;
    uint32_t Length;
    char pad4C[4];
    uint8_t* Data;
    uint64_t DataSize;
};

}
}
}
}
}

extern "C" void fl_utils_ByteArray_ThrowEOFError(void* self);
extern "C" void memcpy_f(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x1422a42e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read(void* dest, unsigned long buff_size)
{
    CheckResult result;
    uint32_t position = Position;
    uint32_t end = position + buff_size;
    if (end > DataSize)
    {
        fl_utils_ByteArray_ThrowEOFError(this);
        result.Result = false;
        return result;
    }
    memcpy_f(dest, Data + position, buff_size);
    Position += buff_size;
    result.Result = true;
    return result;
}
}   // namespace f4m_1422a42e0

// @f4 0x1422a4350
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadS16   as3_obj_utils_bytearray.h:182
namespace f4m_1422a4360 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint16_t SwapBytes(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
protected:
    bool ReadBytes(void* dst, unsigned size) {
        const unsigned newPos = Position + size;
        if (newPos > Length) {
            ThrowEOFError();
            return false;
        }
        memcpy(dst, Data + Position, size);
        Position = newPos;
        return true;
    }
    int16_t ReadS16();
    void ThrowEOFError();
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
    unsigned Position;       // 44
    uint64_t unk48;
    const char* Data;        // 50
    size_t Length;           // 58
};
}}}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a4360
int16_t ByteArray::ReadS16() {
    uint16_t v;
    if (!ReadBytes(&v, sizeof(v)))
        return static_cast<int16_t>(v);
    if (Endian != endianLittle)
        v = SwapBytes(v);
    return static_cast<int16_t>(v);
}
}   // namespace f4m_1422a4360

// @f4 0x1422a43a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadU16   as3_obj_utils_bytearray.cpp:927
namespace f4m_1422a43b0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a43b0
            UInt16 ByteArray::ReadU16()
            {
                UInt16 v;
                if (Read(&v, sizeof(v)))
                    AdjustByteOrder(v);
                return v;
            }
        }
    } } }
}
}   // namespace f4m_1422a43b0

// @f4 0x1422a4530
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Resize   as3_obj_utils_bytearray.cpp:911
namespace f4m_1422a4540 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size);
                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Grows the buffer with zero bytes if needed; the position stays inside the new length.
            // src: PC_PDB_2019 0x1422a4540
            void ByteArray::Resize(UInt32 size)
            {
                const UPInt oldSize = Data.GetSize();
                if (size > oldSize)
                {
                    Data.Resize(size);
                    memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                }
                Length = size;
                if (Position > Length)
                    Position = Length;
            }
        }
    } } }
}
}   // namespace f4m_1422a4540

// @f4 0x1422a45a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Set   as3_obj_utils_bytearray.cpp:975
namespace f4m_1422a45b0 {
struct ByteArray_1422a45b0 {
    uint8_t unk00[0x48];   
    uint32_t capacity;     
    uint32_t pad4c;        
    uint8_t* data;         
};

void fl_utils_ByteArray_Resize(ByteArray_1422a45b0* array, uint32_t newCount);

void fl_utils_ByteArray_Set(ByteArray_1422a45b0* array, uint32_t index, uint8_t value)
{
    if (index >= array->capacity)
        fl_utils_ByteArray_Resize(array, index + 1);

    array->data[index] = value;
}
}   // namespace f4m_1422a45b0

// @f4 0x1422a45e0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Set   as3_obj_utils_bytearray.cpp:983
namespace f4m_1422a45f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x44];
    int m44; // +0x44
};

void fl_utils_ByteArray_Write(Object*);

void fl_utils_ByteArray_Set_2(Object* apArg1)
{
    apArg1->m44 = 0;
    fl_utils_ByteArray_Write(apArg1);
    apArg1->m44 = 0;
}
}   // namespace f4m_1422a45f0

// @f4 0x1422a4640
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::SetProperty   as3_obj_utils_bytearray.cpp:990
namespace f4m_1422a4650 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Multiname;
class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
public:
    char pad08[0x38];
};
}
namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

protected:
    void Resize(unsigned long newSize);

public:
    uint32_t Encoding;          // 0x40
    uint32_t Position;          // 0x44
    uint32_t Length;            // 0x48
    char pad4c[4];
    unsigned char* Data;        // 0x50
};

// src: PC_PDB_2019 0x1422a4650
CheckResult ByteArray::SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind))
    {
        unsigned long v;
        if (!value.Convert2UInt32(v))
            return false;
        unsigned char b = (unsigned char)v;
        unsigned long i = ind;
        if (i >= Length)
            Resize(i + 1);
        Data[i] = b;
        return true;
    }
    return Object::SetProperty(prop_name, value);
}

}}}}}
}   // namespace f4m_1422a4650

// @f4 0x1422a46f0
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::SetProperty   as3_obj_utils_dictionary.cpp:287
namespace f4m_1422a4700 {
struct Object;
struct Object2;
struct Object3;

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
    virtual void vf14(void*, void*, int);
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* fl_utils_Dictionary_SetProperty(Object* apArg1, Object3* apArg2, Object2* apArg3, void* apArg4)
{
    apArg1->vf14(&apArg3->m10, apArg4, 0);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422a4700

// @f4 0x1422a4a60
// Scaleform::Alg::ByteUtil::SwapOrder   sf_alg.h:939
namespace f4m_1422a4a70 {
namespace Scaleform
{
    typedef unsigned __int64 UInt64;

    namespace Alg { namespace ByteUtil
    {
        inline UInt64 SwapOrder(UInt64 v)
        {
            return (v >> 56) |
                   ((v & UInt64(0x00FF000000000000ULL)) >> 40) |
                   ((v & UInt64(0x0000FF0000000000ULL)) >> 24) |
                   ((v & UInt64(0x000000FF00000000ULL)) >> 8) |
                   ((v & UInt64(0x00000000FF000000ULL)) << 8) |
                   ((v & UInt64(0x0000000000FF0000ULL)) << 24) |
                   ((v & UInt64(0x000000000000FF00ULL)) << 40) |
                   (v << 56);
        }

        // src: PC_PDB_2019 0x1422a4a70
        double SwapOrder(double p)
        {
            union
            {
                double d;
                UInt64 v;
            } u;
            u.d = p;
            u.v = SwapOrder(u.v);
            return u.d;
        }
    } }
}
}   // namespace f4m_1422a4a70

// @f4 0x1422a4b00
// Scaleform::Alg::ByteUtil::SwapOrder   sf_alg.h:916
namespace f4m_1422a4b10 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {

// src: PC_PDB_2019 0x1422a4b10
unsigned __int64 SwapOrder(unsigned __int64 v)
{
    return ((v & 0x00000000000000FFull) << 56) |
           ((v & 0x000000000000FF00ull) << 40) |
           ((v & 0x0000000000FF0000ull) << 24) |
           ((v & 0x00000000FF000000ull) << 8) |
           ((v & 0x000000FF00000000ull) >> 8) |
           ((v & 0x0000FF0000000000ull) >> 24) |
           ((v & 0x00FF000000000000ull) >> 40) |
           ((v & 0xFF00000000000000ull) >> 56);
}

} // namespace ByteUtil
} // namespace Alg
} // namespace Scaleform
}   // namespace f4m_1422a4b10

// @f4 0x1422a4b90
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ThrowEOFError   as3_obj_utils_bytearray.cpp:821
namespace f4m_1422a4ba0 {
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
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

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

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError();
};

// src: PC_PDB_2019 0x1422a4ba0
void ByteArray::ThrowEOFError()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1422a4ba0

// @f4 0x1422a4c60
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ThrowMemoryError   as3_obj_utils_bytearray.cpp:829
namespace f4m_1422a4c70 {
void AS3_Value_ReleaseInternal(void* value) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    void Assign(const Value& other) throw();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsObjectKind() const { return (unsigned)(GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNullObject() const { return IsObjectKind() && pObject == 0; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t Bonus;     // 0x08
    void* pObject;      // 0x10
    uint64_t pad18;

private:
    void ReleaseWeakRef() throw();
};

class VMAppDomain;

namespace Instances { namespace fl_utils { class ByteArray; } }

class VM
{
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* className, VMAppDomain& appDomain, Value& result, unsigned argc, const Value* argv, bool extCall) throw();
public:

    char pad00[0xa8];
    bool HandleException;           // 0xa8
    Value ExceptionObj;             // 0xb0
    char pad_d0[0x1a0 - 0xd0];
    VMAppDomain* pCurrentAppDomain; // 0x1a0
};

class TracedObject
{
public:
    char pad00[0x28];
    struct Traits { char pad[0x80]; VM* pVM; }* pTraits;
};

namespace Instances { namespace fl_utils {

class ByteArray : public TracedObject
{
public:
    void ThrowMemoryError();
};

// src: PC_PDB_2019 0x1422a4c70
void ByteArray::ThrowMemoryError()
{
    Value v;
    VM& vm = *pTraits->pVM;
    vm.Construct("flash.errors.MemoryError", *vm.pCurrentAppDomain, v, 0, 0, true);
    if (!vm.HandleException && !v.IsUndefined() && !v.IsNullObject())
    {
        VM& vm2 = *pTraits->pVM;
        vm2.HandleException = true;
        vm2.ExceptionObj.Assign(v);
    }
}

}}

}}}
}   // namespace f4m_1422a4c70

// @f4 0x1422a4d30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:899
namespace f4m_1422a4d40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4d40
            void ByteArray::Write(SInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4d40

// @f4 0x1422a4dc0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:887
namespace f4m_1422a4dd0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4dd0
            void ByteArray::Write(UInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace f4m_1422a4dd0

// @f4 0x1422a4e50
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.h:171
namespace f4m_1422a4e60 {
namespace Scaleform
{
    typedef uint16_t UInt16;
    typedef unsigned long UInt32;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T>
    struct ArrayPODStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType
                {
                    encDefault
                };

                enum EndianType
                {
                    endianBig = 0,
                    endianLittle = 1
                };

            protected:
                void Write(const void* src, UInt32 size);
                void Write(UInt16 v);

                EncodingType            Encoding : 3;
                EndianType              Endian : 2;
                UInt32                  Position;
                UInt32                  Length;
                ArrayPODStandIn<uint8_t> Data;
            };

            // src: PC_PDB_2019 0x1422a4e60
            void ByteArray::Write(UInt16 v)
            {
                if (Endian != endianLittle)
                    v = Alg::ByteUtil::SwapOrder(v);
                Write(&v, sizeof(v));
            }
        }
    } } }
}
}   // namespace f4m_1422a4e60

// @f4 0x1422a4e80
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:862
namespace f4m_1422a4e90 {
namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned long UInt32;
typedef size_t        UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;

    void Resize(UPInt newSize);
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;

    UPInt       GetSize() const          { return Data.Size; }
    void        Resize(UPInt newSize)    { Data.Resize(newSize); }
    ValueType*  GetDataPtr()             { return Data.Data; }
    ValueType&  operator[](UPInt index)  { return Data.Data[index]; }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
    class Object
    {
    protected:
        uint8_t ObjectData[0x40];
    };
}}
namespace Instances { namespace fl_utils {
    class ByteArray : public Instances::fl::Object
    {
    public:
        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
        enum EndianType { endianBig = 0, endianLittle = 1 };

    protected:
        void Resize(UInt32 size)
        {
            const UPInt cur_size = Data.GetSize();
            if (size > cur_size)
            {
                Data.Resize(size);
                memset(Data.GetDataPtr() + cur_size, 0, size - cur_size);
            }

            Length = size;
            if (Position > Length)
                Position = Length;
        }

        void Write(const void* src, UInt32 buff_size);

    private:
        EncodingType       Encoding : 3;
        EndianType         Endian : 2;
        UInt32             Position;
        UInt32             Length;
        ArrayLH_POD<UInt8> Data;
    };

// src: PC_PDB_2019 0x1422a4e90
void ByteArray::Write(const void* src, UInt32 buff_size)
{
    if (Position + buff_size >= Data.GetSize())
        Resize(Position + buff_size);
    else if (Position + buff_size >= Length)
        Length = Position + buff_size;

    memcpy(Data.GetDataPtr() + Position, src, buff_size);
    Position += buff_size;
}

}}
}}
}
}   // namespace f4m_1422a4e90

// @f4 0x1422a4f30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Write   as3_obj_utils_bytearray.cpp:875
namespace f4m_1422a4f40 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4f40
            void ByteArray::Write(bool v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v ? 1 : 0;
            }
        }
    } } }
}
}   // namespace f4m_1422a4f40

// @f4 0x1422a4fd0
// Scaleform::DelegatedFile::Write   sf_file.h:314
namespace f4m_1422a4fe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void Scaleform_DelegatedFile_Write(Object* apArg1)
{
    apArg1->m10->vf9();
}
}   // namespace f4m_1422a4fe0

// @f4 0x1422a4fe0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::bytesAvailableGet   as3_obj_utils_bytearray.cpp:206
namespace f4m_1422a4ff0 {
// src: PC_PDB_2019 0x1422a4ff0

// The Scaleform AS3 byte array is not part of the shared headers, so the pieces this getter
// needs are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_utils
{

// The object every AS3 instance derives from: the virtual table and the instance state.
class Object
{
public:
    virtual void Unk_00();
    virtual void Unk_08();

    unsigned __int64 m_state[7];       // 0x08..0x40
};

// The byte buffer a byte array stores its data in: the element block, the live size and the
// capacity it was grown to.
class ByteArrayData
{
public:
    unsigned long GetSize() const
    {
        return m_size;
    }

    unsigned char* m_pData;            // 0x00
    unsigned long m_size;              // 0x08
    unsigned long m_capacity;          // 0x0c
};

// The AS3 ByteArray: the read position, the length that was written and the backing buffer,
// after the flags that say how the bytes are interpreted.
class ByteArray : public Object
{
public:
    void bytesAvailableGet(unsigned long& result);

    unsigned long m_encodingAndEndian; // 0x40, 3-bit encoding and 2-bit endian flag
    unsigned long Position;            // 0x44
    unsigned long Length;              // 0x48
    ByteArrayData Data;                // 0x50
};

// Reports how many bytes are still readable from the current position to the end of the buffer.
void ByteArray::bytesAvailableGet(unsigned long& result)
{
    result = Data.GetSize() - Position;
}

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422a4ff0

// @f4 0x1422a4ff0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear   as3_obj_utils_bytearray.cpp:280
namespace f4m_1422a5000 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ValueDetail
{
struct Extra { uint64_t data[2]; };
struct VU { uint64_t data[2]; };
}
struct Value
{
    uint64_t Flags;
    ValueDetail::Extra Bonus;
    ValueDetail::VU value;
};
namespace Instances
{
namespace fl
{
struct Object { uint64_t vtable; };
}
namespace fl_utils
{
struct ByteArrayArrayData
{
    uint64_t field50;
    uint64_t Capacity;
    uint64_t Data;
};
struct ByteArray : fl::Object
{
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint32_t EncodingAndEndian;
    uint32_t Position;
    uint32_t Length;
    uint32_t field4c;
    ByteArrayArrayData Data;

    // src: PC_PDB_2019 0x1422a5000
    void clear(Value const& result);
};
}
}
}
}
}

extern "C" void Scaleform_ArrayDataBase_Reserve(void* data, const void* source, size_t count);

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear(Value const& result)
{
    ByteArray* obj = this;
    ByteArrayArrayData* data = &obj->Data;
    if (data->Capacity > 0 && (data->Data & 0xFFFFFFFFFFFFFFFEull) > 0)
        Scaleform_ArrayDataBase_Reserve(data, data, 0);
    data->Capacity = 0;
    obj->Position = 0;
    obj->Length = 0;
}
}   // namespace f4m_1422a5000

// @f4 0x1422a5040
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::compress   as3_obj_utils_bytearray.cpp:289
namespace f4m_1422a5050 {
struct Object_1422a6770;

struct State_1422a5050 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint32_t unk44; 
    uint32_t count; 
    uint32_t unk4c; 
    void* buffer;   
};

struct Allocator_1422a5050 {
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
    virtual void unk68();
    virtual void* unk70(void* owner, uint64_t size, uint32_t flags);
};

extern void* Scaleform_Memory_pGlobalHeap;

void compress2(void* destination, uint64_t* size, void* source, uint32_t count, int mode);
void fl_utils_ByteArray_Write(Object_1422a6770*, double*, uint32_t);

void fl_utils_ByteArray_compress(State_1422a5050* state)
{
    if (state->count == 0)
        return;

    uint64_t size = (uint32_t)(((state->count * 3) >> 1) + 0x20);
    void* result = (*reinterpret_cast<Allocator_1422a5050**>(&Scaleform_Memory_pGlobalHeap))->unk70(state, size, 0);

    compress2(result, &size, state->buffer, state->count, 9);

    state->count = 0;
    if (state->unk44 > 0)
        state->unk44 = 0;

    fl_utils_ByteArray_Write(reinterpret_cast<Object_1422a6770*>(state), reinterpret_cast<double*>(result), (uint32_t)size);
    (*reinterpret_cast<Allocator_1422a5050**>(&Scaleform_Memory_pGlobalHeap))->unk60(result);
}
}   // namespace f4m_1422a5050

// @f4 0x1422a50d0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::currentCountGet   as3_obj_utils_timer.cpp:65
namespace f4m_1422a50e0 {
struct Data_1422a50e0 { unsigned char unknown[0x50]; unsigned value; };
struct Binding_1422a50e0 { unsigned char unknown[0x5c]; unsigned fallback; unsigned char gap[8]; Data_1422a50e0* data; };

void fl_utils_Timer_currentCountGet(const Binding_1422a50e0* self, unsigned* result)
{
    *result = self->data ? self->data->value : self->fallback;
}
}   // namespace f4m_1422a50e0

// @f4 0x1422a50f0
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::defaultObjectEncodingGet   as3_obj_utils_bytearray.cpp:1179
namespace f4m_1422a5100 {
struct Record_1422a5100
{
    unsigned char unknown[0x50];
    unsigned value;
};

void fl_utils_ByteArray_defaultObjectEncodingGet(const Record_1422a5100* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5100

// @f4 0x1422a5100
// Scaleform::GFx::AS3::Classes::fl_utils::ByteArray::defaultObjectEncodingSet   as3_obj_utils_bytearray.cpp:1168
namespace f4m_1422a5110 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Inner_1422a5110 {
    uint8_t unk00[0x80];   
    void* item;            
};

struct Context_1422a5110 {
    uint8_t unk00[0x28];       
    Inner_1422a5110* inner;    
    uint8_t unk30[0x20];       
    uint32_t mode;             
};

struct RefCounted_1422a5110 {
    uint8_t unk00[0x18];       
    uint32_t refCount;         
};

struct Local_1422a5110 {
    uint8_t unk00[0x08];            
    RefCounted_1422a5110* object;   
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowRangeError(void* item, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_ByteArray_defaultObjectEncodingSet(Context_1422a5110* context, void* unused, uint32_t value)
{
    if (value == 0 || value == 3) {
        context->mode = value;
        return;
    }

    Local_1422a5110 local;
    void* item = context->inner->item;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x422, item);
    AS3_VM_ThrowRangeError(item, result);
    RefCounted_1422a5110* refObj = local.object;
    if (--refObj->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a5110

// @f4 0x1422a5160
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::deflate   as3_obj_utils_bytearray.cpp:314
namespace f4m_1422a5170 {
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
namespace fl_utils {

class ByteArray
{
public:
    void deflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::deflate() is not implemented"
void ByteArray::deflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::deflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a5170

// @f4 0x1422a5190
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::delayGet   as3_obj_utils_timer.cpp:75
namespace f4m_1422a51a0 {
struct Record_1422a51a0
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void fl_utils_Timer_delayGet(const Record_1422a51a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a51a0

// @f4 0x1422a51a0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::delaySet   as3_obj_utils_timer.cpp:82
namespace f4m_1422a51b0 {
struct Record_1422a51b0
{
    unsigned char unknown[0x60];
    double value;
};

void fl_utils_Timer_delaySet(Record_1422a51b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1422a51b0

// @f4 0x1422a51b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::endianGet   as3_obj_utils_bytearray.cpp:212
namespace f4m_1422a51c0 {
struct ASStringNode
{
    char reserved[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* Node;
};

struct EndianManagerHost
{
    char reserved[0x208];
    void* Manager;
    void* GetManager() const { return Manager; }
};

struct EndianVM
{
    char reserved[0x10];
    EndianManagerHost* Host;
};

struct EndianObject
{
    char reserved[0x80];
    EndianVM* VM;
};

struct EndianByteArray
{
    char reserved0[0x28];
    EndianObject* Object;
    char reserved1[0x10];
    unsigned char Flags;
    char reserved2[0x37];
};

extern "C" ASStringNode* GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, unsigned __int64 length, unsigned __int64 hash);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

void fl_utils_ByteArray_endianGet(EndianByteArray* self, ASString& result)
{
    ASStringNode* node;
    if (!(self->Flags & 0x18))
        node = GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "bigEndian", 9, 0);
    else
        node = GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "littleEndian", 12, 0);
    node->RefCount += 2;
    ASStringNode* previous = result.Node;
    if (--previous->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);
    result.Node = node;
    if (--node->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace f4m_1422a51c0

// @f4 0x1422a5230
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::endianSet   as3_obj_utils_bytearray.cpp:221
namespace f4m_1422a5240 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct StringEntry_1422a5240 {
    const char* name;                              
};

struct EndianHolder_1422a5240 {
    StringEntry_1422a5240* entry;                  
};

struct ErrorSource_1422a5240 {
    uint8_t unk00[0x80];                           
    void* unk80;                                   
};

struct FlagsObject_1422a5240 {
    uint8_t unk00[0x28];                           
    ErrorSource_1422a5240* unk28;                  
    uint8_t unk30[0x10];                           
    uint32_t flags;                                
};

struct RefCounter_1422a5240 {
    uint8_t unk00[0x18];                           
    uint32_t refCount;                             
};

struct LocalState_1422a5240 {
    uint64_t unk00;                                
    RefCounter_1422a5240* unk08;                   
};

extern char DAT_142ec8810[];
extern char DAT_142ec8820[];

extern "C" int strcmp_f(const char* left, const char* right);
void* VM_Error_ctor(FindResult_1422a5590*, uint32_t, void*);
void AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_ByteArray_endianSet(FlagsObject_1422a5240* object, void* context, EndianHolder_1422a5240* holder)
{
    const char* name = holder->entry->name;

    if (strcmp_f(name, DAT_142ec8810) == 0)
    {
        object->flags &= ~0x18u;
        return;
    }

    if (strcmp_f(name, DAT_142ec8820) == 0)
    {
        object->flags &= ~0x10u;
        object->flags |= 8u;
        return;
    }

    void* source = object->unk28->unk80;
    LocalState_1422a5240 state;
    void* result = VM_Error_ctor(reinterpret_cast<FindResult_1422a5590*>(&state), 0x5e4, source);
    AS3_VM_ThrowArgumentError(source, result);

    RefCounter_1422a5240* counter = state.unk08;
    if (--counter->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefObject_1422a5590*>(counter));
}
}   // namespace f4m_1422a5240

// @f4 0x1422a52d0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxycallProperty   as3_obj_utils_proxy.cpp:80
namespace f4m_1422a52e0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct ObjectB_1422a52e0;

struct ObjectA_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    ObjectB_1422a52e0* inner;           
};

struct ObjectB_1422a52e0 {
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

struct RefCounted_1422a52e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint32_t refCount;                  
};

struct Handle_1422a52e0 {
    uint64_t unk00;                     
    RefCounted_1422a52e0* object;       
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* target, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxycallProperty(ObjectA_1422a52e0* outer)
{
    void* target = outer->inner->target;
    Handle_1422a52e0 handle;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&handle, 0x82a, target);
    AS3_VM_ThrowError(target, result);
    RefCounted_1422a52e0* object = handle.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a52e0

// @f4 0x1422a5320
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxydeleteProperty   as3_obj_utils_proxy.cpp:88
namespace f4m_1422a5330 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Counted_1422a5330 {
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t unk08;    
    uint32_t unk0c;    
    uint32_t unk10;    
    uint32_t unk14;    
    uint32_t refCount; 
};

struct Local_1422a5330 {
    void* unk00;                   
    Counted_1422a5330* refObject;  
};

struct Inner_1422a5330 {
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
    void* obj;   
};

struct Outer_1422a5330 {
    void* unk00;            
    void* unk08;            
    void* unk10;            
    void* unk18;            
    void* unk20;            
    Inner_1422a5330* inner; 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* obj, void* arg);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxydeleteProperty(Outer_1422a5330* self)
{
    Inner_1422a5330* inner = self->inner;
    Local_1422a5330 local;
    void* obj = inner->obj;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82c, obj);
    AS3_VM_ThrowError(obj, result);
    Counted_1422a5330* counted = local.refObject;
    if (--counted->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)counted);
}
}   // namespace f4m_1422a5330

// @f4 0x1422a5370
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxygetDescendants   as3_obj_utils_proxy.cpp:96
namespace f4m_1422a5380 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a5380 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    int32_t refCount;    
};

struct Local_1422a5380 {
    uint64_t unk00;                  
    RefCounted_1422a5380* object;    
};

struct Mid_1422a5380 {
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

struct Context_1422a5380 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    Mid_1422a5380* unk28;    
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* resource, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxygetDescendants(Context_1422a5380* self)
{
    Local_1422a5380 local;
    void* resource = self->unk28->unk80;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82d, resource);
    AS3_VM_ThrowError(resource, value);
    RefCounted_1422a5380* object = local.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5380

// @f4 0x1422a53c0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxygetProperty   as3_obj_utils_proxy.cpp:104
namespace f4m_1422a53d0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint32_t refCount;                 
};

struct Local_1422a53d0 {
    void* unk00;                       
    RefObj_1422a53d0* target;          
};

struct MidObj_1422a53d0 {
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

struct Context_1422a53d0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    MidObj_1422a53d0* unk28;           
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* node, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxygetProperty(Context_1422a53d0* context)
{
    void* node = context->unk28->unk80;
    Local_1422a53d0 local;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x828, node);
    AS3_VM_ThrowError(node, result);
    RefObj_1422a53d0* target = local.target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)target);
}
}   // namespace f4m_1422a53d0

// @f4 0x1422a5410
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxyhasProperty   as3_obj_utils_proxy.cpp:112
namespace f4m_1422a5420 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct TargetObject_1422a5420 {
    uint64_t unk00; 
};

struct MidObject_1422a5420 {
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
    TargetObject_1422a5420* target; 
};

struct OuterObject_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    MidObject_1422a5420* mid; 
};

struct RefCounted_1422a5420 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    int refCount; 
};

struct LocalStruct_1422a5420 {
    uint64_t unk00; 
    RefCounted_1422a5420* object; 
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void*,void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxyhasProperty(OuterObject_1422a5420* self)
{
    MidObject_1422a5420* mid = self->mid;
    TargetObject_1422a5420* target = mid->target;
    LocalStruct_1422a5420 local;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x82b, (void*)target);
    AS3_VM_ThrowError((void*)target, value);
    RefCounted_1422a5420* object = local.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5420

// @f4 0x1422a5460
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxyisAttribute   as3_obj_utils_proxy.cpp:120
namespace f4m_1422a5470 {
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
namespace fl_utils {

class Proxy
{
public:
    void isAttribute(bool& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Proxy::flash_proxyisAttribute() is not implemented"
void Proxy::isAttribute(bool&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Proxy::flash_proxyisAttribute() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a5470

// @f4 0x1422a5490
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextName   as3_obj_utils_proxy.cpp:127
namespace f4m_1422a54a0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    int32_t refCount;           
};

struct Holder_1422a54a0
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
    RefCounted_1422a54a0* unk80; 
};

struct Source_1422a54a0
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    Holder_1422a54a0* unk28;    
};

struct Local_1422a54a0
{
    void* unk00;                        
    RefCounted_1422a54a0* unk08;        
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void*,void*);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextName(Source_1422a54a0* self)
{
    Holder_1422a54a0* holder = self->unk28;
    RefCounted_1422a54a0* obj = holder->unk80;

    Local_1422a54a0 local;
    void* value = VM_Error_ctor((FindResult_1422a5590*)&local, 0x83a, (void*)obj);
    AS3_VM_ThrowError((void*)obj, value);

    RefCounted_1422a54a0* released = local.unk08;
    if (--released->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)released);
}
}   // namespace f4m_1422a54a0

// @f4 0x1422a54e0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextNameIndex   as3_obj_utils_proxy.cpp:135
namespace f4m_1422a54f0 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefCounted_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint32_t refCount;                       
};

struct Local_1422a54f0 {
    uint64_t unk00;                          
    RefCounted_1422a54f0* refObj;            
};

struct Inner_1422a54f0 {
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

struct Outer_1422a54f0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    Inner_1422a54f0* inner;                  
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* object, void* value);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextNameIndex(Outer_1422a54f0* self)
{
    Inner_1422a54f0* inner = self->inner;
    Local_1422a54f0 local;
    void* object = inner->unk80;
    void* result = VM_Error_ctor((FindResult_1422a5590*)&local, 0x839, object);
    AS3_VM_ThrowError(object, result);
    RefCounted_1422a54f0* refObj = local.refObj;
    if (--refObj->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)refObj);
}
}   // namespace f4m_1422a54f0

// @f4 0x1422a5530
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxynextValue   as3_obj_utils_proxy.cpp:143
namespace f4m_1422a5540 {
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct RefObj_1422a5540 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

struct LocalResult_1422a5540 {
    uint64_t unk00;                     
    RefObj_1422a5540* object;           
};

struct Table_1422a5540 {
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
    void* entry;         
};

struct Source_1422a5540 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    Table_1422a5540* table;             
};
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowError(void* entry, void* result);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_utils_Proxy_flash_proxynextValue(Source_1422a5540* source)
{
    Table_1422a5540* table = source->table;
    void* entry = table->entry;

    LocalResult_1422a5540 result;
    void* found = VM_Error_ctor((FindResult_1422a5590*)&result, 0x83b, entry);

    AS3_VM_ThrowError(entry, found);

    RefObj_1422a5540* object = result.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)object);
}
}   // namespace f4m_1422a5540

// @f4 0x1422a5580
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::flash_proxysetProperty   as3_obj_utils_proxy.cpp:151
namespace f4m_1422a5590 {
struct RefObject_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    uint32_t refCount;               
};

struct Inner_1422a5590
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
    RefObject_1422a5590* target;     
};

struct Outer_1422a5590
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    Inner_1422a5590* inner;          
};

struct FindResult_1422a5590
{
    void* first;                     
    RefObject_1422a5590* second;     
};

void* VM_Error_ctor(FindResult_1422a5590* out, uint32_t id, void* obj);
void AS3_VM_ThrowError(void* first, void* second);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590* obj);

void fl_utils_Proxy_flash_proxysetProperty(Outer_1422a5590* self)
{
    RefObject_1422a5590* target = self->inner->target;
    FindResult_1422a5590 result;
    void* found = VM_Error_ctor(&result, 0x829, target);
    AS3_VM_ThrowError(target, found);
    RefObject_1422a5590* obj = result.second;
    if (--obj->refCount == 0)
        GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace f4m_1422a5590

// @f4 0x1422a55d0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::inflate   as3_obj_utils_bytearray.cpp:321
namespace f4m_1422a55e0 {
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
namespace fl_utils {

class ByteArray
{
public:
    void inflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::inflate() is not implemented"
void ByteArray::inflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::inflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422a55e0

// @f4 0x1422a5600
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::lengthGet   as3_obj_utils_bytearray.cpp:234
namespace f4m_1422a5610 {
struct Record_1422a5610
{
    unsigned char unknown[0x48];
    unsigned value;
};

void fl_utils_ByteArray_lengthGet(const Record_1422a5610* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a5610

// @f4 0x1422a5610
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::lengthSet   as3_obj_utils_bytearray.cpp:241
namespace f4m_1422a5620 {
void fl_utils_ByteArray_Resize(void*, int, int);

void fl_utils_ByteArray_lengthSet(void* apArg1, void* apArg2, int apArg3)
{
    fl_utils_ByteArray_Resize(apArg1, apArg3, apArg3);
}
}   // namespace f4m_1422a5620

// @f4 0x1422a5620
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::objectEncodingGet   as3_obj_utils_bytearray.cpp:249
namespace f4m_1422a5630 {
struct FlagsHolder_1422a5630
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;      
};

void fl_utils_ByteArray_objectEncodingGet(FlagsHolder_1422a5630* holder, int* out)
{
    *out = (int)(holder->flags << 29) >> 29;
}
}   // namespace f4m_1422a5630

// @f4 0x1422a5630
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::objectEncodingSet   as3_obj_utils_bytearray.cpp:255
namespace f4m_1422a5640 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    int m40;
    void fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowRangeError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

void Object::fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3)
{
    StackObj20 tmp;
    if (apArg3 != 0 && apArg3 != 3)
    {
        void* value = this->m28->m80;
        AS3_VM_ThrowRangeError(value, VM_Error_ctor(&tmp, 0x422, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    (&this->m40)[0] &= -8;
    (&this->m40)[0] |= 7 & apArg3;
}
}   // namespace f4m_1422a5640

// @f4 0x1422a56a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::positionGet   as3_obj_utils_bytearray.cpp:266
namespace f4m_1422a56b0 {
struct Record_1422a56b0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void fl_utils_ByteArray_positionGet(const Record_1422a56b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a56b0

// @f4 0x1422a56b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::positionSet   as3_obj_utils_bytearray.cpp:272
namespace f4m_1422a56c0 {
struct Record_1422a56c0
{
    unsigned char unknown[0x44];
    unsigned value;
};

void fl_utils_ByteArray_positionSet(Record_1422a56c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a56c0

// @f4 0x1422a56c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readBoolean   as3_obj_utils_bytearray.cpp:328
namespace f4m_1422a56d0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readBoolean(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readBoolean" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readBoolean(bool& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index] != 0;
}

}
}
}
}
}
}   // namespace f4m_1422a56d0

// @f4 0x1422a56f0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readByte   as3_obj_utils_bytearray.cpp:337
namespace f4m_1422a5700 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readByte(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readByte(SInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = static_cast<signed char>(pData[index]);
}

}
}
}
}
}
}   // namespace f4m_1422a5700

// @f4 0x1422a5720
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readBytes   as3_obj_utils_bytearray.cpp:346
namespace f4m_1422a5730 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    ArrayDataType Data;
};

template <class T, int SID, class SizePolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > {
public:
    T* GetDataPtr() { return this->Data.Data; }
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Instances {
namespace fl {
class Object {
public:
    virtual ~Object();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};
} // namespace fl

namespace fl_utils {
class ByteArray : public fl::Object {
public:
    void readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length);

protected:
    void ThrowEOFError();

public:
    UInt32 GetBytesAvailable() const { return static_cast<UInt32>(Data.GetSize()) - Position; }

    void Resize(UInt32 len) {
        const UPInt size = Data.GetSize();
        if (len > size) {
            Data.Resize(len);
            memset(Data.GetDataPtr() + size, 0, len - size);
        }
        Length = len;
        if (Position > Length) {
            Position = Length;
        }
    }

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    UInt32 Position;
    UInt32 Length;
    ArrayLH_POD<UByte, 2, ArrayDefaultPolicy> Data;
};

// src: PC_PDB_2019 0x1422a5730
void ByteArray::readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length) {
    const UInt32 available = GetBytesAvailable();
    if (length == 0) {
        length = available;
    } else if (length > available) {
        return ThrowEOFError();
    }

    const UInt32 newLength = offset + length;
    if (newLength >= bytes->Data.GetSize()) {
        bytes->Resize(newLength);
    }

    if (Position + length > Data.GetSize()) {
        return ThrowEOFError();
    }

    memcpy(bytes->Data.GetDataPtr() + offset, Data.GetDataPtr() + Position, length);
    Position += length;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5730

// @f4 0x1422a57f0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readDouble   as3_obj_utils_bytearray.cpp:366
namespace f4m_1422a5800 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {
double SwapOrder(double value);
}
}

namespace GFx {
namespace AS3 {
class CheckResult {
    bool Result;

public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances {
namespace fl_utils {
class ByteArray {
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned GetFlags() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    unsigned& Position()
    {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x44);
    }

    const unsigned char* GetData() const
    {
        return *reinterpret_cast<unsigned char* const*>(reinterpret_cast<const char*>(this) + 0x50);
    }

    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    CheckResult ReadAtPosition(void* buffer, unsigned long width)
    {
        const unsigned position = Position();
        if (position + width > GetSize()) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, GetData() + position, width);
        return true;
    }

protected:
    void ThrowEOFError();

public:
    void readDouble(double& result);
};

// src: PC_PDB_2019 0x1422a5800
void ByteArray::readDouble(double& result)
{
    if (ReadAtPosition(&result, sizeof(result))) {
        const unsigned flags = GetFlags();
        Position() += sizeof(result);
        if ((flags & EndianMask) != LittleEndian)
            result = Alg::ByteUtil::SwapOrder(result);
    }
}
}
}
}
}
}
}   // namespace f4m_1422a5800

// @f4 0x1422a5ac0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readFloat   as3_obj_utils_bytearray.cpp:375
namespace f4m_1422a5ad0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

inline float SwapBytes(float number)
{
    union
    {
        float asFloat;
        UInt32 asBits;
    };
    asFloat = number;
    asBits = SwapBytes(asBits);
    return asFloat;
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readFloat(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readFloat" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readFloat(double& result)
{
    float number;
    if (ReadBytes(&number, sizeof(number)))
    {
        if (endian != Endian_Little)
            number = SwapBytes(number);
        result = number;
    }
}

}
}
}
}
}
}   // namespace f4m_1422a5ad0

// @f4 0x1422a5b40
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readInt   as3_obj_utils_bytearray.cpp:387
namespace f4m_1422a5b50 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readInt(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readInt" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readInt(SInt32& result)
{
    if (ReadBytes(&result, sizeof(result)) && endian != Endian_Little)
        result = SwapBytes(result);
}

}
}
}
}
}
}   // namespace f4m_1422a5b50

// @f4 0x1422a5e70
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readObject   as3_obj_utils_bytearray.cpp:452
namespace f4m_1422a5e80 {
extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowError(void*, void*);
extern "C" void GFx_ASStringNode_ReleaseNode(void*);

struct AS3VM_1422a5e80
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct ErrorObject
{
    uint8_t pad0[8];
    ASString First;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object
{
public:
    uint8_t pad0[0x28];
    void* m28;
};
}

namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void readObject(void* result);
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

// src: PC_PDB_2019 0x1422a5e80
void ByteArray::readObject(void* result)
{
    AS3VM_1422a5e80* vmHolder = (AS3VM_1422a5e80*)m28;
    void* vm = vmHolder->m80;
    ErrorObject error;
    void* err = VM_Error_ctor(&error, 0x3e9, vm);
    AS3_VM_ThrowError(vm, err);
    ASStringNode* node = error.First.pNode;
    if (--node->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

}
}
}
}
}
}   // namespace f4m_1422a5e80

// @f4 0x1422a5ec0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort   as3_obj_utils_bytearray.cpp:459
namespace f4m_1422a5ed0 {
namespace Scaleform
{
template <class T>
struct ArrayDefaultPolicy;

template <class T, int SID, class Policy>
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char objectState[0x38];
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    void readShort(long& result);

protected:
    void ThrowEOFError();

private:
    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    CheckResult Read(void* dest, unsigned long size)
    {
        if (Position + size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, size);
        Position += size;
        return true;
    }

    short ReadS16()
    {
        short value;
        if (Read(&value, sizeof(value)))
        {
            if (Endian != endianLittle)
            {
                unsigned short bits = static_cast<unsigned short>(value);
                value = static_cast<short>((bits << 8) | (bits >> 8));
            }
        }
        return value;
    }

    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a5ed0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort(long& result)
{
    result = ReadS16();
}
}   // namespace f4m_1422a5ed0

// @f4 0x1422a5f20
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUTF   as3_obj_utils_bytearray.cpp:489
namespace f4m_1422a5f30 {
// src: PC_PDB_2019 0x1422a5f30

namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
    void DoNotCheck() const {}
};

namespace Instances {
namespace fl {
class Object {
    char pad[0x40];
};
}

namespace fl_utils {

class ByteArray : public Instances::fl::Object {
public:
    enum EndianType {
        endianBig = 0,
        endianLittle = 1
    };

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    unsigned int Position;
    unsigned int Length;

    struct DataStorage {
        unsigned char* Data;
        size_t Size;
        size_t Policy;
        const unsigned char* GetDataPtr() const { return Data; }
        unsigned char* GetDataPtr() { return Data; }
        size_t GetSize() const { return Size; }
    } Data;

    EndianType GetEndian() const { return (EndianType)Endian; }
    static EndianType GetNativeEndian() { return endianLittle; }

    template <typename T>
    void AdjustByteOrder(T& v) const
    {
        if (GetEndian() != GetNativeEndian())
            v = (v >> 8) | (v << 8);
    }

protected:
    void ThrowEOFError();
    CheckResult ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long length);

    __forceinline CheckResult Read(void* dest, unsigned int buff_size)
    {
        if (Position + buff_size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }

        memcpy(dest, Data.GetDataPtr() + Position, buff_size);
        Position += buff_size;

        return true;
    }

    __forceinline unsigned short ReadU16()
    {
        unsigned short v;

        if (!Read(&v, sizeof(v)))
            return v;

        AdjustByteOrder(v);
        return v;
    }

public:
    void readUTF(Scaleform::GFx::ASString& result);
};

void ByteArray::readUTF(Scaleform::GFx::ASString& result)
{
    ReadUTFBytes(result, ReadU16()).DoNotCheck();
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5f30

// @f4 0x1422a5f90
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUTFBytes   as3_obj_utils_bytearray.cpp:495
namespace f4m_1422a5fa0 {
void fl_utils_ByteArray_ReadUTFBytes(void*, void*, void*, int);

void fl_utils_ByteArray_readUTFBytes(void* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    fl_utils_ByteArray_ReadUTFBytes(apArg1, &tmp, apArg2, apArg3);
}
}   // namespace f4m_1422a5fa0

// @f4 0x1422a5fb0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedByte   as3_obj_utils_bytearray.cpp:465
namespace f4m_1422a5fc0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readUnsignedByte(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readUnsignedByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readUnsignedByte(UInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index];
}

}
}
}
}
}
}   // namespace f4m_1422a5fc0

// @f4 0x1422a5fe0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedInt   as3_obj_utils_bytearray.cpp:474
namespace f4m_1422a5ff0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

class ByteArray {
public:
    void readUnsignedInt(unsigned long& result);

protected:
    void ThrowEOFError();

private:
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned char ObjectState[0x40];
    unsigned Flags;
    unsigned Position;
    void* BufferOwner;
    const unsigned char* Data;
    size_t Size;

    bool ReadAtPosition(void* buffer, unsigned width)
    {
        const unsigned position = Position;
        if (position + width > Size) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, Data + position, width);
        return true;
    }
};

// src: PC_PDB_2019 0x1422a5ff0
void ByteArray::readUnsignedInt(unsigned long& result)
{
    const unsigned width = sizeof(result);
    if (!ReadAtPosition(&result, width)) {
        return;
    }
    const unsigned flags = Flags;
    Position += width;
    if ((flags & EndianMask) != LittleEndian) {
        const unsigned long data = result;
        result = (((data & 0x00ff0000) | (data >> 16)) >> 8) |
                 (((data & 0x0000ff00) | (data << 16)) << 8);
    }
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5ff0

// @f4 0x1422a6040
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort   as3_obj_utils_bytearray.cpp:483
namespace f4m_1422a6050 {
namespace Scaleform
{
template <typename T>
struct ArrayDefaultPolicy
{
};

template <typename T, int SID = 2, typename Alloc = ArrayDefaultPolicy<T> >
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const
    {
        return Size;
    }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object() {}

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    enum EncodingType
    {
        encAMF0 = 0,
        encAMF3 = 3
    };

    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    void readUnsignedShort(unsigned long& result);

protected:
    void ThrowEOFError();

    CheckResult Read(void* dest, unsigned long buffSize)
    {
        if (Position + buffSize > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, buffSize);
        Position += buffSize;
        return true;
    }

    unsigned short ReadU16()
    {
        unsigned short v;
        if (Read(&v, sizeof(v)))
        {
            if (Endian != endianLittle)
                v = static_cast<unsigned short>((v << 8) | (v >> 8));
        }
        return v;
    }

private:
    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a6050
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort(unsigned long& result)
{
    result = ReadU16();
}
}   // namespace f4m_1422a6050

// @f4 0x1422a60a0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::repeatCountGet   as3_obj_utils_timer.cpp:89
namespace f4m_1422a60b0 {
struct Record_1422a60b0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_utils_Timer_repeatCountGet(const Record_1422a60b0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1422a60b0

// @f4 0x1422a60b0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::repeatCountSet   as3_obj_utils_timer.cpp:96
namespace f4m_1422a60c0 {
struct Record_1422a60c0
{
    unsigned char unknown[0x58];
    unsigned value;
};

void fl_utils_Timer_repeatCountSet(Record_1422a60c0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1422a60c0

// @f4 0x1422a60c0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::reset   as3_obj_utils_timer.cpp:113
namespace f4m_1422a60d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    uint8_t pad30[0x2c];
    int m5c; // +0x5c
    uint8_t pad60[0x8];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x2d0];
    Object5* m2d0; // +0x2d0
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void GFx_MovieImpl_ClearIntervalTimer(void*, int);
void Scaleform_RefCountImpl_Release(void*);

int fl_utils_Timer_reset(Object* apArg1)
{
    if (apArg1->m68 != 0)
    {
        unsigned char result = apArg1->m68->vf3();
        if (result != 0)
        {
            void* value2 = apArg1->m28->m80->m2d0->m10;
            int result2 = apArg1->m68->vf8();
            GFx_MovieImpl_ClearIntervalTimer(value2, result2);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    apArg1->m68 = 0;
    apArg1->m5c = 0;
    return 0;
}
}   // namespace f4m_1422a60d0

// @f4 0x1422a6130
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::runningGet   as3_obj_utils_timer.cpp:103
namespace f4m_1422a6140 {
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void fl_utils_Timer_runningGet(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m68 != 0)
    {
        if (apArg1->m68->vf3(apArg2) != 0)
        {
            apArg2->m0 = 1;
            return;
        }
    }
    apArg2->m0 = 0;
}
}   // namespace f4m_1422a6140

// @f4 0x1422a6310
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::start   as3_obj_utils_timer.cpp:120
namespace f4m_1422a6320 {
struct TypeE_1422a6320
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
    virtual void* unk50(uint32_t arg1, uint32_t arg2) = 0;
};

struct TypeC_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
};

struct TypeB_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    TypeE_1422a6320* unk30;           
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
    void* unka0;                      
    void* unka8;                      
    void* unkb0;                      
    void* unkb8;                      
    void* unkc0;                      
    void* unkc8;                      
    void* unkd0;                      
    void* unkd8;                      
    void* unke0;                      
    void* unke8;                      
    void* unkf0;                      
    void* unkf8;                      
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
    void* unk210;                     
    void* unk218;                     
    void* unk220;                     
    void* unk228;                     
    void* unk230;                     
    void* unk238;                     
    void* unk240;                     
    void* unk248;                     
    void* unk250;                     
    void* unk258;                     
    void* unk260;                     
    void* unk268;                     
    void* unk270;                     
    void* unk278;                     
    void* unk280;                     
    void* unk288;                     
    void* unk290;                     
    void* unk298;                     
    void* unk2a0;                     
    void* unk2a8;                     
    void* unk2b0;                     
    void* unk2b8;                     
    void* unk2c0;                     
    void* unk2c8;                     
    TypeC_1422a6320* unk2d0;          
};

struct TypeA_1422a6320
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
    TypeB_1422a6320* unk80;           
};

struct Child_1422a6320
{
    virtual void unk00() = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;

    void* field08;                    
    void* field10;                    
    void* field18;                    
    void* field20;                    
    void* field28;                    
    void* field30;                    
    void* field38;                    
    void* field40;                    
    void* field48;                    
    uint32_t unk50;                   
};

struct Object_1422a6320
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    TypeA_1422a6320* unk28;           
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    uint32_t unk58;                   
    uint32_t unk5c;                   
    double unk60;                     
    Child_1422a6320* unk68;           
};

void Scaleform_RefCountImpl_Release(Child_1422a6320* child);
Child_1422a6320* AS3_IntervalTimer_ctor(void* allocated, Object_1422a6320* object, int64_t converted, uint32_t flags, uint32_t extra);
void GFx_MovieImpl_AddIntervalTimer(void* first, void* second);

void fl_utils_Timer_start(Object_1422a6320* object)
{
    void* captured = object->unk28->unk80->unk2d0->unk10;

    if (object->unk68 != 0) {
        if (object->unk68->unk18())
            return;
        object->unk5c = object->unk68->unk50;
        if (object->unk68 != 0)
            Scaleform_RefCountImpl_Release(object->unk68);
        object->unk68 = 0;
    }

    void* allocated = object->unk28->unk80->unk30->unk50(0x70, 0);

    Child_1422a6320* replacement = 0;
    if (allocated != 0) {
        uint32_t extra = object->unk58;
        int64_t converted = (int64_t)object->unk60;
        uint32_t flags = object->unk5c;
        replacement = AS3_IntervalTimer_ctor(allocated, object, converted, flags, extra);
    }

    if (object->unk68 != 0)
        Scaleform_RefCountImpl_Release(object->unk68);
    object->unk68 = replacement;
    GFx_MovieImpl_AddIntervalTimer(captured, replacement);
    object->unk68->unk08(captured);
}
}   // namespace f4m_1422a6320

// @f4 0x1422a63f0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::stop   as3_obj_utils_timer.cpp:141
namespace f4m_1422a6400 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class MovieImpl;

namespace AS3 {
class Value;

class IntervalTimer
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object4
{
    uint8_t pad0[0x2d0];
    struct Object5
    {
        uint8_t pad0[0x10];
        MovieImpl* m10;
    }* m2d0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* pObject4;
};

namespace Instances {
namespace fl_utils {
class Timer
{
public:
    void stop(const Value& result);
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x38];
    IntervalTimer* pCoreTimer; // Ptr<IntervalTimer>
};
}
}
}
}
}

void GFx_MovieImpl_ClearIntervalTimer(Scaleform::GFx::MovieImpl*, int);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
// src: PC_PDB_2019 0x1422a6400
void Timer::stop(const Value& result)
{
    if (pCoreTimer != 0)
    {
        if (pCoreTimer->vf3() != 0)
        {
            MovieImpl* movie = m28->pObject4->m2d0->m10;
            GFx_MovieImpl_ClearIntervalTimer(movie, pCoreTimer->vf8());
        }
    }
    if (pCoreTimer != 0)
    {
        Scaleform_RefCountImpl_Release(pCoreTimer);
    }
    pCoreTimer = 0;
}
}
}
}
}
}
}   // namespace f4m_1422a6400

// @f4 0x1422a6530
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress   as3_obj_utils_bytearray.cpp:540
namespace f4m_1422a6540 {
struct internal_state;

// src: zlib stream interface
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflateInit(z_stream_s* stream, const char* version, int streamSize);
extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

namespace Scaleform
{
struct AllocInfo;

// src: MemoryHeapPT and MemoryHeapMH symbols, with inferred virtual slots
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void AssignToCurrentThread();
    virtual void UnknownHeapOperation7();
    virtual void UnknownHeapOperation8();
    virtual void UnknownHeapOperation9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void Free(void* memory);
    virtual void* Realloc(void* memory, size_t size);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 container type and inferred array layout
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat, class Policy>
struct ArrayLH_POD
{
    T* pData;
    size_t Size;
    Policy SizePolicy;
};

namespace GFx
{
// src: ASStringNode::ReleaseNode symbol and inferred reference count layout
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class Value;

// src: VM::Error constructor symbol and inferred message ownership
class VM
{
public:
    enum ErrorID
    {
        kCompressedDataError = 1509
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() throw() { Message->Release(); }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void AS3_VM_ThrowError(const Error& error) throw();
};

// src: Traits and Object symbols, with inferred offsets for VM and traits
class Traits
{
public:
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
    VM* pVM;
};

class Object
{
protected:
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
    uintptr_t unknown30;
    uintptr_t unknown38;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_utils
{
// src: PC_PDB_2019 ByteArray layout and Write symbol
class ByteArray : public fl::Object
{
public:
    void uncompress(Value& result, unsigned int argc, const Value* const argv);

protected:
    void Write(const void* data, unsigned long size);

private:
    enum EncodingType { EncodingNone };
    enum EndianType { BigEndian, LittleEndian };

    EncodingType Encoding : 3;
    EndianType Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
};
}
}
}
}
}

// src: PC_PDB_2019 0x1422a6540
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress(
    Value&, unsigned int, const Value* const)
{
    if (Length == 0)
        return;

    const size_t compressedSize = Length;
    unsigned char* compressed = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, compressedSize, 0));
    memcpy(compressed, Data.pData, compressedSize);

    Length = 0;
    if (Position > Length)
        Position = Length;

    z_stream_s zstream;
    memset(&zstream, 0, sizeof(zstream));
    inflateInit(&zstream, "1.2.7", sizeof(zstream));
    zstream.next_in = compressed;
    zstream.avail_in = static_cast<unsigned int>(compressedSize);

    const unsigned long bufferSize = 8192;
    unsigned char* buffer = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bufferSize, 0));
    int status;
    do
    {
        zstream.next_out = buffer;
        zstream.avail_out = bufferSize;
        status = inflate(&zstream, 0);
        Write(buffer, bufferSize - zstream.avail_out);
    } while (status == 0);

    Scaleform_Memory_pGlobalHeap->Free(buffer);
    Scaleform_Memory_pGlobalHeap->Free(compressed);
    Position = 0;
    if (status != 1)
    {
        VM& vm = *pTraits->pVM;
        vm.AS3_VM_ThrowError(VM::Error(VM::kCompressedDataError, vm));
    }
    inflateEnd(&zstream);
}
}   // namespace f4m_1422a6540

// @f4 0x1422a66b0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeBoolean   as3_obj_utils_bytearray.cpp:580
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66c0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void fl_utils_ByteArray_writeBoolean(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, bool value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66c0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a66c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeByte   as3_obj_utils_bytearray.cpp:588
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace f4m_1422a66d0 {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void fl_utils_ByteArray_writeByte(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, char value)
{
    self->WriteValue(value);
}
}   // namespace f4m_1422a66d0
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a6760
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeDouble   as3_obj_utils_bytearray.cpp:617
namespace f4m_1422a6770 {
struct Object_1422a6770
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint32_t unk40;                      
};

double Alg_ByteUtil_SwapOrder(double value);
void fl_utils_ByteArray_Write(Object_1422a6770* obj, double* value, uint32_t size);

void fl_utils_ByteArray_writeDouble(Object_1422a6770* obj, int kind, double value)
{
    if ((obj->unk40 & 0x18) != 8)
        value = Alg_ByteUtil_SwapOrder(value);
    fl_utils_ByteArray_Write(obj, &value, 8);
}
}   // namespace f4m_1422a6770

// @f4 0x1422a68e0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeFloat   as3_obj_utils_bytearray.cpp:626
namespace f4m_1422a68f0 {
// src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the four bytes of an unsigned 32-bit value reversed
            inline unsigned long SwapOrder(unsigned long v)
            {
                return (v >> 24) | ((v & 0x00FF0000) >> 8) | ((v & 0x0000FF00) << 8) | (v << 24);
            }

            // a float, reversed through its 32-bit pattern
            inline float SwapOrder(float p)
            {
                union
                {
                    float p;
                    unsigned long v;
                } u;
                u.p = p;
                u.v = SwapOrder(u.v);
                return u.p;
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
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

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeFloat)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeFloat(const Value& result, double value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeFloat(const Value& result, double value)
                    {
                        float v = static_cast<float>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace f4m_1422a68f0

// @f4 0x1422a69c0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeInt   as3_obj_utils_bytearray.cpp:636
namespace f4m_1422a69d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl { class Object { public: virtual ~Object(); char pad[0x38]; }; } }

namespace Instances { namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void writeInt(const Value& result, long value);

protected:
    void Write(const void* data, unsigned long size);

public:
    unsigned Encoding : 3;
    unsigned Endian : 2;
    unsigned long Position;
    unsigned long Length;
};

// src: PC_PDB_2019 0x1422a69d0
void ByteArray::writeInt(const Value& result, long value)
{
    if (Endian != 1)
        value = (long)((((value & 0xFF0000) | ((unsigned long)value >> 16)) >> 8) | (((value & 0xFF00) | ((unsigned long)value << 16)) << 8));
    Write(&value, 4);
}

} }
} } }
}   // namespace f4m_1422a69d0

// @f4 0x1422a6a20
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeMultiByte   as3_obj_utils_bytearray.cpp:645
namespace f4m_1422a6a30 {
extern const char* const fl_utils_ByteArray_UTF8_Names[];
extern const char* const fl_utils_ByteArray_UTF16_Names[];

namespace Scaleform {
class WStringBuffer {
public:
    WStringBuffer() : pData(0), Size(0), BufferSize(0), Flags(0) {}
    ~WStringBuffer() throw();
    void SetString(const char* pstr, size_t length) throw();
    wchar_t* pData;
    size_t Size;
    size_t BufferSize;
    size_t Flags;
};

namespace GFx {

class ASStringNode {
public:
    const char* pData;
    char pad[0x10];
    unsigned long RefCount;
    char pad2[4];
    unsigned long Size;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString {
public:
    ASStringNode* pNode;
};
class ASString : public ASConstString {
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
};

class VM {
public:
    enum ErrorID { eNotInitializedError = 0x5e4 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x40];
};
}
namespace fl_utils {

class ByteArray : public fl::Object {
public:
    void writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw();
protected:
    void Write(const void* pData, unsigned long size) throw();
public:
    char pad2[0x68 - 0x40];
};

}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6a30
void Instances::fl_utils::ByteArray::writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw()
{
    for (unsigned int i = 0; fl_utils_ByteArray_UTF8_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, fl_utils_ByteArray_UTF8_Names[i]) == 0) {
            ASStringNode* n = value.pNode;
            Write(n->pData, n->Size);
            return;
        }
    }
    for (unsigned int i = 0; fl_utils_ByteArray_UTF16_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, fl_utils_ByteArray_UTF16_Names[i]) == 0) {
            WStringBuffer wbuff;
            ASStringNode* n = value.pNode;
            wbuff.SetString(n->pData, n->Size);
            if (wbuff.Size <= 0xffffffffUL)
                Write(wbuff.pData, (unsigned long)wbuff.Size);
            return;
        }
    }
    VM* vm = *(VM**)(*(char**)((char*)this + 0x28) + 0x80);
    vm->ThrowUninitializedError(VM::Error(VM::eNotInitializedError, *vm));
}
}   // namespace f4m_1422a6a30

// @f4 0x1422a6c00
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeShort   as3_obj_utils_bytearray.cpp:691
namespace f4m_1422a6c10 {
// src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the two bytes of a signed 16-bit value exchanged
            inline short SwapOrder(short v)
            {
                return static_cast<short>((static_cast<unsigned short>(v) >> 8) | (v << 8));
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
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

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeShort)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeShort(const Value& result, long value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeShort(const Value& result, long value)
                    {
                        short v = static_cast<short>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace f4m_1422a6c10

// @f4 0x1422a6cb0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUTF   as3_obj_utils_bytearray.cpp:710
namespace f4m_1422a6cc0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
    char pad1c[4];
    unsigned int Size;       // 0x20
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eOutOfRangeError = 0x3e9 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Value
{
public:
    unsigned long Flags;
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances {

namespace fl_utils {

class ByteArray
{
public:
    void writeUTF(const Value& result, const ASString& value);
protected:
    void Write(const void* data, unsigned long size) throw();
public:

    void* vptr;
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
    unsigned long Encoding : 3;     // 0x40
    unsigned long Endian : 2;
};

// src: PC_PDB_2019 0x1422a6cc0
void ByteArray::writeUTF(const Value& result, const ASString& value)
{
    if (value.pNode->Size > 0xffff)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return;
    }
    unsigned short length = (unsigned short)value.pNode->Size;
    unsigned short swapped = length;
    if (Endian != 1)
        swapped = (unsigned short)((length << 8) | (length >> 8));
    Write(&swapped, 2);
    Write(value.pNode->pData, length);
}

}}
}}}
}   // namespace f4m_1422a6cc0

// @f4 0x1422a6e30
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUnsignedInt   as3_obj_utils_bytearray.cpp:701
namespace f4m_1422a6e40 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EncodingType { encodingDefault };
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint32_t SwapOrder(uint32_t v) { return (v >> 24) | ((v & 0x00ff0000) >> 8) | ((v & 0x0000ff00) << 8) | (v << 24); }
    void writeUnsignedInt(const Value& result, unsigned long value);
protected:
    void Write(const void* src, unsigned long size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
};
}}
}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a6e40
void ByteArray::writeUnsignedInt(const Scaleform::GFx::AS3::Value&, unsigned long value) {
    if (Endian != endianLittle)
        value = SwapOrder(value);
    Write(&value, 4);
}
}   // namespace f4m_1422a6e40

// @f4 0x142b21380
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b21390 {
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
}   // namespace f4m_142b21390

// @f4 0x142b213c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_utils::ByteArray,1,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:1239
namespace f4m_142b213d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_defaultObjectEncodingGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method()
{
    AS3_ThunkFunc0_Method_6 = &Handler::fl_utils_ByteArray_defaultObjectEncodingGet_2;
}
}   // namespace f4m_142b213d0

// @f4 0x142b213f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,1,Scaleform::GFx::ASString>::Method''   as3_obj_utils_bytearray.cpp:148
namespace f4m_142b21400 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_endianGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_2()
{
    AS3_ThunkFunc0_Method_7 = &Handler::fl_utils_ByteArray_endianGet;
}
}   // namespace f4m_142b21400

// @f4 0x142b21420
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,3,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:150
namespace f4m_142b21430 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_lengthGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_3()
{
    AS3_ThunkFunc0_Method_8 = &Handler::fl_utils_ByteArray_lengthGet_2;
}
}   // namespace f4m_142b21430

// @f4 0x142b21450
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,5,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:152
namespace f4m_142b21460 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_objectEncodingGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_9)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_4()
{
    AS3_ThunkFunc0_Method_9 = &Handler::fl_utils_ByteArray_objectEncodingGet;
}
}   // namespace f4m_142b21460

// @f4 0x142b21480
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,7,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:154
namespace f4m_142b21490 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_positionGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_10)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_5()
{
    AS3_ThunkFunc0_Method_10 = &Handler::fl_utils_ByteArray_positionGet_2;
}
}   // namespace f4m_142b21490

// @f4 0x142b214b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,9,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_bytearray.cpp:156
namespace f4m_142b214c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_clear();
};

extern void (Handler::*AS3_ThunkFunc0_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_6()
{
    AS3_ThunkFunc0_Method = &Handler::fl_utils_ByteArray_clear;
}
}   // namespace f4m_142b214c0

// @f4 0x142b214e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,0,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:147
namespace f4m_142b214f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_bytesAvailableGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_11)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_7()
{
    AS3_ThunkFunc0_Method_11 = &Handler::fl_utils_ByteArray_bytesAvailableGet;
}
}   // namespace f4m_142b214f0

// @f4 0x142b21510
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,16,double>::Method''   as3_obj_utils_bytearray.cpp:163
namespace f4m_142b21520 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readDouble();
};

extern void (Handler::*AS3_ThunkFunc0_Method_12)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_8()
{
    AS3_ThunkFunc0_Method_12 = &Handler::fl_utils_ByteArray_readDouble;
}
}   // namespace f4m_142b21520

// @f4 0x142b21540
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,17,double>::Method''   as3_obj_utils_bytearray.cpp:164
namespace f4m_142b21550 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readFloat();
};

extern void (Handler::*AS3_ThunkFunc0_Method_13)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_9()
{
    AS3_ThunkFunc0_Method_13 = &Handler::fl_utils_ByteArray_readFloat;
}
}   // namespace f4m_142b21550

// @f4 0x142b21570
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,18,long>::Method''   as3_obj_utils_bytearray.cpp:165
namespace f4m_142b21580 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readInt();
};

extern void (Handler::*AS3_ThunkFunc0_Method_14)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_10()
{
    AS3_ThunkFunc0_Method_14 = &Handler::fl_utils_ByteArray_readInt;
}
}   // namespace f4m_142b21580

// @f4 0x142b215a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,20,Scaleform::GFx::AS3::Value>::Method''   as3_obj_utils_bytearray.cpp:167
namespace f4m_142b215b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readObject();
};

extern void (Handler::*AS3_ThunkFunc0_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_11()
{
    AS3_ThunkFunc0_Method_2 = &Handler::fl_utils_ByteArray_readObject;
}
}   // namespace f4m_142b215b0

// @f4 0x142b215d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,21,long>::Method''   as3_obj_utils_bytearray.cpp:168
namespace f4m_142b215e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readShort();
};

extern void (Handler::*AS3_ThunkFunc0_Method_15)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_12()
{
    AS3_ThunkFunc0_Method_15 = &Handler::fl_utils_ByteArray_readShort;
}
}   // namespace f4m_142b215e0

// @f4 0x142b21600
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,22,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:169
namespace f4m_142b21610 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readUnsignedByte();
};

extern void (Handler::*AS3_ThunkFunc0_Method_16)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_13()
{
    AS3_ThunkFunc0_Method_16 = &Handler::fl_utils_ByteArray_readUnsignedByte;
}
}   // namespace f4m_142b21610

// @f4 0x142b21630
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,23,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:170
namespace f4m_142b21640 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readUnsignedInt();
};

extern void (Handler::*AS3_ThunkFunc0_Method_17)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_14()
{
    AS3_ThunkFunc0_Method_17 = &Handler::fl_utils_ByteArray_readUnsignedInt;
}
}   // namespace f4m_142b21640

// @f4 0x142b21660
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,24,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:171
namespace f4m_142b21670 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readUnsignedShort();
};

extern void (Handler::*AS3_ThunkFunc0_Method_18)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_15()
{
    AS3_ThunkFunc0_Method_18 = &Handler::fl_utils_ByteArray_readUnsignedShort;
}
}   // namespace f4m_142b21670

// @f4 0x142b21690
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,25,Scaleform::GFx::ASString>::Method''   as3_obj_utils_bytearray.cpp:172
namespace f4m_142b216a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readUTF();
};

extern void (Handler::*AS3_ThunkFunc0_Method_19)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_16()
{
    AS3_ThunkFunc0_Method_19 = &Handler::fl_utils_ByteArray_readUTF;
}
}   // namespace f4m_142b216a0

// @f4 0x142b216c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,27,Scaleform::GFx::ASString>::Method''   as3_obj_utils_bytearray.cpp:174
namespace f4m_142b216d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_toString();
};

extern void (Handler::*AS3_ThunkFunc0_Method_20)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_17()
{
    AS3_ThunkFunc0_Method_20 = &Handler::fl_utils_ByteArray_toString;
}
}   // namespace f4m_142b216d0

// @f4 0x142b216f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,11,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_bytearray.cpp:158
namespace f4m_142b21700 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_deflate();
};

extern void (Handler::*AS3_ThunkFunc0_Method_21)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_18()
{
    AS3_ThunkFunc0_Method_21 = &Handler::fl_utils_ByteArray_deflate;
}
}   // namespace f4m_142b21700

// @f4 0x142b21720
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,12,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_bytearray.cpp:159
namespace f4m_142b21730 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_inflate();
};

extern void (Handler::*AS3_ThunkFunc0_Method_22)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_19()
{
    AS3_ThunkFunc0_Method_22 = &Handler::fl_utils_ByteArray_inflate;
}
}   // namespace f4m_142b21730

// @f4 0x142b21750
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,13,bool>::Method''   as3_obj_utils_bytearray.cpp:160
namespace f4m_142b21760 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readBoolean();
};

extern void (Handler::*AS3_ThunkFunc0_Method_23)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_20()
{
    AS3_ThunkFunc0_Method_23 = &Handler::fl_utils_ByteArray_readBoolean;
}
}   // namespace f4m_142b21760

// @f4 0x142b21780
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,14,long>::Method''   as3_obj_utils_bytearray.cpp:161
namespace f4m_142b21790 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readByte();
};

extern void (Handler::*AS3_ThunkFunc0_Method_24)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_21()
{
    AS3_ThunkFunc0_Method_24 = &Handler::fl_utils_ByteArray_readByte;
}
}   // namespace f4m_142b21790

// @f4 0x142b217b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,1,double>::Method''   as3_obj_utils_timer.cpp:43
namespace f4m_142b217c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_delayGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_25)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_22()
{
    AS3_ThunkFunc0_Method_25 = &Handler::fl_utils_Timer_delayGet_2;
}
}   // namespace f4m_142b217c0

// @f4 0x142b217e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,3,long>::Method''   as3_obj_utils_timer.cpp:45
namespace f4m_142b217f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_repeatCountGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_26)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_23()
{
    AS3_ThunkFunc0_Method_26 = &Handler::fl_utils_Timer_repeatCountGet_2;
}
}   // namespace f4m_142b217f0

// @f4 0x142b21810
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,5,bool>::Method''   as3_obj_utils_timer.cpp:47
namespace f4m_142b21820 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_runningGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_27)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_24()
{
    AS3_ThunkFunc0_Method_27 = &Handler::fl_utils_Timer_runningGet;
}
}   // namespace f4m_142b21820

// @f4 0x142b21840
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,6,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_timer.cpp:48
namespace f4m_142b21850 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_reset();
};

extern void (Handler::*AS3_ThunkFunc0_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_25()
{
    AS3_ThunkFunc0_Method_3 = &Handler::fl_utils_Timer_reset;
}
}   // namespace f4m_142b21850

// @f4 0x142b21870
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,7,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_timer.cpp:49
namespace f4m_142b21880 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_start();
};

extern void (Handler::*AS3_ThunkFunc0_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_26()
{
    AS3_ThunkFunc0_Method_4 = &Handler::fl_utils_Timer_start;
}
}   // namespace f4m_142b21880

// @f4 0x142b218a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,8,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_utils_timer.cpp:50
namespace f4m_142b218b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_stop();
};

extern void (Handler::*AS3_ThunkFunc0_Method_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_27()
{
    AS3_ThunkFunc0_Method_5 = &Handler::fl_utils_Timer_stop;
}
}   // namespace f4m_142b218b0

// @f4 0x142b218d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_utils::Timer,0,long>::Method''   as3_obj_utils_timer.cpp:42
namespace f4m_142b218e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_Timer_currentCountGet_2();
};

extern void (Handler::*AS3_ThunkFunc0_Method_28)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_28()
{
    AS3_ThunkFunc0_Method_28 = &Handler::fl_utils_Timer_currentCountGet_2;
}
}   // namespace f4m_142b218e0

// @f4 0x142b21900
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_utils::ByteArray,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::   as3_obj_utils_bytearray.cpp:1240
namespace f4m_142b21910 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_readFile();
};

extern void (Handler::*AS3_ThunkFunc1_Method_15)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_29()
{
    AS3_ThunkFunc1_Method_15 = &Handler::fl_utils_ByteArray_readFile;
}
}   // namespace f4m_142b21910

// @f4 0x142b21930
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_utils::ByteArray,0,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:1238
namespace f4m_142b21940 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_defaultObjectEncodingSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_30()
{
    AS3_ThunkFunc1_Method_8 = &Handler::fl_utils_ByteArray_defaultObjectEncodingSet;
}
}   // namespace f4m_142b21940

// @f4 0x142b21960
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_utils_bytearray.cpp:149
namespace f4m_142b21970 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_endianSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_16)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_31()
{
    AS3_ThunkFunc1_Method_16 = &Handler::fl_utils_ByteArray_endianSet;
}
}   // namespace f4m_142b21970

// @f4 0x142b21990
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,4,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:151
namespace f4m_142b219a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_lengthSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_32()
{
    AS3_ThunkFunc1_Method = &Handler::fl_utils_ByteArray_lengthSet;
}
}   // namespace f4m_142b219a0

// @f4 0x142b219c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:153
namespace f4m_142b219d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_objectEncodingSet();
};

extern void (Handler::*AS3_ThunkFunc1_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_33()
{
    AS3_ThunkFunc1_Method_2 = &Handler::fl_utils_ByteArray_objectEncodingSet;
}
}   // namespace f4m_142b219d0

// @f4 0x142b219f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,8,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:155
namespace f4m_142b21a00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_utils_ByteArray_positionSet_2();
};

extern void (Handler::*AS3_ThunkFunc1_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_34()
{
    AS3_ThunkFunc1_Method_3 = &Handler::fl_utils_ByteArray_positionSet_2;
}
}   // namespace f4m_142b21a00

// @f4 0x142b21a20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,26,Scaleform::GFx::ASString,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:173
namespace f4m_142b21a30 {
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
    void fl_utils_ByteArray_readUTFBytes();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_17)();

// stores a pointer to member
void init_Method_35()
{
    AS3_ThunkFunc1_Method_17 = &PmfOwner::fl_utils_ByteArray_readUTFBytes;
}
}   // namespace f4m_142b21a30

// @f4 0x142b21a50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,29,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_utils_bytearray.cpp:176
namespace f4m_142b21a60 {
struct CallbackBaseFirst142b21a60 { int firstBase; };
struct CallbackBaseSecond142b21a60 { int secondBase; };
class CallbackOwner142b21a60 : public CallbackBaseFirst142b21a60, public CallbackBaseSecond142b21a60 {
public:
    void fl_utils_ByteArray_writeBoolean();
};
extern void (CallbackOwner142b21a60::*AS3_ThunkFunc1_Method_6)();

void init_Method_36()
{
    AS3_ThunkFunc1_Method_6 = &CallbackOwner142b21a60::fl_utils_ByteArray_writeBoolean;
}
}   // namespace f4m_142b21a60

// @f4 0x142b21a80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,30,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_utils_bytearray.cpp:177
namespace f4m_142b21a90 {
struct CallbackBaseFirst142b21a90 { int firstBase; };
struct CallbackBaseSecond142b21a90 { int secondBase; };
class CallbackOwner142b21a90 : public CallbackBaseFirst142b21a90, public CallbackBaseSecond142b21a90 {
public:
    void fl_utils_ByteArray_writeByte();
};
extern void (CallbackOwner142b21a90::*AS3_ThunkFunc1_Method_7)();

void init_Method_37()
{
    AS3_ThunkFunc1_Method_7 = &CallbackOwner142b21a90::fl_utils_ByteArray_writeByte;
}
}   // namespace f4m_142b21a90

// @f4 0x142b21ab0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,32,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_utils_bytearray.cpp:179
namespace f4m_142b21ac0 {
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
    void fl_utils_ByteArray_writeDouble();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_9)();

// stores a pointer to member
void init_Method_38()
{
    AS3_ThunkFunc1_Method_9 = &PmfOwner::fl_utils_ByteArray_writeDouble;
}
}   // namespace f4m_142b21ac0

// @f4 0x142b21ae0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,33,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_utils_bytearray.cpp:180
namespace f4m_142b21af0 {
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
    void fl_utils_ByteArray_writeFloat();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_10)();

// stores a pointer to member
void init_Method_39()
{
    AS3_ThunkFunc1_Method_10 = &PmfOwner::fl_utils_ByteArray_writeFloat;
}
}   // namespace f4m_142b21af0

// @f4 0x142b21b10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,34,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_utils_bytearray.cpp:181
namespace f4m_142b21b20 {
struct MovieTextField;
struct MovieValue;

typedef void (*SetTextColor)(MovieTextField*, MovieValue*, uint32_t);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct TextColorBinding
{
    SetTextColor setter;
    CallbackState state;
};

void fl_utils_ByteArray_writeInt(MovieTextField* field, MovieValue* receiver, uint32_t color);
extern TextColorBinding AS3_ThunkFunc1_Method_11;

void init_Method_40()
{
    TextColorBinding binding;
    binding.state.index = 0;
    binding.setter = fl_utils_ByteArray_writeInt;
    AS3_ThunkFunc1_Method_11 = binding;
}
}   // namespace f4m_142b21b20

// @f4 0x142b21b40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,36,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_bytearray.cpp:183
namespace f4m_142b21b50 {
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
    void fl_utils_ByteArray_writeObject();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_18)();

// stores a pointer to member
void init_Method_41()
{
    AS3_ThunkFunc1_Method_18 = &PmfOwner::fl_utils_ByteArray_writeObject;
}
}   // namespace f4m_142b21b50

// @f4 0x142b21b70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,37,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_utils_bytearray.cpp:184
namespace f4m_142b21b80 {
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
    void fl_utils_ByteArray_writeShort();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_12)();

// stores a pointer to member
void init_Method_42()
{
    AS3_ThunkFunc1_Method_12 = &PmfOwner::fl_utils_ByteArray_writeShort;
}
}   // namespace f4m_142b21b80

// @f4 0x142b21ba0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,38,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_utils_bytearray.cpp:185
namespace f4m_142b21bb0 {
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
    void fl_utils_ByteArray_writeUnsignedInt();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_13)();

// stores a pointer to member
void init_Method_43()
{
    AS3_ThunkFunc1_Method_13 = &PmfOwner::fl_utils_ByteArray_writeUnsignedInt;
}
}   // namespace f4m_142b21bb0

// @f4 0x142b21bd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,39,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_utils_bytearray.cpp:186
namespace f4m_142b21be0 {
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
    void fl_utils_ByteArray_writeUTF();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_19)();

// stores a pointer to member
void init_Method_44()
{
    AS3_ThunkFunc1_Method_19 = &PmfOwner::fl_utils_ByteArray_writeUTF;
}
}   // namespace f4m_142b21be0

// @f4 0x142b21c00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_bytearray.cpp:187
namespace f4m_142b21c10 {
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
    void fl_utils_ByteArray_writeUTFBytes();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_20)();

// stores a pointer to member
void init_Method_45()
{
    AS3_ThunkFunc1_Method_20 = &PmfOwner::fl_utils_ByteArray_writeUTFBytes;
}
}   // namespace f4m_142b21c10

// @f4 0x142b21c30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,41,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_utils_bytearray.cpp:188
namespace f4m_142b21c40 {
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
    void fl_utils_ByteArray_writeFile();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_21)();

// stores a pointer to member
void init_Method_46()
{
    AS3_ThunkFunc1_Method_21 = &PmfOwner::fl_utils_ByteArray_writeFile;
}
}   // namespace f4m_142b21c40

// @f4 0x142b21c60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,1,bool,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_proxy.cpp:48
namespace f4m_142b21c70 {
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
    void fl_utils_Proxy_flash_proxydeleteProperty();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_22)();

// stores a pointer to member
void init_Method_47()
{
    AS3_ThunkFunc1_Method_22 = &PmfOwner::fl_utils_Proxy_flash_proxydeleteProperty;
}
}   // namespace f4m_142b21c70

// @f4 0x142b21c90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,2,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_proxy.cpp:49
namespace f4m_142b21ca0 {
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
    void fl_utils_Proxy_flash_proxygetDescendants();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_23)();

// stores a pointer to member
void init_Method_48()
{
    AS3_ThunkFunc1_Method_23 = &PmfOwner::fl_utils_Proxy_flash_proxygetDescendants;
}
}   // namespace f4m_142b21ca0

// @f4 0x142b21cc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,3,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_proxy.cpp:50
namespace f4m_142b21cd0 {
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
    void fl_utils_Proxy_flash_proxygetProperty();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_24)();

// stores a pointer to member
void init_Method_49()
{
    AS3_ThunkFunc1_Method_24 = &PmfOwner::fl_utils_Proxy_flash_proxygetProperty;
}
}   // namespace f4m_142b21cd0

// @f4 0x142b21cf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,4,bool,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_proxy.cpp:51
namespace f4m_142b21d00 {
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
    void fl_utils_Proxy_flash_proxyhasProperty();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_25)();

// stores a pointer to member
void init_Method_50()
{
    AS3_ThunkFunc1_Method_25 = &PmfOwner::fl_utils_Proxy_flash_proxyhasProperty;
}
}   // namespace f4m_142b21d00

// @f4 0x142b21d20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,5,bool,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_utils_proxy.cpp:52
namespace f4m_142b21d30 {
struct CallbackBaseFirst142b21d30 { int firstBase; };
struct CallbackBaseSecond142b21d30 { int secondBase; };
class CallbackOwner142b21d30 : public CallbackBaseFirst142b21d30, public CallbackBaseSecond142b21d30 {
public:
    void fl_utils_Proxy_flash_proxyisAttribute();
};
extern void (CallbackOwner142b21d30::*AS3_ThunkFunc1_Method_26)();

void init_Method_51()
{
    AS3_ThunkFunc1_Method_26 = &CallbackOwner142b21d30::fl_utils_Proxy_flash_proxyisAttribute;
}
}   // namespace f4m_142b21d30

// @f4 0x142b21d50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,6,Scaleform::GFx::ASString,long>::Method''   as3_obj_utils_proxy.cpp:53
namespace f4m_142b21d60 {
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
    void fl_utils_Proxy_flash_proxynextName();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_27)();

// stores a pointer to member
void init_Method_52()
{
    AS3_ThunkFunc1_Method_27 = &PmfOwner::fl_utils_Proxy_flash_proxynextName;
}
}   // namespace f4m_142b21d60

// @f4 0x142b21d80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,7,long,long>::Method''   as3_obj_utils_proxy.cpp:54
namespace f4m_142b21d90 {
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
    void fl_utils_Proxy_flash_proxynextNameIndex();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_28)();

// stores a pointer to member
void init_Method_53()
{
    AS3_ThunkFunc1_Method_28 = &PmfOwner::fl_utils_Proxy_flash_proxynextNameIndex;
}
}   // namespace f4m_142b21d90

// @f4 0x142b21db0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,8,Scaleform::GFx::AS3::Value,long>::Method''   as3_obj_utils_proxy.cpp:55
namespace f4m_142b21dc0 {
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
    void fl_utils_Proxy_flash_proxynextValue();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_14)();

// stores a pointer to member
void init_Method_54()
{
    AS3_ThunkFunc1_Method_14 = &PmfOwner::fl_utils_Proxy_flash_proxynextValue;
}
}   // namespace f4m_142b21dc0

// @f4 0x142b21de0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Timer,2,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_utils_timer.cpp:44
namespace f4m_142b21df0 {
struct CallbackBaseFirst142b21df0 { int firstBase; };
struct CallbackBaseSecond142b21df0 { int secondBase; };
class CallbackOwner142b21df0 : public CallbackBaseFirst142b21df0, public CallbackBaseSecond142b21df0 {
public:
    void fl_utils_Timer_delaySet();
};
extern void (CallbackOwner142b21df0::*AS3_ThunkFunc1_Method_4)();

void init_Method_55()
{
    AS3_ThunkFunc1_Method_4 = &CallbackOwner142b21df0::fl_utils_Timer_delaySet;
}
}   // namespace f4m_142b21df0

// @f4 0x142b21e10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_utils::Timer,4,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_utils_timer.cpp:46
namespace f4m_142b21e20 {
struct CallbackBaseFirst142b21e20 { int firstBase; };
struct CallbackBaseSecond142b21e20 { int secondBase; };
class CallbackOwner142b21e20 : public CallbackBaseFirst142b21e20, public CallbackBaseSecond142b21e20 {
public:
    void fl_utils_Timer_repeatCountSet();
};
extern void (CallbackOwner142b21e20::*AS3_ThunkFunc1_Method_5)();

void init_Method_56()
{
    AS3_ThunkFunc1_Method_5 = &CallbackOwner142b21e20::fl_utils_Timer_repeatCountSet;
}
}   // namespace f4m_142b21e20

// @f4 0x142b21e40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_utils_bytearray.cpp:157
namespace f4m_142b21e50 {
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
    void fl_utils_ByteArray_compress();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method)();

// stores a pointer to member
void init_Method_57()
{
    AS3_ThunkFunc2_Method = &PmfOwner::fl_utils_ByteArray_compress;
}
}   // namespace f4m_142b21e50

// @f4 0x142b21e70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,19,Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::Method''   as3_obj_utils_bytearray.cpp:166
namespace f4m_142b21e80 {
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
    void fl_utils_ByteArray_readMultiByte();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_4)();

// stores a pointer to member
void init_Method_58()
{
    AS3_ThunkFunc2_Method_4 = &PmfOwner::fl_utils_ByteArray_readMultiByte;
}
}   // namespace f4m_142b21e80

// @f4 0x142b21ea0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,28,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_utils_bytearray.cpp:175
namespace f4m_142b21eb0 {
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
    void fl_utils_ByteArray_uncompress();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_3)();

// stores a pointer to member
void init_Method_59()
{
    AS3_ThunkFunc2_Method_3 = &PmfOwner::fl_utils_ByteArray_uncompress;
}
}   // namespace f4m_142b21eb0

// @f4 0x142b21ed0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,35,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASSt   as3_obj_utils_bytearray.cpp:182
namespace f4m_142b21ee0 {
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
    void fl_utils_ByteArray_writeMultiByte();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_5)();

// stores a pointer to member
void init_Method_60()
{
    AS3_ThunkFunc2_Method_5 = &PmfOwner::fl_utils_ByteArray_writeMultiByte;
}
}   // namespace f4m_142b21ee0

// @f4 0x142b21f00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Va   as3_obj_utils_proxy.cpp:56
namespace f4m_142b21f10 {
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
    void fl_utils_Proxy_flash_proxysetProperty();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_6)();

// stores a pointer to member
void init_Method_61()
{
    AS3_ThunkFunc2_Method_6 = &PmfOwner::fl_utils_Proxy_flash_proxysetProperty;
}
}   // namespace f4m_142b21f10

// @f4 0x142b21f30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::Proxy,0,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_utils_proxy.cpp:47
namespace f4m_142b21f40 {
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
    void fl_utils_Proxy_flash_proxycallProperty();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_2)();

// stores a pointer to member
void init_Method_62()
{
    AS3_ThunkFunc2_Method_2 = &PmfOwner::fl_utils_Proxy_flash_proxycallProperty;
}
}   // namespace f4m_142b21f40

// @f4 0x142b21f60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,31,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *   as3_obj_utils_bytearray.cpp:178
namespace f4m_142b21f70 {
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
    void fl_utils_ByteArray_writeBytes();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method)();

// stores a pointer to member
void init_Method_63()
{
    AS3_ThunkFunc3_Method = &PmfOwner::fl_utils_ByteArray_writeBytes;
}
}   // namespace f4m_142b21f70

// @f4 0x142b21f90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,15,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *   as3_obj_utils_bytearray.cpp:162
namespace f4m_142b21fa0 {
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
    void fl_utils_ByteArray_readBytes();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_2)();

// stores a pointer to member
void init_Method_64()
{
    AS3_ThunkFunc3_Method_2 = &PmfOwner::fl_utils_ByteArray_readBytes;
}
}   // namespace f4m_142b21fa0

// @f4 0x142b21fc0
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_utils::Proxy::ti''   as3_obj_utils_proxy.cpp:550
namespace f4m_142b21fd0 {
extern void* GFx_AS3_NS_flash_proxy;
extern void* DAT_14386f838;
extern void* DAT_14386f868;
extern void* DAT_14386f898;
extern void* DAT_14386f8c8;
extern void* DAT_14386f8f8;
extern void* DAT_14386f928;
extern void* DAT_14386f958;
extern void* DAT_14386f988;
extern void* DAT_14386f9b8;
extern void* DAT_14386f9e8;

void* init_ti()
{
    DAT_14386f838 = GFx_AS3_NS_flash_proxy;
    DAT_14386f868 = GFx_AS3_NS_flash_proxy;
    DAT_14386f898 = GFx_AS3_NS_flash_proxy;
    DAT_14386f8c8 = GFx_AS3_NS_flash_proxy;
    DAT_14386f8f8 = GFx_AS3_NS_flash_proxy;
    DAT_14386f928 = GFx_AS3_NS_flash_proxy;
    DAT_14386f958 = GFx_AS3_NS_flash_proxy;
    DAT_14386f988 = GFx_AS3_NS_flash_proxy;
    DAT_14386f9b8 = GFx_AS3_NS_flash_proxy;
    DAT_14386f9e8 = GFx_AS3_NS_flash_proxy;
    return GFx_AS3_NS_flash_proxy;
}
}   // namespace f4m_142b21fd0
