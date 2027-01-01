#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>

// @f4 0x1422aba90
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422abaa0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc1_Method)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422abaa0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_double, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method)(args.Result, args.a0);
}
}   // namespace f4m_1422abaa0

// @f4 0x1422abb00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422abb10 {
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
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_double : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc1_Method_2)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x1422abb10
template <>
void ThunkFunc1<Instances::fl_vec::Vector_double, 2, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_double* self = static_cast<Instances::fl_vec::Vector_double*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_2)(result, a0);
}
}   // namespace f4m_1422abb10

// @f4 0x1422abcb0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422abcc0 {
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
class CheckResult { public: bool Result; };
class Value {
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc1_Method_3)(const Value& result, unsigned long a0);   // Method
template <class R, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<const Value, unsigned long> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv) : vm(_vm), result(_result), a0(0) {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }
    VM& vm;          // 00
    Value& result;   // 08
    unsigned long a0;   // 10
};

// src: PC_PDB_2019 0x1422abcc0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_String, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_3)(args.result, args.a0);
}
}   // namespace f4m_1422abcc0

// @f4 0x1422abd20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422abd30 {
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
extern int32_t DAT_146581868;
extern void (*AS3_ThunkFunc1_Method_4)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_4(target + DAT_146581868, context, flag);
}
}   // namespace f4m_1422abd30

// @f4 0x1422abd80
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::MakeClassTraits   as3_obj_vec_vector_string.cpp:533
namespace f4m_1422abd90 {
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
extern const ClassInfo AS3_fl_vec_Vector_StringCI;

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
extern const void* const DAT_142ee5ef0[];
extern const void* const DAT_142ee5e70[];
extern const void* const DAT_142ee5f50[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_String : public Traits
{
public:
    Vector_String(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee5e70;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_String : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_String(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee5ef0;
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
class Vector_StringClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_StringClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5f50;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422abd90
Pickable<Traits> Vector_String::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_String), 0)) Vector_String(vm, AS3_fl_vec_Vector_StringCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_String), 0))
            InstanceTraits::fl_vec::Vector_String(vm, AS3_fl_vec_Vector_StringCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_StringClass), 0)) Vector_StringClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422abd90

// @f4 0x1422abfc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422abfd0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*AS3_ThunkFunc1_Method_5)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422abfd0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_object, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_5)(args.Result, args.a0);
}
}   // namespace f4m_1422abfd0

// @f4 0x1422ac030
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422ac040 {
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
extern int32_t DAT_1465812a8;
extern void (*AS3_ThunkFunc1_Method_6)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_2(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_6(target + DAT_1465812a8, context, flag);
}
}   // namespace f4m_1422ac040

// @f4 0x1422ac170
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::MakeClassTraits   as3_obj_vec_vector_object.cpp:567
namespace f4m_1422ac180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object4* vf10(int, int32_t);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[0x54];
    void* md0; // +0xd0
};

extern unsigned char AS3_fl_vec_Vector_objectCI[];
extern unsigned char DAT_142ee6140[];
void* fl_Object_ctor(Object4*, Object*, void*);

void* fl_vec_Vector_object_MakeClassTraits(Object3* apArg1, Object* apArg2)
{
    Object4* __restrict result = (Object4*)(apArg2->m30->vf10(0xd8, 0));
    if (result)
    {
        fl_Object_ctor(result, apArg2, AS3_fl_vec_Vector_objectCI);
        apArg1->m0 = result;
        result->m0 = DAT_142ee6140;
        result->md0 = 0;
        result->m78 = 0xb;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422ac180

// @f4 0x1422ac200
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::MakeClassTraits   as3_obj_vec_vector_double.cpp:533
namespace f4m_1422ac210 {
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
extern const ClassInfo AS3_fl_vec_Vector_doubleCI;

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
extern const void* const DAT_142ee5ca0[];
extern const void* const DAT_142ee5c20[];
extern const void* const DAT_142ee5d00[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_double : public Traits
{
public:
    Vector_double(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee5c20;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_double : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_double(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee5ca0;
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
class Vector_doubleClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_doubleClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5d00;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac210
Pickable<Traits> Vector_double::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_double), 0)) Vector_double(vm, AS3_fl_vec_Vector_doubleCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_double), 0))
            InstanceTraits::fl_vec::Vector_double(vm, AS3_fl_vec_Vector_doubleCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_doubleClass), 0)) Vector_doubleClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac210

// @f4 0x1422ac360
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::MakeClassTraits   as3_obj_vec_vector_uint.cpp:533
namespace f4m_1422ac370 {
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
extern const ClassInfo AS3_fl_vec_Vector_uintCI;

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
extern const void* const DAT_142ee5a30[];
extern const void* const DAT_142ee59b0[];
extern const void* const DAT_142ee5a90[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_uint : public Traits
{
public:
    Vector_uint(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee59b0;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_uint : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_uint(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee5a30;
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
class Vector_uintClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_uintClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5a90;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac370
Pickable<Traits> Vector_uint::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_uint), 0)) Vector_uint(vm, AS3_fl_vec_Vector_uintCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_uint), 0))
            InstanceTraits::fl_vec::Vector_uint(vm, AS3_fl_vec_Vector_uintCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_uintClass), 0)) Vector_uintClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac370

// @f4 0x1422ac450
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::MakeClassTraits   as3_obj_vec_vector.cpp:155
namespace f4m_1422ac460 {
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
extern const ClassInfo AS3_fl_vec_VectorCI;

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
extern const void* const DAT_142ee54d0[];
extern const void* const DAT_142ee5530[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector : public Traits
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

namespace fl_vec
{
class Vector;
}
}

namespace ClassTraits
{
namespace fl_vec
{
class Vector : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee54d0;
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
class VectorClass : public Class
{
public:
    __declspec(nothrow) explicit VectorClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5530;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac460
Pickable<Traits> Vector::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector), 0)) Vector(vm, AS3_fl_vec_VectorCI));
    InstanceTraits::fl_vec::Vector* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector), 0)) InstanceTraits::fl_vec::Vector;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_vec_VectorCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(VectorClass), 0)) VectorClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac460

// @f4 0x1422ac540
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422ac550 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    unsigned long Flags;        // 0x00
    void* Bonus;                // 0x08
    void* object;               // 0x10
    void* extra;                // 0x18
};

struct ThunkInfo { char pad[0x30]; };

class BaseA { public: virtual ~BaseA(); };
class BaseB { public: virtual ~BaseB(); };

namespace Instances { namespace fl_vec {
class Vector_int : public BaseA, public BaseB
{
public:
    void Dummy(const Value& result, unsigned long a0);
};
}}

extern void (Instances::fl_vec::Vector_int::*AS3_ThunkFunc1_Method_7)(const Value& result, unsigned long a0);

template <class T, unsigned long N, class R, class A0> struct ThunkFunc1;

template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& v, Value& r) : vm(v), result(r), a0(0) {}
    VM& vm;
    Value& result;
    A0 a0;
};

template <>
struct ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>
{
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ac550
void ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* self = (Instances::fl_vec::Vector_int*)obj.object;
    UnboxArgV1<unsigned long> args(vm, result);
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    if (!vm.HandleException)
        (self->*AS3_ThunkFunc1_Method_7)(args.result, args.a0);
}

}}}
}   // namespace f4m_1422ac550

// @f4 0x1422ac5b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422ac5c0 {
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
extern int32_t DAT_146581418;
extern void (*AS3_ThunkFunc1_Method_8)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_3(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_8(target + DAT_146581418, context, flag);
}
}   // namespace f4m_1422ac5c0

// @f4 0x1422ac610
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::MakeClassTraits   as3_obj_vec_vector_int.cpp:533
namespace f4m_1422ac620 {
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
extern const ClassInfo AS3_fl_vec_Vector_intCI;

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
extern const void* const DAT_142ee57c0[];
extern const void* const DAT_142ee5740[];
extern const void* const DAT_142ee5820[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_int : public Traits
{
public:
    Vector_int(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee5740;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_int : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_int(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee57c0;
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
class Vector_intClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_intClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5820;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac620
Pickable<Traits> Vector_int::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_int), 0)) Vector_int(vm, AS3_fl_vec_Vector_intCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_int), 0))
            InstanceTraits::fl_vec::Vector_int(vm, AS3_fl_vec_Vector_intCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_intClass), 0)) Vector_intClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac620

// @f4 0x1422ac850
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422ac860 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc1_Method_9)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422ac860
template <>
void ThunkFunc1<Instances::fl_vec::Vector_uint, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_9)(args.Result, args.a0);
}
}   // namespace f4m_1422ac860

// @f4 0x1422ac8c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422ac8d0 {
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
extern int32_t DAT_146581588;
extern void (*AS3_ThunkFunc1_Method_10)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_4(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_10(target + DAT_146581588, context, flag);
}
}   // namespace f4m_1422ac8d0

// @f4 0x1422ac9c0
// Scaleform::GFx::ASString::operator=<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >   gfx_asstring.h:883
namespace f4m_1422ac9d0 {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };
}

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

    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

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
        ASStringNode EmptyStringNode;
    };

    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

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

        // A null node assigns the empty string.
        // src: PC_PDB_2019 0x1422ac9d0
        template<class T>
        void operator=(const T& str)
        {
            if (str.GetPtr())
                AssignNode(str.GetPtr());
            else
                AssignNode(GetManager()->GetEmptyStringNode());
        }
    };
} }

namespace Scaleform { namespace GFx
{
    template void ASString::operator=(const Ptr<ASStringNode>& str);
} }
}   // namespace f4m_1422ac9d0

// @f4 0x1422aca00
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_value.h:655
namespace f4m_1422aca10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void AS3_Value_Assign(void*, void*);

void* AS3_Value_op_assign(void* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422aca10

// @f4 0x1422aca20
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_value.h:712
namespace f4m_1422aca30 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422aca30

// @f4 0x1422aca40
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_value.h:655
namespace f4m_1422aca50 {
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
}   // namespace f4m_1422aca50

// @f4 0x1422aca60
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_value.h:712
namespace f4m_1422aca70 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422aca70

// @f4 0x1422aca80
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_value.h:655
namespace f4m_1422aca90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void AS3_Value_Assign(void*, void*);

void* AS3_Value_op_assign_5(void* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422aca90

// @f4 0x1422acaa0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_value.h:712
namespace f4m_1422acab0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_6(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acab0

// @f4 0x1422acac0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_value.h:655
namespace f4m_1422acad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void AS3_Value_Assign(void*, void*);

void* AS3_Value_op_assign_7(void* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422acad0

// @f4 0x1422acae0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_value.h:712
namespace f4m_1422acaf0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_8(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acaf0

// @f4 0x1422acb00
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_value.h:655
namespace f4m_1422acb10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void AS3_Value_Assign(void*, void*);

void* AS3_Value_op_assign_9(void* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422acb10

// @f4 0x1422acb20
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_value.h:712
namespace f4m_1422acb30 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_10(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acb30

// @f4 0x1422ad510
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >   as3_marshalling.h:1201
namespace f4m_1422ad520 {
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
}   // namespace f4m_1422ad520

// @f4 0x1422ad560
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >   as3_marshalling.h:1201
namespace f4m_1422ad570 {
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
}   // namespace f4m_1422ad570

// @f4 0x1422ad5b0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int> >   as3_marshalling.h:1201
namespace f4m_1422ad5c0 {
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
}   // namespace f4m_1422ad5c0

// @f4 0x1422ad600
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> >   as3_marshalling.h:1201
namespace f4m_1422ad610 {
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
}   // namespace f4m_1422ad610

// @f4 0x1422ad690
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::DeleteMultipleAt<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:938
namespace f4m_1422ad6a0 {
namespace Scaleform {

template <class T> class Ptr
{
public:
    operator T*() const { return pObject; }
    T* pObject;
};

struct ArrayDefaultPolicy;
template <class T, int N> struct AllocatorDH;
template <class T, class A, class P> struct ArrayDataDH
{
    T* Data;                            // 0x00
    uint64_t Size;                      // 0x08
};

template <class D> class ArrayBase : public D
{
public:
    void RemoveMultipleAt(uint64_t pos, uint64_t count);
};

namespace GFx {

struct ASStringNode;

namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    void PushBack(ASStringNode* value);
};

}}}}

typedef Ptr<GFx::ASStringNode> StringPtr_1422ad6a0;
typedef ArrayBase<ArrayDataDH<StringPtr_1422ad6a0, AllocatorDH<StringPtr_1422ad6a0, 2>, ArrayDefaultPolicy> > ValueArray_1422ad6a0;

}

struct VectorBase_1422ad6a0
{
    void AS3_VectorBase_DeleteMultipleAt(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted);

    char pad00[0x18];
    Scaleform::ValueArray_1422ad6a0 ValueA;     // 0x18
};

// src: PC_PDB_2019 0x1422ad6a0
void VectorBase_1422ad6a0::AS3_VectorBase_DeleteMultipleAt(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (pos + i >= ValueA.Size)
            break;
        deleted.PushBack(ValueA.Data[pos + i]);
    }
    ValueA.RemoveMultipleAt(pos, count);
}
}   // namespace f4m_1422ad6a0

// @f4 0x1422ad710
// Scaleform::GFx::AS3::VectorBase<double>::DeleteMultipleAt<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:938
namespace f4m_1422ad720 {
struct MemHeapObj_SF;

struct MemHeap_SF {
    uint64_t vtbl_fn[12];
    void (*Free)(MemHeapObj_SF* self, void* ptr);
};

struct MemHeapObj_SF {
    MemHeap_SF* vtable;
};

extern "C" MemHeapObj_SF* Scaleform_Memory_pGlobalHeap;
extern "C" void* memmove_f(void* dst, const void* src, size_t n);
extern "C" void fl_vec_Vector_double_PushBack(void* vec, double val);

struct VectorBase_DM {
    uint64_t vtable;
    bool Fixed;
    void* pVM;
    double* Data;
    size_t Size;
    size_t Capacity;
};

extern "C" void AS3_VectorBase_DeleteMultipleAt_2(VectorBase_DM* self, size_t pos, size_t count, void* outVec)
{
    for (size_t i = 0; i < count; ++i) {
        if (pos + i >= self->Size) {
            break;
        }
        fl_vec_Vector_double_PushBack(outVec, self->Data[pos + i]);
    }
    if (self->Size == count) {
        if (self->Size != 0) {
            if ((self->Capacity & ~static_cast<size_t>(1)) > 0) {
                if (self->Data) {
                    Scaleform_Memory_pGlobalHeap->vtable->Free(Scaleform_Memory_pGlobalHeap, self->Data);
                    self->Data = nullptr;
                }
                self->Capacity = 0;
            }
        }
        self->Size = 0;
    } else {
        memmove_f(self->Data + pos, self->Data + pos + count, (self->Size - pos - count) * sizeof(double));
        self->Size -= count;
    }
}
}   // namespace f4m_1422ad720

// @f4 0x1422aee70
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,6,0,Scaleform::GFx::ASString const &>   as3_obj_vec_vector_string.cpp:39
namespace f4m_1422aee80 {
extern "C" char DAT_142c5aa80;

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder_1422aee80
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder_1422aee80
{
    void* result;
};

ResultHolder_1422aee80* AS3_Impl_GetMethodDefArg(ResultHolder_1422aee80* self, SourceHolder_1422aee80* source)
{
    void* provider = source->provider;
    void* result = GFx_ASStringManager_CreateConstStringNode(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422aee80

// @f4 0x1422aeeb0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,7,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_string.cpp:46
namespace f4m_1422aeec0 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aeec0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422aeec0

// @f4 0x1422aef10
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422aef20 {
// src: PC_PDB_2019 0x1422aef20

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class StringManager;

// The three machine words a Value carries behind its type word.
union ValueUnion
{
    uint64_t mWord[3];
};

class Value
{
public:
    Value() : mType(0) {}

    Value(const Value& v) : mType(v.mType), mValue(v.mValue)
    {
        v.AddRef();
    }

    static const Value& GetUndefined();

    static const unsigned int kTypeMask = 0x1f;
    static const unsigned int kManagedFlag = 9;

    void AddRef() const
    {
        if ((int)(mType & kTypeMask) > (int)kManagedFlag)
        {
            if ((unsigned char)(mType >> kManagedFlag) & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    unsigned int mType;     // 0x00
    ValueUnion mValue;      // 0x08
};

namespace Instances
{
namespace fl_vec
{
class Vector_String;
}
}

namespace Impl
{

template <class T, int N, int M, class A>
Value GetMethodDefArg(StringManager&)
{
    return Value::GetUndefined();
}

template Value GetMethodDefArg<Instances::fl_vec::Vector_String, 6, 10, const Value&>(StringManager&);

}
}
}
}
}   // namespace f4m_1422aef20

// @f4 0x1422aef70
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,8,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_string.cpp:53
namespace f4m_1422aef80 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aef80
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422aef80

// @f4 0x1422aefd0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,8,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422aefe0 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aefe0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422aefe0

// @f4 0x1422af030
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,9,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_string.cpp:60
namespace f4m_1422af040 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af040
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af040

// @f4 0x1422af090
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af0a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af0a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af0a0

// @f4 0x1422af0f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af100 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af100
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af100

// @f4 0x1422af1b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,11,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_string.cpp:67
namespace f4m_1422af1c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af1c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af1c0

// @f4 0x1422af210
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,11,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af220 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af220
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af220

// @f4 0x1422af270
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_string.cpp:74
namespace f4m_1422af280 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af280
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af280

// @f4 0x1422af2d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af2e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af2e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af2e0

// @f4 0x1422af350
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,6,0,Scaleform::GFx::ASString const &>   as3_obj_vec_vector_double.cpp:39
namespace f4m_1422af360 {
extern "C" char DAT_142c5aa80;

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder
{
    void* result;
};

ResultHolder* AS3_Impl_GetMethodDefArg_2(ResultHolder* self, SourceHolder* source)
{
    void* provider = source->provider;
    void* result = GFx_ASStringManager_CreateConstStringNode(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422af360

// @f4 0x1422af390
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,7,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_double.cpp:46
namespace f4m_1422af3a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af3a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af3a0

// @f4 0x1422af3f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af400 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af400
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af400

// @f4 0x1422af450
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,8,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_double.cpp:53
namespace f4m_1422af460 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af460
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af460

// @f4 0x1422af4b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,8,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af4c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af4c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af4c0

// @f4 0x1422af510
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,9,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_double.cpp:60
namespace f4m_1422af520 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af520
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af520

// @f4 0x1422af570
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af580 {
// src: PC_PDB_2019 0x1422af580

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetUndefined();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_double
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 10, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} } } }
}   // namespace f4m_1422af580

// @f4 0x1422af5d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af5e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af5e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af5e0

// @f4 0x1422af670
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,11,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_double.cpp:67
namespace f4m_1422af680 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af680
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af680

// @f4 0x1422af6d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,11,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af6e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af6e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af6e0

// @f4 0x1422af730
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_double.cpp:74
namespace f4m_1422af740 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af740
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af740

// @f4 0x1422af790
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af7a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af7a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422af7a0

// @f4 0x1422af810
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,6,0,Scaleform::GFx::ASString const &>   as3_obj_vec_vector_int.cpp:39
namespace f4m_1422af820 {
extern "C" char DAT_142c5aa80;

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder_1422af820
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder_1422af820
{
    void* result;
};

ResultHolder_1422af820* AS3_Impl_GetMethodDefArg_3(ResultHolder_1422af820* self, SourceHolder_1422af820* source)
{
    void* provider = source->provider;
    void* result = GFx_ASStringManager_CreateConstStringNode(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422af820

// @f4 0x1422af850
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,7,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_int.cpp:46
namespace f4m_1422af860 {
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
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af860
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace f4m_1422af860

// @f4 0x1422af8b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af8c0 {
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
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af8c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_1422af8c0

// @f4 0x1422af910
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,8,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_int.cpp:53
namespace f4m_1422af920 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422af920
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af920

// @f4 0x1422af970
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,8,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422af980 {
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
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af980
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_1422af980

// @f4 0x1422af9d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,9,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_int.cpp:60
namespace f4m_1422af9e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422af9e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422af9e0

// @f4 0x1422afa30
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afa40 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afa40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afa40

// @f4 0x1422afa90
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afaa0 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afaa0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afaa0

// @f4 0x1422afb30
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,11,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_int.cpp:67
namespace f4m_1422afb40 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afb40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422afb40

// @f4 0x1422afb90
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,11,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afba0 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afba0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afba0

// @f4 0x1422afbf0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_int.cpp:74
namespace f4m_1422afc00 {
// src: PC_PDB_2019 0x1422afc00

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetNull();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_int
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} } } }
}   // namespace f4m_1422afc00

// @f4 0x1422afc50
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afc60 {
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

namespace Instances { namespace fl_vec { 
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afc60
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afc60

// @f4 0x1422afcd0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,6,0,Scaleform::GFx::ASString const &>   as3_obj_vec_vector_object.cpp:40
namespace f4m_1422afce0 {
extern "C" char DAT_142c5aa80;

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder_1422afce0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder_1422afce0
{
    void* result;
};

ResultHolder_1422afce0* AS3_Impl_GetMethodDefArg_4(ResultHolder_1422afce0* self, SourceHolder_1422afce0* source)
{
    void* provider = source->provider;
    void* result = GFx_ASStringManager_CreateConstStringNode(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422afce0

// @f4 0x1422afd10
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,7,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_object.cpp:47
namespace f4m_1422afd20 {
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
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422afd20
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace f4m_1422afd20

// @f4 0x1422afd70
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afd80 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afd80
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afd80

// @f4 0x1422afdd0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,8,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_object.cpp:54
namespace f4m_1422afde0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afde0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422afde0

// @f4 0x1422afe30
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,8,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422afe40 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afe40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422afe40

// @f4 0x1422afe90
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,9,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_object.cpp:61
namespace f4m_1422afea0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afea0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422afea0

// @f4 0x1422afef0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422aff00 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422aff00
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422aff00

// @f4 0x1422aff50
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422aff60 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422aff60
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422aff60

// @f4 0x1422affc0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,21,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422affd0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422affd0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 21, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422affd0

// @f4 0x1422b0030
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,22,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b0040 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0040
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 22, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0040

// @f4 0x1422b0090
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,11,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_object.cpp:68
namespace f4m_1422b00a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b00a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b00a0

// @f4 0x1422b00f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,11,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b0100 {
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

namespace Instances { namespace fl_vec { 
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0100
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0100

// @f4 0x1422b0150
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_object.cpp:75
namespace f4m_1422b0160 {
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
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b0160
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace f4m_1422b0160

// @f4 0x1422b01b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b01c0 {
// src: PC_PDB_2019 0x1422b01c0

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetUndefined();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_object
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} } } }
}   // namespace f4m_1422b01c0

// @f4 0x1422b0230
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,6,0,Scaleform::GFx::ASString const &>   as3_obj_vec_vector_uint.cpp:39
namespace f4m_1422b0240 {
extern "C" char DAT_142c5aa80;

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;                  
};

struct ResultHolder
{
    void* result;
};

ResultHolder* AS3_Impl_GetMethodDefArg_5(ResultHolder* self, SourceHolder* source)
{
    void* provider = source->provider;
    void* result = GFx_ASStringManager_CreateConstStringNode(provider, &DAT_142c5aa80, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace f4m_1422b0240

// @f4 0x1422b0270
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,7,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_uint.cpp:46
namespace f4m_1422b0280 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0280
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0280

// @f4 0x1422b02d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b02e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b02e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b02e0

// @f4 0x1422b0330
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,8,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_uint.cpp:53
namespace f4m_1422b0340 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_vec {
class Vector_uint;
}
}

class StringManager;

class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V0;
    uint64_t V1;

    static const Value& GetNull();

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V0(other.V0)
        , V1(other.V1)
    {
        other.AddRef();
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    void AddRef() const {
        if ((int32_t)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }
};

namespace Impl {

template <typename T, int N, int M, typename A>
Value GetMethodDefArg(StringManager&);

// src: PC_PDB_2019 0x1422b0340
template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b0340

// @f4 0x1422b0390
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,8,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b03a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b03a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b03a0

// @f4 0x1422b03f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,9,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_uint.cpp:60
namespace f4m_1422b0400 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0400
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0400

// @f4 0x1422b0450
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b0460 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0460
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0460

// @f4 0x1422b04b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b04c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b04c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b04c0

// @f4 0x1422b0550
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,11,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_uint.cpp:67
namespace f4m_1422b0560 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0560
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0560

// @f4 0x1422b05b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,11,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b05c0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b05c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b05c0

// @f4 0x1422b0610
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_vec_vector_uint.cpp:74
namespace f4m_1422b0620 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0620
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1422b0620

// @f4 0x1422b0670
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1422b0680 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0680
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422b0680

// @f4 0x1422b1e60
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_value.h:675
namespace f4m_1422b1e70 {
// src: PC_PDB_2019 0x1422b1e70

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
namespace fl_vec
{

class Vector_int : public Object
{
};

}  // namespace fl_vec
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>);
}   // namespace f4m_1422b1e70

// @f4 0x1422b1e70
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_value.h:675
namespace f4m_1422b1e80 {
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
namespace fl_vec
{
class Vector_double : public Object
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

// src: PC_PDB_2019 0x1422b1e80
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_vec::Vector_double>(Pickable<Instances::fl_vec::Vector_double>);

}
}
}
}   // namespace f4m_1422b1e80

// @f4 0x1422b1e80
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_value.h:675
namespace f4m_1422b1e90 {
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
    namespace fl_vec
    {
        class Vector_uint : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1422b1e90
template void Value::Pick<Instances::fl_vec::Vector_uint>(Pickable<Instances::fl_vec::Vector_uint> p);
}
}
}
}   // namespace f4m_1422b1e90

// @f4 0x1422b1e90
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_value.h:675
namespace f4m_1422b1ea0 {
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

// src: PC_PDB_2019 0x1422b1ea0
void AS3_Value_Pick_2(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_1422b1ea0

// @f4 0x1422b1ea0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_value.h:675
namespace f4m_1422b1eb0 {
// src: PC_PDB_2019 0x1422b1eb0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

template <typename T>
class Pickable
{
public:
    operator Object*() const
    {
        return m_object;
    }

private:
    Object* m_object;
};

class Value
{
public:
    void Pick(Object* obj);
};
}
}
}

void AS3_Value_Pick_3(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable<unsigned int> v)
{
    self->Pick(v);
}
}   // namespace f4m_1422b1eb0

// @f4 0x1422b1fd0
// Scaleform::GFx::AS3::VectorBase<double>::Pop<double>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1fe0 {
struct Object_1422b21b0;
struct PtrArray_1422bb0b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct RefNode_1422b1fe0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t refCount;              
};

struct Scratch_1422b1fe0 {
    uint64_t unk00;                 
    RefNode_1422b1fe0* node;        
};

struct Source_1422b1fe0 {
    uint64_t unk00;                 
    uint8_t pending;                
    uint8_t unk09[7];               
    void* task;                     
    double* values;                 
    uint64_t count;                 
};
Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0*,uint32_t,uint8_t*);
void AS3_VM_ThrowRangeError(uint8_t*,Object_1422b21b0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
void Scaleform_ArrayDataDH_Resize(PtrArray_1422bb0b0*,uint64_t);

void AS3_VectorBase_Pop(Source_1422b1fe0* source, double* out)
{
    if (source->pending)
    {
        void* task = source->task;
        Scratch_1422b1fe0 scratch;
        void* result = VM_Error_ctor((Variant_1422b21b0*)&scratch, 0x466, (uint8_t*)task);
        AS3_VM_ThrowRangeError((uint8_t*)task, (Object_1422b21b0*)result);
        RefNode_1422b1fe0* node = scratch.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)node);
    }

    if (!source->pending)
    {
        if ((uint32_t)source->count <= 0)
            return;
        uint64_t count = source->count;
        double last = source->values[count - 1];
        Scaleform_ArrayDataDH_Resize((PtrArray_1422bb0b0*)&source->values, count - 1);
        *out = last;
    }
}
}   // namespace f4m_1422b1fe0

// @f4 0x1422b21a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Pop<Scaleform::GFx::AS3::Value>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b21b0 {
struct RefCounted_1422b9bd0;

struct Variant_1422b21b0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};

struct Owner_1422b21b0
{
    uint8_t unk00[8];    
    uint8_t flag;        
    uint8_t unk09[7];    
    uint8_t* resource;   
    uint8_t unk18[8];    
    uint32_t count;      
};

struct Object_1422b21b0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0* out, uint32_t id, uint8_t* resource);
void AS3_VM_ThrowRangeError(uint8_t* resource, Object_1422b21b0* buffer);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
Variant_1422b21b0* Scaleform_ArrayBase_Pop(uint8_t* array, Variant_1422b21b0* out);
void AS3_Value_Assign_2(void* target, Variant_1422b21b0* variant);
void AS3_Value_ReleaseWeakRef(Variant_1422b21b0* variant);
void AS3_Value_ReleaseInternal(Variant_1422b21b0* variant);

inline void Variant_1422b21b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void AS3_VectorBase_Pop_2(Owner_1422b21b0* owner, void* target)
{
    Variant_1422b21b0 variant;

    if (owner->flag != 0) {
        uint8_t* resource = owner->resource;
        Object_1422b21b0* buffer = VM_Error_ctor(&variant, 0x466, resource);
        AS3_VM_ThrowRangeError(resource, buffer);
        Object_1422b21b0* held = (Object_1422b21b0*)variant.value;
        if (--held->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)held);
    }

    if (owner->flag == 0 && owner->count > 0) {
        Variant_1422b21b0* result = Scaleform_ArrayBase_Pop(owner->unk18, &variant);
        AS3_Value_Assign_2(target, result);
        variant.Release();
    }
}
}   // namespace f4m_1422b21b0

// @f4 0x1422b2250
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<long const *,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::VectorBase<long>::CompareValuePtr>   sf_alg.h:408
namespace f4m_1422b2260 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2260
void Scaleform_Alg_QuickSortSafe(SortArray& array, SortRange range)
{
    Scaleform_Alg_QuickSortSlicedSafe(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b2260

// @f4 0x1422b2280
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<unsigned long const *,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::VectorBase<unsigned long>::CompareValuePtr>   sf_alg.h:408
namespace f4m_1422b2290 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe_2(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2290
void Scaleform_Alg_QuickSortSafe(SortArray& array, SortRange range)
{
    Scaleform_Alg_QuickSortSlicedSafe_2(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b2290

// @f4 0x1422b22b0
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<double const *,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::VectorBase<double>::CompareValuePtr>   sf_alg.h:408
namespace f4m_1422b22c0 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe_3(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b22c0
void Scaleform_Alg_QuickSortSafe_2(SortArray& array, SortRange range)
{
    Scaleform_Alg_QuickSortSlicedSafe_3(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b22c0

// @f4 0x1422b22e0
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::AS   sf_alg.h:408
namespace f4m_1422b22f0 {
// src: PC_PDB_2019 0x1422b22f0

struct CompareValuePtr
{
    void* Vm;
    void* Func;
};

struct ArrayDH
{
    void* data;
    __int64 last;
};

bool Scaleform_Alg_QuickSortSlicedSafe_4(ArrayDH& arr, __int64 first, __int64 last, CompareValuePtr less);

bool Scaleform_Alg_QuickSortSafe_3(ArrayDH& arr, CompareValuePtr less)
{
    return Scaleform_Alg_QuickSortSlicedSafe_4(arr, 0, arr.last, less);
}
}   // namespace f4m_1422b22f0

// @f4 0x1422b2310
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<Scaleform::GFx::AS3::Value const *,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::CompareValuePtr>   sf_alg.h:408
namespace f4m_1422b2320 {
// src: PC_PDB_2019 0x1422b2320

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value {};
struct VM {};

struct VectorBase {
    struct CompareValuePtr {
        VM& Vm;
        const Value& Func;
    };
};

} // namespace AS3

template <class T, int S, class P>
struct ArrayDH {
    void* data;
    size_t last;
};

} // namespace GFx

namespace Alg {

} // namespace Alg
} // namespace Scaleform

// Sorts the whole array with the given comparison object.
bool Scaleform_Alg_QuickSortSlicedSafe_5(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   size_t first, size_t last,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less);

bool Scaleform_Alg_QuickSortSafe_4(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less)
{
    return Scaleform_Alg_QuickSortSlicedSafe_5(arr, 0, arr.last, less);
}
}   // namespace f4m_1422b2320

// @f4 0x1422b2340
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<Scaleform::Pair<double,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::Impl::CompareAsNumberInd>   sf_alg.h:408
namespace f4m_1422b2350 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Alg_QuickSortSlicedSafe_6(Object*, int, void*, int);

void Scaleform_Alg_QuickSortSafe_5(Object* apArg1, unsigned char apArg2, Tag)
{
    Scaleform_Alg_QuickSortSlicedSafe_6(apArg1, 0, apArg1->m8, apArg2);
}
}   // namespace f4m_1422b2350

// @f4 0x1422b2360
// Scaleform::Alg::QuickSortSafe<Scaleform::ArrayDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::Impl::CompareAsStringInd>   sf_alg.h:408
namespace f4m_1422b2370 {
struct StackObj30
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Alg_QuickSortSlicedSafe_7(Object2*, int, void*, void*);

void Scaleform_Alg_QuickSortSafe_6(Object2* apArg1, Object* apArg2)
{
    StackObj30 tmp;
    void* value = apArg1->m8;
    tmp.m0 = apArg2->m0;
    tmp.m2 = apArg2->m2;
    Scaleform_Alg_QuickSortSlicedSafe_7(apArg1, 0, value, &tmp);
}
}   // namespace f4m_1422b2370

// @f4 0x1422b3cb0
// Scaleform::GFx::AS3::VectorBase<long>::Shift<long>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3cc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

template void VectorBase<long>::Shift<long>(long& result);

} } }
}   // namespace f4m_1422b3cc0

// @f4 0x1422b3d30
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Shift<unsigned long>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3d40 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3d40
template void VectorBase<unsigned long>::Shift<unsigned long>(unsigned long& result);

} } }
}   // namespace f4m_1422b3d40

// @f4 0x1422b3db0
// Scaleform::GFx::AS3::VectorBase<double>::Shift<double>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3dc0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3dc0
template void VectorBase<double>::Shift<double>(double& result);

} } }
}   // namespace f4m_1422b3dc0

// @f4 0x1422b3e30
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Shift<Scaleform::GFx::ASString>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3e40 {
struct Object_1422b21b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct Counted_1422b3e40 {
    uint64_t unk00;                       
    uint8_t* data;                        
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Object_1422b3e40 {
    uint64_t unk00;                       
    uint8_t flag;                         
    uint8_t unk09[7];                     
    void* unk10;                          
    Counted_1422b3e40** countedPtr;       
    uint64_t unk20;                       
};

struct Local_1422b3e40 {
    uint64_t unk00;                       
    Counted_1422b3e40* counted;           
};
Object_1422b21b0* VM_Error_ctor(Variant_1422b21b0*,uint32_t,uint8_t*);
void AS3_VM_ThrowRangeError(uint8_t*,Object_1422b21b0*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
void Scaleform_ArrayBase_RemoveAt(Counted_1422b3e40*** owner, uint32_t value);

void AS3_VectorBase_Shift(Object_1422b3e40* object, Counted_1422b3e40** holder)
{
    if (object->flag) {
        void* obj = object->unk10;
        Local_1422b3e40 local;
        void* result = VM_Error_ctor((Variant_1422b21b0*)&local, 0x466, (uint8_t*)obj);
        AS3_VM_ThrowRangeError((uint8_t*)obj, (Object_1422b21b0*)result);
        Counted_1422b3e40* counted = local.counted;
        if (--counted->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)counted);
    }

    if (!object->flag && object->unk20 != 0) {
        Counted_1422b3e40* replacement = *object->countedPtr;
        if (replacement == 0)
            replacement = reinterpret_cast<Counted_1422b3e40*>((*holder)->data + 0x68);
        ++replacement->refCount;
        Counted_1422b3e40* previous = *holder;
        if (--previous->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)previous);
        *holder = replacement;
        Scaleform_ArrayBase_RemoveAt(&object->countedPtr, 0);
    }
}
}   // namespace f4m_1422b3e40

// @f4 0x1422b3f50
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:798
namespace f4m_1422b3f60 {
extern void* DAT_142ee5dd0[];
extern void* DAT_142ee5648[];

namespace Scaleform {
namespace GFx { struct ASStringNode; }
template <class T> class Ptr { public: T* pObject; };
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_String : public fl::Object {
public:
    __forceinline Vector_String(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5dd0;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5648;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(GFx::ASStringNode* v) throw();
    VectorBase<Ptr<GFx::ASStringNode> > V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void AS3_Value_Pick(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b3f60
void VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Slice<Instances::fl_vec::Vector_String>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_String& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_String* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_String(*traits);
    else
        vec = 0;
    AS3_Value_Pick(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i].pObject);
}
}   // namespace f4m_1422b3f60

// @f4 0x1422b40d0
// Scaleform::GFx::AS3::VectorBase<double>::Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:798
namespace f4m_1422b40e0 {
extern void* DAT_142ee5b80[];
extern void* DAT_142ee5b58[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_double : public fl::Object {
public:
    __forceinline Vector_double(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5b80;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5b58;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(double v) throw();
    VectorBase<double> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void AS3_Value_Pick(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b40e0
void VectorBase<double>::Slice<Instances::fl_vec::Vector_double>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_double& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_double* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_double(*traits);
    else
        vec = 0;
    AS3_Value_Pick(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b40e0

// @f4 0x1422b4240
// Scaleform::GFx::AS3::VectorBase<long>::Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_obj_vec_vectorbase.h:798
namespace f4m_1422b4250 {
extern void* DAT_142ee56a0[];
extern void* DAT_142ee5670[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_int : public fl::Object {
public:
    __forceinline Vector_int(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee56a0;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee5670;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(long v) throw();
    VectorBase<long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void AS3_Value_Pick(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4250
void VectorBase<long>::Slice<Instances::fl_vec::Vector_int>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_int& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_int* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_int(*traits);
    else
        vec = 0;
    AS3_Value_Pick(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b4250

// @f4 0x1422b4580
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_obj_vec_vectorbase.h:798
namespace f4m_1422b4590 {
extern void* DAT_142ee5910[];
extern void* DAT_142ee58e8[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_uint : public fl::Object {
public:
    __forceinline Vector_uint(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = DAT_142ee5910;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = DAT_142ee58e8;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(unsigned long v) throw();
    VectorBase<unsigned long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void AS3_Value_Pick(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4590
void VectorBase<unsigned long>::Slice<Instances::fl_vec::Vector_uint>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_uint& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_uint* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_uint(*traits);
    else
        vec = 0;
    AS3_Value_Pick(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace f4m_1422b4590

// @f4 0x1422b7f50
// Scaleform::Alg::Swap<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >   sf_alg.h:31
namespace f4m_1422b7f60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_Alg_Swap(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m0 != 0)
    {
        ++apArg1->m0->m18;
    }
    Object2* value4 = apArg1->m0;
    if (apArg2->m0 != 0)
    {
        void* value3 = apArg1->m0;
        ++apArg2->m0->m18;
        value4 = (Object2*)value3;
    }
    if (apArg1->m0 != 0)
    {
        void* value5 = apArg1->m0;
        if (--apArg1->m0->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value5);
        }
    }
    apArg1->m0 = (Object2*)apArg2->m0;
    if (value4 != 0)
    {
        ++value4->m18;
    }
    if (apArg2->m0 != 0)
    {
        void* value7 = apArg2->m0;
        if (--apArg2->m0->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value7);
        }
    }
    apArg2->m0 = (Object4*)value4;
    if (value4 != 0)
    {
        if (--value4->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value4);
        }
    }
}
}   // namespace f4m_1422b7f60

// @f4 0x1422b7fe0
// Scaleform::Alg::Swap<Scaleform::GFx::ASString>   sf_alg.h:31
namespace f4m_1422b7ff0 {
struct RefCounted_1422b9bd0;

struct RefCounted_1422b7ff0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    int refCount;                
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

void Scaleform_Alg_Swap_2(RefCounted_1422b7ff0** left, RefCounted_1422b7ff0** right)
{
    RefCounted_1422b7ff0* a = *left;

    ++a->refCount;

    RefCounted_1422b7ff0* b = *right;

    ++b->refCount;

    RefCounted_1422b7ff0* oldLeft = *left;
    if (--oldLeft->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)oldLeft);

    *left = b;

    ++a->refCount;

    RefCounted_1422b7ff0* oldRight = *right;
    if (--oldRight->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)oldRight);

    *right = a;

    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)a);
}
}   // namespace f4m_1422b7ff0

// @f4 0x1422b8ab0
// Scaleform::GFx::AS3::UnboxArgV1<long,unsigned long>::UnboxArgV1<long,unsigned long>   as3_marshalling.h:2268
namespace f4m_1422b8ac0 {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    unsigned long _0;
};

struct UnboxArgV1_2b8ac0 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    unsigned long a0;
    UnboxArgV1_2b8ac0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult AS3_Value_Convert2UInt32(Value const* self, CheckResult* result, unsigned long* out);

// src: PC_PDB_2019 0x1422b8ac0
UnboxArgV1_2b8ac0::UnboxArgV1_2b8ac0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        AS3_Value_Convert2UInt32(argv_, &check, &a0);
    }
}
}   // namespace f4m_1422b8ac0

// @f4 0x1422b8b00
// Scaleform::GFx::AS3::UnboxArgV1<long,double>::UnboxArgV1<long,double>   as3_marshalling.h:2268
namespace f4m_1422b8b10 {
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
    CheckResult Convert2Number(double& result) const;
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

// src: PC_PDB_2019 0x1422b8b10
template <>
UnboxArgV1<long, double>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<double>& da)
    : UnboxArgV0<long>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Number(a0);
    }
}
}
}
}
}   // namespace f4m_1422b8b10

// @f4 0x1422b8c40
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>   as3_marshalling.h:2342
namespace f4m_1422b8c50 {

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
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1422b8c50
}   // namespace f4m_1422b8c50

// @f4 0x1422b8d30
// Scaleform::GFx::AS3::UnboxArgV2<long,long,long>::UnboxArgV2<long,long,long>   as3_marshalling.h:2342
namespace f4m_1422b8d40 {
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

Object* AS3_UnboxArgV2_ctor(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        AS3_Value_Convert2Int32(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        AS3_Value_Convert2Int32(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_1422b8d40

// @f4 0x1422b8dc0
// Scaleform::GFx::AS3::UnboxArgV2<long,unsigned long,long>::UnboxArgV2<long,unsigned long,long>   as3_marshalling.h:2342
namespace f4m_1422b8dd0 {
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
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

template <class Leading>
struct LeadingStorage
{
    LeadingStorage(Leading aValue) : m_value(aValue) {}

    Leading m_value;                        // +0x00
    unsigned int m_pad;                     // +0x04
};

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(0), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    LeadingStorage<Leading> m_leading;      // +0x10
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
            UnboxValue<T2>(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, unsigned long, long>;
}
}
}

// src: PC_PDB_2019 0x1422b8dd0
}   // namespace f4m_1422b8dd0

// @f4 0x1422b8e50
// Scaleform::GFx::AS3::UnboxArgV2<long,double,long>::UnboxArgV2<long,double,long>   as3_marshalling.h:2342
namespace f4m_1422b8e60 {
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
    CheckResult Convert2Int32(long& v) const;
    CheckResult Convert2Number(double& v) const;
};

template <class T1> struct DefArgs1 { T1 _0; };
template <class T1, class T2> struct DefArgs2 : DefArgs1<T1> { T2 _1; };

template <class T0, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : vm(v), result(r), r(), a0(da._0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }
    VM& vm;
    Value& result;
    T0 r;
    T1 a0;
};

template <class T0, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<T0, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;
};

// src: PC_PDB_2019 0x1422b8e60
template <>
UnboxArgV2<long, double, long>::UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<double, long>& da)
    : UnboxArgV1<long, double>(vm, result, argc, argv, da), a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Int32(a1);
}

}}}
}   // namespace f4m_1422b8e60

// @f4 0x1422b93d0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::Vector   as3_obj_vec_vector.cpp:148
namespace f4m_1422b93e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee54d0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_vec_Vector_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee54d0;
    return object;
}
}   // namespace f4m_1422b93e0

// @f4 0x1422b9400
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::Vector   as3_obj_vec_vector.cpp:47
namespace f4m_1422b9410 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5530[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5530;
    return apArg1;
}
}   // namespace f4m_1422b9410

// @f4 0x1422b9430
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:526
namespace f4m_1422b9440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ef0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_String_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5ef0;
    return apArg1;
}
}   // namespace f4m_1422b9440

// @f4 0x1422b9460
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:476
namespace f4m_1422b9470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5f50[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_String_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5f50;
    return apArg1;
}
}   // namespace f4m_1422b9470

// @f4 0x1422b9490
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:455
namespace f4m_1422b94a0 {
extern uint8_t DAT_142ee5e70[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_vec_Vector_String_ctor_3(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5e70);
  return argument1;
}
}   // namespace f4m_1422b94a0

// @f4 0x1422b94c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::Vector_String   as3_obj_vec_vector_string.cpp:143
namespace f4m_1422b94d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee5648[];
extern unsigned char DAT_142ee5dd0[];
void fl_Object_ctor_3(void*, void*);

void* fl_vec_Vector_String_ctor_4(Object* apArg1, Object2* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ee5dd0;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5648;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace f4m_1422b94d0

// @f4 0x1422b9520
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:526
namespace f4m_1422b9530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5ca0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_double_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5ca0;
    return apArg1;
}
}   // namespace f4m_1422b9530

// @f4 0x1422b9550
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:476
namespace f4m_1422b9560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5d00[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_double_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5d00;
    return apArg1;
}
}   // namespace f4m_1422b9560

// @f4 0x1422b9580
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:455
namespace f4m_1422b9590 {
extern uint8_t DAT_142ee5c20[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_vec_Vector_double_ctor_3(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5c20);
  return argument1;
}
}   // namespace f4m_1422b9590

// @f4 0x1422b95b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::Vector_double   as3_obj_vec_vector_double.cpp:143
namespace f4m_1422b95c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char DAT_142ee5b58[];
extern unsigned char DAT_142ee5b80[];
void fl_Object_ctor_3(void*, void*);

void* fl_vec_Vector_double_ctor_4(Object* apArg1, Object2* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ee5b80;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5b58;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace f4m_1422b95c0

// @f4 0x1422b9610
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:526
namespace f4m_1422b9620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee57c0[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_int_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee57c0;
    return apArg1;
}
}   // namespace f4m_1422b9620

// @f4 0x1422b9640
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:476
namespace f4m_1422b9650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5820[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_int_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5820;
    return apArg1;
}
}   // namespace f4m_1422b9650

// @f4 0x1422b9670
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:455
namespace f4m_1422b9680 {
extern uint8_t DAT_142ee5740[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_vec_Vector_int_ctor_3(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee5740);
  return argument1;
}
}   // namespace f4m_1422b9680

// @f4 0x1422b96a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::Vector_int   as3_obj_vec_vector_int.cpp:143
namespace f4m_1422b96b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee5670[];
extern unsigned char DAT_142ee56a0[];
void fl_Object_ctor_3(void*, void*);

void* fl_vec_Vector_int_ctor_4(Object* apArg1, Object2* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ee56a0;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5670;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace f4m_1422b96b0

// @f4 0x1422b9700
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:558
namespace f4m_1422b9710 {
struct ConstructedObject;

struct ConstructedObject_1422b9710
{
    const void* vtable;             
    uint8_t unk08[0x70];            
    int32_t typeId;                 
    uint8_t unk7c[0x54];            
    void* unkd0;                    
};
void fl_Object_ctor(ConstructedObject*);

extern const char DAT_142ee6140;

ConstructedObject_1422b9710* fl_vec_Vector_object_ctor(ConstructedObject_1422b9710* object)
{
    fl_Object_ctor((ConstructedObject*)object);
    object->vtable = &DAT_142ee6140;
    object->unkd0 = 0;
    object->typeId = 0xb;
    return object;
}
}   // namespace f4m_1422b9710

// @f4 0x1422b9740
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:584
namespace f4m_1422b9750 {
// Vector_object class traits: the AS3 class "Vector.<*>".

// ClassInfo of Vector.<*> passed to the base constructor.
extern const char AS3_fl_vec_Vector_objectCI[];
// Virtual function tables of the class traits and of the class object.
extern const void* const DAT_142ee6140[];
extern const void* const DAT_142ee61a0[];
// URI of the namespace the instance traits live in.
extern const char* GFx_AS3_NS_Vector;

namespace Scaleform
{
	// Memory heap; only the allocation slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void* Alloc(unsigned __int64 size, const void* info) throw();
	};

	namespace GFx
	{
		class ASString;

		namespace AS3
		{
			class VM;

			namespace Instances
			{
				namespace fl
				{
					class Namespace;
				}
			}

			namespace InstanceTraits
			{
				class Traits;
			}

			// Garbage-collected, reference-counted object.
			class RefCountBaseGC
			{
			public:
				const void* const* vfptr;	// 00
				char pad08[0x18];
				mutable unsigned RefCount;	// 20

				void AddRef() const
				{
					RefCount = (RefCount + 1) & 0x8FBFFFFF;
				}
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				void Init(T* p)
				{
					pObject = p;
					if (pObject)
						pObject->AddRef();
				}
			};

			// Freshly created object handed over without a reference count change.
			template <class T>
			class Pickable
			{
			public:
				T* pV;

				Pickable(T* p) : pV(p)
				{
				}

				T& operator*() const
				{
					return *pV;
				}
			};

			namespace ClassTraits
			{
				class Traits : public RefCountBaseGC
				{
				public:
					char pad28[0x78 - 0x28];
					int TraitsType;							// 78
					char pad7C[0xc8 - 0x7c];
					InstanceTraits::Traits* ITraits;		// C8

					// Scaleform::GFx::AS3::ClassTraits::Traits::SetInstanceTraits
					void ClassTraits_Traits_SetInstanceTraits(InstanceTraits::Traits* itraits) throw();
				};

				namespace fl
				{
					class Object : public Traits
					{
					public:
						// Scaleform::GFx::AS3::ClassTraits::fl::Object::Object
						void fl_Object_ctor(VM& vm, const char* ci) throw();
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						SPtr<const Traits> EnclosedClassTraits;	// D0

						Vector_object(VM& vm, const ASString& n, const Traits& ect) throw();
					};
				}
			}

			class VM
			{
			public:
				char pad000[0x30];
				MemoryHeap* MHeap;							// 30
				char pad038[0x1d8 - 0x38];
				ClassTraits::Traits* TraitsObject;		// 1D8

				// Scaleform::GFx::AS3::VM::MakeInternedNamespace
				Pickable<Instances::fl::Namespace> AS3_VM_MakeInternedNamespace(int kind, const char* uri) throw();
			};

			namespace InstanceTraits
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object
						Traits* fl_vec_Vector_object_ctor_2(VM& vm, const ASString& n, Instances::fl::Namespace& ns, Traits* parent, bool isDynamic, bool isFinal) throw();
					};
				}
			}

			namespace Classes
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						const void* const* vfptr;	// 00

						// Scaleform::GFx::AS3::Class::Class
						void AS3_Class_ctor(ClassTraits::Traits& traits) throw();
					};
				}
			}
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b9750
ClassTraits::fl_vec::Vector_object::Vector_object(VM& vm, const ASString& n, const Traits& ect) throw()
{
	fl_Object_ctor(vm, AS3_fl_vec_Vector_objectCI);
	vfptr = DAT_142ee6140;
	EnclosedClassTraits.Init(&ect);
	TraitsType = 11;

	// Instance traits of Vector.<*>: dynamic and final, derived from Object.
	InstanceTraits::fl_vec::Vector_object* itraits = static_cast<InstanceTraits::fl_vec::Vector_object*>(vm.MHeap->Alloc(0xd8, 0));
	InstanceTraits::Traits* it;
	if (itraits)
	{
		InstanceTraits::Traits* parent = vm.TraitsObject->ITraits;
		it = itraits->fl_vec_Vector_object_ctor_2(vm, n, *vm.AS3_VM_MakeInternedNamespace(0, GFx_AS3_NS_Vector), parent, true, true);
	}
	else
	{
		it = 0;
	}
	ClassTraits_Traits_SetInstanceTraits(it);

	// The class object registers itself with these traits.
	Classes::fl_vec::Vector_object* cls = static_cast<Classes::fl_vec::Vector_object*>(vm.MHeap->Alloc(0x50, 0));
	if (cls)
	{
		cls->AS3_Class_ctor(*this);
		cls->vfptr = DAT_142ee61a0;
	}
}
}   // namespace f4m_1422b9750

// @f4 0x1422b9850
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:508
namespace f4m_1422b9860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee61a0[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_object_ctor_3(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee61a0;
    return apArg1;
}
}   // namespace f4m_1422b9860

// @f4 0x1422b9880
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:472
namespace f4m_1422b9890 {
extern unsigned char AS3_fl_vec_Vector_objectCI[];
extern __int64 DAT_142ee5290;
extern unsigned char DAT_142ee60c0[];
void InstanceTraits_RTraits_ctor(__int64, __int64, __int64, __int64, __int64, unsigned char, unsigned char);
void AS3_Traits_Add2VT(__int64, __int64, __int64);
void AS3_Traits_AddSlot(__int64, __int64);

__int64 fl_vec_Vector_object_ctor_2(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 value4, unsigned char flag, unsigned char flag2)
{
    __int64 value6;
    __int64 value8;
    InstanceTraits_RTraits_ctor(obj, value, value2, value3, value4, (unsigned char)(unsigned int)flag, (unsigned char)(unsigned int)flag2);
    *(__int64*)((char*)obj + 0x70) |= (__int64)1;
    *(int*)((char*)obj + 0x78) = 11;
    *(int*)((char*)obj + 0x68) = 120;
    *(__int64*)obj = (__int64)DAT_142ee60c0;
    __int64 ptr = *(__int64*)AS3_fl_vec_Vector_objectCI;
    unsigned char flag3 = 0;
    unsigned int value5 = *(unsigned short*)((char*)ptr + 0xc);
    if ((int)value5 > 0) {
        do {
            value6 = (unsigned int)flag3;
            AS3_Traits_AddSlot(obj, (value6 + (value6 << 1)) << 3);
            flag3 = (unsigned char)(flag3 + 1);
        } while ((int)(unsigned int)flag3 < (int)value5);
        ptr = *(__int64*)AS3_fl_vec_Vector_objectCI;
    }
    unsigned int value7 = *(unsigned short*)((char*)ptr + 0xa);
    unsigned char flag4 = 0;
    if ((int)value7 > 0) {
        do {
            value8 = (unsigned int)flag4;
            AS3_Traits_Add2VT(obj, (__int64)AS3_fl_vec_Vector_objectCI, ((value8 + (value8 << 1)) << 4) + DAT_142ee5290);
            flag4 = (unsigned char)(flag4 + 1);
        } while ((int)(unsigned int)flag4 < (int)value7);
    }
    return obj;
}
}   // namespace f4m_1422b9890

// @f4 0x1422b9960
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::Vector_object   as3_obj_vec_vector_object.cpp:144
namespace f4m_1422b9970 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee5620[];
extern unsigned char DAT_142ee6020[];
void fl_Object_ctor_3(void*, void*);

void* fl_vec_Vector_object_ctor_4(Object* apArg1, Object2* apArg2)
{
    fl_Object_ctor_3(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6020;
    void* value = apArg2->m80->m30;
    apArg1->m50 = apArg2->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = DAT_142ee5620;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace f4m_1422b9970

// @f4 0x1422b99c0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:526
namespace f4m_1422b99d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a30[];
void fl_Object_ctor(void*);

void* fl_vec_Vector_uint_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5a30;
    return apArg1;
}
}   // namespace f4m_1422b99d0

// @f4 0x1422b99f0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:476
namespace f4m_1422b9a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5a90[];
void AS3_Class_ctor(void*);

void* fl_vec_Vector_uint_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5a90;
    return apArg1;
}
}   // namespace f4m_1422b9a00

// @f4 0x1422b9a20
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:455
namespace f4m_1422b9a30 {
extern uint8_t DAT_142ee59b0[];
extern void fl_Object_ctor_2(void);

uint64_t * fl_vec_Vector_uint_ctor_3(uint64_t *argument1)
{
  fl_Object_ctor_2();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee59b0);
  return argument1;
}
}   // namespace f4m_1422b9a30

// @f4 0x1422b9a50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::Vector_uint   as3_obj_vec_vector_uint.cpp:143
namespace f4m_1422b9a60 {
extern const void* DAT_142ee5910[];
extern const void* DAT_142ee58e8[];

namespace Scaleform
{
    class MemoryHeap;

namespace GFx
{
namespace AS3
{
    class VM
    {
    public:
        const void* const* vtable;
        bool Initialized;
        bool InDestructor;
        bool LoadingAbcFile;
        void* StringManagerRef;
        void* GC;
        void* UI;
        int InInitializer;
        MemoryHeap* MHeap;

        MemoryHeap* GetMemoryHeap() const { return MHeap; }
    };

    class Traits
    {
    public:
        const void* const* vtable;
        uint8_t unk08[0x78];
        VM* pVM;

        VM& GetVM() const { return *pVM; }
    };

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    template <class T>
    class ArrayDH
    {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        MemoryHeap* pHeap;

        void Init(MemoryHeap* heap) { Data = 0; Size = 0; Policy = 0; MemoryHeap** slot = &pHeap; *slot = heap; }
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        VM& VMRef;
        ArrayDH<T> V;

        VectorBase(VM& vm, MemoryHeap* heap);
    };

    template <>
    inline VectorBase<unsigned long>::VectorBase(VM& vm, MemoryHeap* heap) : Fixed(false), VMRef(vm) { vtable = DAT_142ee58e8; V.Init(heap); }

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        void* pTraits;
        void* unk30;
        void* unk38;

    protected:
        Object(InstanceTraits::Traits& t);
    };
}

namespace fl_vec
{
    // Object part with the instance vtable set right after the base constructor.
    class VectorObject : public fl::Object
    {
    protected:
        VectorObject(InstanceTraits::Traits& t, const void* const* table) : fl::Object(t) { vtable = table; }
    };

    class Vector_uint : public VectorObject
    {
    public:
        VectorBase<unsigned long> V;

    protected:
        Vector_uint(InstanceTraits::Traits& t);
    };

    // Builds an empty uint vector on the VM's heap.
    // src: PC_PDB_2019 0x1422b9a60
    Vector_uint::Vector_uint(InstanceTraits::Traits& t) : VectorObject(t, DAT_142ee5910), V(t.GetVM(), t.GetVM().GetMemoryHeap())
    {
    }
}
}
}
}
}
}   // namespace f4m_1422b9a60

// @f4 0x1422b9bc0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::~Array
namespace f4m_1422b9bd0 {
struct RefCounted_1422b9bd0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Manager_1422b9bd0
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
    virtual void unk60(void* owner);
};

struct ListOwner_1422b9bd0
{
    RefCounted_1422b9bd0** data;
    uint64_t count;
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0* item);

extern Manager_1422b9bd0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(ListOwner_1422b9bd0* owner)
{
    uint64_t remaining = owner->count;
    RefCounted_1422b9bd0** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9bd0* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                GFx_ASStringNode_ReleaseNode(item);
        }
        --cursor;
        --remaining;
    }
    Scaleform_Memory_pGlobalHeap->unk60(owner->data);
}
}   // namespace f4m_1422b9bd0

// @f4 0x1422b9d40
// Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1422b9d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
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

extern Object4* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_ArrayDH_dtor(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value6 = cur->m0;
            if (--cur->m0->m18 == 0)
            {
                GFx_ASStringNode_ReleaseNode(value6);
            }
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1422b9d50

// @f4 0x1422b9eb0
// Scaleform::ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::~Arra   sf_array.h:94
namespace f4m_1422b9ec0 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct RefCounted_1422b9ec0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item16_1422b9ec0
{
    RefCounted_1422b9ec0* object;
    uint64_t unk08;
};

struct ItemListOwner_1422b9ec0
{
    Item16_1422b9ec0* data;
    uint64_t count;
};

struct Manager_1422b9ec0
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
    virtual void unk60(void* data);
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(ItemListOwner_1422b9ec0* owner)
{
    uint64_t remaining = owner->count;
    Item16_1422b9ec0* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9ec0* object = cursor->object;
        if (--object->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(object));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<Manager_1422b9ec0**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace f4m_1422b9ec0

// @f4 0x1422b9f20
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::P   sf_array.h:94
namespace f4m_1422b9f30 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct RefCounted_1422b9f30
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Manager_1422b9f30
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
    virtual void unk60(void* owner);
};

struct ListOwner_1422b9f30
{
    RefCounted_1422b9f30** data;
    uint64_t count;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_2(ListOwner_1422b9f30* owner)
{
    uint64_t remaining = owner->count;
    RefCounted_1422b9f30** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted_1422b9f30* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(item));
        }
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<Manager_1422b9f30**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace f4m_1422b9f30

// @f4 0x1422ba0a0
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scaleform::Ptr<S
namespace f4m_1422ba0b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void GFx_ASStringNode_ReleaseNode(void*);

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

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
        {
            p->~T();
        }
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    ~ArrayDataDH();
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

typedef Ptr<GFx::ASStringNode> ASStringNodePtr;

// src: PC_PDB_2019 0x1422ba0b0
template <>
ArrayDataDH<ASStringNodePtr, AllocatorDH<ASStringNodePtr, 2>, ArrayDefaultPolicy>::~ArrayDataDH()
{
    AllocatorDH<ASStringNodePtr, 2>::DestructArray(Data, Size);
    AllocatorDH<ASStringNodePtr, 2>::Free(Data);
}
}
}   // namespace f4m_1422ba0b0

// @f4 0x1422ba180
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector   as3_marshalling.h:2156
namespace f4m_1422ba190 {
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

void target_1422ba190(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba190

// @f4 0x1422ba220
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector   as3_marshalling.h:2156
namespace f4m_1422ba230 {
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

void target_1422ba230(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba230

// @f4 0x1422ba2c0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_in   as3_marshalling.h:2156
namespace f4m_1422ba2d0 {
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

void target_1422ba2d0(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba2d0

// @f4 0x1422ba360
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector   as3_marshalling.h:2156
namespace f4m_1422ba370 {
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

void target_1422ba370(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba370

// @f4 0x1422ba400
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::ASString const &>::~UnboxArgV1<long,Scaleform::GFx::ASString const &>
namespace f4m_1422ba410 {
// src: PC_PDB_2019 0x1422ba410
namespace Scaleform { namespace GFx { namespace AS3 {

}

class ASStringNode
{
public:
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
};

namespace AS3 {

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

// UnboxArgV1<long, const ASString&> keeps the argument as an ASString (the real name is not used: it needs the
// template's argument-cleaning machinery).
struct UnboxArgV1_1422ba410 : Scaleform::GFx::AS3::UnboxArgV0<long>
{
    Scaleform::GFx::ASString a0;
};

void AS3_UnboxArgV1_dtor(UnboxArgV1_1422ba410* p)
{
    p->~UnboxArgV1_1422ba410();
}
}   // namespace f4m_1422ba410

// @f4 0x1422ba450
// Scaleform::GFx::AS3::UnboxArgV1<long,unsigned long>::~UnboxArgV1<long,unsigned long>
namespace f4m_1422ba460 {
// src: PC_PDB_2019 0x1422ba460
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

template <> Scaleform::GFx::AS3::UnboxArgV1<long,double>::~UnboxArgV1()
{
}
}   // namespace f4m_1422ba460

// @f4 0x1422ba490
// Scaleform::GFx::AS3::UnboxArgV1<long,double>::~UnboxArgV1<long,double>
namespace f4m_1422ba4a0 {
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
    void AS3_UnboxArgV1_dtor_2();
};
void UnboxArgV0long::AS3_UnboxArgV1_dtor_2()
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
}   // namespace f4m_1422ba4a0

// @f4 0x1422ba4d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba4e0 {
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

void target_1422ba4e0(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba4e0

// @f4 0x1422ba570
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba580 {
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

void target_1422ba580(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba580

// @f4 0x1422ba610
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx:
namespace f4m_1422ba620 {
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

void target_1422ba620(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba620

// @f4 0x1422ba6b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::G
namespace f4m_1422ba6c0 {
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

void target_1422ba6c0(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba6c0

// @f4 0x1422ba750
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1422ba760 {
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

void target_1422ba760(UnboxArgV0* self) {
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
}   // namespace f4m_1422ba760

// @f4 0x1422ba7f0
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>::~UnboxArgV2<long,Scaleform::GFx::ASString const &,long>
namespace f4m_1422ba800 {
namespace Scaleform { namespace GFx {
struct ASStringNode
{
    char unk00[0x18];
    unsigned int RefCount;
    void ReleaseNode();
};
namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV2
{
    VM* vm;
    Value* pResult;
    int Result;
    ASStringNode* pArg;
    void AS3_UnboxArgV2_dtor();
};
// src: PC_PDB_2019 0x1422ba800
void UnboxArgV2::AS3_UnboxArgV2_dtor()
{
    ASStringNode* n = pArg;
    if (--n->RefCount == 0)
        n->ReleaseNode();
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
}   // namespace f4m_1422ba800

// @f4 0x1422ba840
// Scaleform::GFx::AS3::UnboxArgV2<long,long,long>::~UnboxArgV2<long,long,long>
namespace f4m_1422ba850 {
// src: PC_PDB_2019 0x1422ba850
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

// The real name ~UnboxArgV2<long,unsigned long,long> already belongs to 0x1422ba890 (an identical copy).
void AS3_UnboxArgV2_dtor_2(Scaleform::GFx::AS3::UnboxArgV2<long, unsigned long, long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace f4m_1422ba850

// @f4 0x1422ba880
// Scaleform::GFx::AS3::UnboxArgV2<long,unsigned long,long>::~UnboxArgV2<long,unsigned long,long>
namespace f4m_1422ba890 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VM
{
    char pad00[0xa8];
    bool HandleException;           // 0xa8
};

union V1U
{
    int32_t VInt;
    uint32_t VUInt;
    double VNumber;
    void* VObj;
};

union V2U
{
    void* VObj;
};

struct VStruct
{
    VStruct() {}
    VStruct(int32_t v) { _1.VInt = v; }
    V1U _1;
    V2U _2;
};

struct Value
{
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1F };
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(int32_t v)
    {
        SetKind(kInt);
        value = VStruct(v);
    }

    uint32_t Flags;                 // 0x00
    uint32_t pad04;
    void* Bonus;                    // 0x08
    VStruct value;                  // 0x10
};

template <class T>
class UnboxArgV0
{
public:
    ~UnboxArgV0() throw()
    {
        if (!Vm.HandleException)
        {
            Value& result = Result;
            result.AssignUnsafe(r);
        }
    }

    VM& Vm;
    Value& Result;
    T r;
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
    ~UnboxArgV2() throw();
    A1 a1;
};

// src: PC_PDB_2019 0x1422ba890
template <>
UnboxArgV2<long, unsigned long, long>::~UnboxArgV2() throw()
{
}

}}}
}   // namespace f4m_1422ba890

// @f4 0x1422ba8c0
// Scaleform::GFx::AS3::UnboxArgV2<long,double,long>::~UnboxArgV2<long,double,long>
namespace f4m_1422ba8d0 {
// src: PC_PDB_2019 0x1422ba8d0
// Scaleform AS3 UnboxArgV2<long, double, long>'s destructor: unless the VM is handling an exception, stores the returned long into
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<long, double, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_1422ba8d0

// @f4 0x1422ba950
// Scaleform::GFx::AS3::VectorBase<long>::~VectorBase<long>
namespace f4m_1422ba960 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba960

// @f4 0x1422ba980
// Scaleform::GFx::AS3::VectorBase<unsigned long>::~VectorBase<unsigned long>
namespace f4m_1422ba990 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor_2(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba990

// @f4 0x1422ba9b0
// Scaleform::GFx::AS3::VectorBase<double>::~VectorBase<double>
namespace f4m_1422ba9c0 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];

void* AS3_VectorBase_dtor_3(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422ba9c0

// @f4 0x1422ba9e0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::~VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >
namespace f4m_1422ba9f0 {
struct Manager_1422b9bd0;
struct RefCounted_1422b9bd0;

struct ScrapItemRefCounted_1422ba9f0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct ScrapItemManager_1422ba9f0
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
    virtual void unk60(void* data);
};

struct ScrapListOwner_1422ba9f0
{
    void** vtable;
    uint8_t unk08[0x10];
    ScrapItemRefCounted_1422ba9f0** data;
    uint64_t count;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

extern Manager_1422b9bd0* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142ee55f8;

void AS3_VectorBase_dtor_4(ScrapListOwner_1422ba9f0* owner)
{
    uint64_t remaining = owner->count;
    ScrapItemRefCounted_1422ba9f0** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted_1422ba9f0* item = *cursor;
        if (item != 0 && --item->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<ScrapItemManager_1422ba9f0**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
    owner->vtable = &DAT_142ee55f8;
}
}   // namespace f4m_1422ba9f0

// @f4 0x1422baa50
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::~VectorBase<Scaleform::GFx::AS3::Value>
namespace f4m_1422baa60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142ee55f8[];
void Scaleform_ArrayDataBase_dtor_3(void*);

void* AS3_VectorBase_dtor_5(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    return DAT_142ee55f8;
}
}   // namespace f4m_1422baa60

// @f4 0x1422babd0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::~Vector
namespace f4m_1422babe0 {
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

struct __declspec(novtable) TraitsSub_1422babe0 : public Traits {
    virtual ~TraitsSub_1422babe0();
};

TraitsSub_1422babe0::~TraitsSub_1422babe0() {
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
}   // namespace f4m_1422babe0

// @f4 0x1422bac40
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::~Vector_String
namespace f4m_1422bac50 {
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

struct __declspec(novtable) TraitsSub_1422bac50 : public Traits {
    virtual ~TraitsSub_1422bac50();
};

TraitsSub_1422bac50::~TraitsSub_1422bac50() {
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
}   // namespace f4m_1422bac50

// @f4 0x1422bacc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::~Vector_String
namespace f4m_1422bacd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_Instance_dtor(void*);
void AS3_VectorBase_dtor_4(void*);

void fl_vec_Vector_String_dtor(Object* apArg1)
{
    AS3_VectorBase_dtor_4(&apArg1->m40);
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422bacd0

// @f4 0x1422bace0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::~Vector_double
namespace f4m_1422bacf0 {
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

struct __declspec(novtable) TraitsSub_1422bacf0 : public Traits {
    virtual ~TraitsSub_1422bacf0();
};

TraitsSub_1422bacf0::~TraitsSub_1422bacf0() {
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
}   // namespace f4m_1422bacf0

// @f4 0x1422bad60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::~Vector_double
namespace f4m_1422bad70 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void fl_vec_Vector_double_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422bad70

// @f4 0x1422bae20
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::~Vector_int
namespace f4m_1422bae30 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void fl_vec_Vector_int_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422bae30

// @f4 0x1422bae60
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::~Vector_object
namespace f4m_1422bae70 {
// src: PC_PDB_2019 0x1422bae70

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t pad[0xc8];
    void* fieldC8;
    void* fieldD0;
    ~Traits();
};

inline void ReleaseSlot(void** slot) {
    void* p = *slot;
    if (!p) return;
    if ((uintptr_t)p & 1) {
        *slot = (void*)((uintptr_t)p - 1);
        return;
    }
    uint32_t r = *(uint32_t*)((uint8_t*)p + 0x20);
    if (r & 0x3fffff) {
        --r;
        *(uint32_t*)((uint8_t*)p + 0x20) = r;
        AS3_RefCountBaseGC_ReleaseInternal(p);
    }
}

Traits::~Traits() {
    ReleaseSlot(&fieldD0);
    ReleaseSlot(&fieldC8);
    AS3_Traits_dtor(this);
}
}   // namespace f4m_1422bae70

// @f4 0x1422baf10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::~Vector_object
namespace f4m_1422baf20 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142ee55f8[];
void Scaleform_ArrayDataBase_dtor_3(void*);
void AS3_Instance_dtor(void*);

void fl_vec_Vector_object_dtor(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422baf20

// @f4 0x1422baf40
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::~Vector_uint
namespace f4m_1422baf50 {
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

struct __declspec(novtable) TraitsSub_1422baf50 : public Traits {
    virtual ~TraitsSub_1422baf50();
};

TraitsSub_1422baf50::~TraitsSub_1422baf50() {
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
}   // namespace f4m_1422baf50

// @f4 0x1422bafc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::~Vector_uint
namespace f4m_1422bafd0 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void fl_vec_Vector_uint_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422bafd0

// @f4 0x1422bb000
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::operator=   sf_array.h:548
namespace f4m_1422bb010 {
struct IntArray_1422bb010 {
    uint32_t* data;
    uint64_t size;
};

void Scaleform_ArrayDataDH_Resize_2(IntArray_1422bb010* dest, uint64_t count);

IntArray_1422bb010* Scaleform_ArrayBase_op_assign(IntArray_1422bb010* dest, IntArray_1422bb010* source)
{
    Scaleform_ArrayDataDH_Resize_2(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb010

// @f4 0x1422bb050
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::operator=   sf_array.h:548
namespace f4m_1422bb060 {
struct IntArray_1422bb060 {
    uint32_t* data;
    uint64_t size;
};

void Scaleform_ArrayDataDH_Resize_3(IntArray_1422bb060* dest, uint64_t count);

IntArray_1422bb060* Scaleform_ArrayBase_op_assign_2(IntArray_1422bb060* dest, IntArray_1422bb060* source)
{
    Scaleform_ArrayDataDH_Resize_3(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb060

// @f4 0x1422bb0a0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::operator=   sf_array.h:548
namespace f4m_1422bb0b0 {
struct PtrArray_1422bb0b0 {
    void** data;
    uint64_t count;
};

void Scaleform_ArrayDataDH_Resize(PtrArray_1422bb0b0* dest, uint64_t count);

PtrArray_1422bb0b0* Scaleform_ArrayBase_op_assign_3(PtrArray_1422bb0b0* dest, PtrArray_1422bb0b0* source)
{
    Scaleform_ArrayDataDH_Resize(dest, source->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = source->data[i];

    return dest;
}
}   // namespace f4m_1422bb0b0

// @f4 0x1422bb0f0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::operat   sf_array.h:548
namespace f4m_1422bb100 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorDH { void* pHeap; };

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    char pad00[0x18];
    int32_t RefCount;           // 0x18
    uint32_t HashFlags;         // 0x1c
};

}

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* pObject;
};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    T* Data;
    unsigned __int64 Size;
    P Policy;
    A Alloc;
};

template<class T, class A, class P>
struct ArrayDataDH : ArrayDataBase<T, A, P>
{
};

template<class D>
class ArrayBase
{
public:
    const ArrayBase<D>& operator=(const ArrayBase<D>& a);
    D Data;
};

typedef Ptr<GFx::ASStringNode> StringPtr_1422bb100;
typedef ArrayBase<ArrayDataDH<StringPtr_1422bb100, AllocatorDH<StringPtr_1422bb100, 2>, ArrayDefaultPolicy> > StringArray_1422bb100;

// src: PC_PDB_2019 0x1422bb100
template <>
const StringArray_1422bb100& StringArray_1422bb100::operator=(const StringArray_1422bb100& a)
{
    unsigned __int64 oldSize = Data.Size;
    unsigned __int64 newSize = a.Data.Size;
    Data.ResizeNoConstruct(Data.Alloc.pHeap, newSize);
    if (newSize > oldSize)
    {
        StringPtr_1422bb100* p = Data.Data + oldSize;
        for (unsigned __int64 n = newSize - oldSize; n != 0; --n, ++p)
            new (p) StringPtr_1422bb100();
    }
    for (unsigned __int64 i = 0; i < Data.Size; ++i)
        Data.Data[i] = a.Data.Data[i];
    return *this;
}

}
}   // namespace f4m_1422bb100

// @f4 0x1422bb1b0
// Scaleform::ArrayDH<long,2,Scaleform::ArrayDefaultPolicy>::operator=   sf_array.h:923
namespace f4m_1422bb1c0 {
struct IntArray_1422bb010;

struct IntArray_1422bb1c0 {
    uint32_t* data;
    uint64_t size;
};
void Scaleform_ArrayDataDH_Resize_2(IntArray_1422bb010*,uint64_t);

IntArray_1422bb1c0* Scaleform_ArrayDH_op_assign(IntArray_1422bb1c0* dest, IntArray_1422bb1c0* source)
{
    Scaleform_ArrayDataDH_Resize_2((IntArray_1422bb010*)dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb1c0

// @f4 0x1422bb200
// Scaleform::ArrayDH<unsigned long,2,Scaleform::ArrayDefaultPolicy>::operator=   sf_array.h:923
namespace f4m_1422bb210 {
struct IntArray_1422bb060;

struct IntArray_1422bb210 {
    uint32_t* data;
    uint64_t size;
};
void Scaleform_ArrayDataDH_Resize_3(IntArray_1422bb060*,uint64_t);

IntArray_1422bb210* Scaleform_ArrayDH_op_assign_2(IntArray_1422bb210* dest, IntArray_1422bb210* source)
{
    Scaleform_ArrayDataDH_Resize_3((IntArray_1422bb060*)dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_1422bb210

// @f4 0x1422bb250
// Scaleform::ArrayDH<double,2,Scaleform::ArrayDefaultPolicy>::operator=   sf_array.h:923
namespace f4m_1422bb260 {
struct PtrArray_1422bb0b0;

struct PtrArray_1422bb260 {
    void** data;
    uint64_t count;
};
void Scaleform_ArrayDataDH_Resize(PtrArray_1422bb0b0*,uint64_t);

PtrArray_1422bb260* Scaleform_ArrayDH_op_assign_3(PtrArray_1422bb260* dest, PtrArray_1422bb260* source)
{
    Scaleform_ArrayDataDH_Resize((PtrArray_1422bb0b0*)dest, source->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = source->data[i];

    return dest;
}
}   // namespace f4m_1422bb260

// @f4 0x1422bb2a0
// Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy>::operator=   sf_array.h:923
namespace f4m_1422bb2b0 {
void Scaleform_ArrayBase_op_assign_4(void*);

void* Scaleform_ArrayDH_op_assign_4(void* apArg1)
{
    Scaleform_ArrayBase_op_assign_4(apArg1);
    return apArg1;
}
}   // namespace f4m_1422bb2b0

// @f4 0x1422bb2d0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>::operator=   as3_abc_type.h:201
namespace f4m_1422bb2e0 {
// src: PC_PDB_2019 0x1422bb2e0
// Scaleform AS3 SPtr<Vector_String>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_String : public Object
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
SPtr<Instances::fl_vec::Vector_String>& SPtr<Instances::fl_vec::Vector_String>::operator=(Pickable<Instances::fl_vec::Vector_String> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb2e0

// @f4 0x1422bb330
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>::operator=   as3_abc_type.h:201
namespace f4m_1422bb340 {
// src: PC_PDB_2019 0x1422bb340
// Scaleform AS3 SPtr<Vector_double>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_double : public Object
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
SPtr<Instances::fl_vec::Vector_double>& SPtr<Instances::fl_vec::Vector_double>::operator=(Pickable<Instances::fl_vec::Vector_double> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb340

// @f4 0x1422bb390
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>::operator=   as3_abc_type.h:201
namespace f4m_1422bb3a0 {
// src: PC_PDB_2019 0x1422bb3a0
// Scaleform AS3 SPtr<Vector_int>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_int : public Object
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
SPtr<Instances::fl_vec::Vector_int>& SPtr<Instances::fl_vec::Vector_int>::operator=(Pickable<Instances::fl_vec::Vector_int> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb3a0

// @f4 0x1422bb400
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>::operator=   as3_abc_type.h:201
namespace f4m_1422bb410 {
// src: PC_PDB_2019 0x1422bb410
// Scaleform AS3 SPtr<Vector_object>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_object : public Object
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
SPtr<Instances::fl_vec::Vector_object>& SPtr<Instances::fl_vec::Vector_object>::operator=(Pickable<Instances::fl_vec::Vector_object> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb410

// @f4 0x1422bb460
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>::operator=   as3_abc_type.h:201
namespace f4m_1422bb470 {
// src: PC_PDB_2019 0x1422bb470
// Scaleform AS3 SPtr<Vector_uint>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_uint : public Object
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
SPtr<Instances::fl_vec::Vector_uint>& SPtr<Instances::fl_vec::Vector_uint>::operator=(Pickable<Instances::fl_vec::Vector_uint> v)
{
    return Pick(v);
}
}
}
}
}   // namespace f4m_1422bb470

// @f4 0x1422bb680
// Scaleform::GFx::AS3::Impl::CompareAsStringInd::operator()   as3_obj_vec_vectorbase.h:106
namespace f4m_1422bb690 {
int Impl_CompareAsStringInd_Compare();

bool Impl_CompareAsStringInd_op_call()
{
    return (Impl_CompareAsStringInd_Compare() < 0);
}
}   // namespace f4m_1422bb690

// @f4 0x1422bb750
// Scaleform::GFx::AS3::VectorBase<unsigned long>::CompareValuePtr::operator()   as3_obj_vec_vectorbase.h:256
namespace f4m_1422bb760 {
// src: PC_PDB_2019 0x1422bb760

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            typedef unsigned char   UInt8;
            typedef unsigned int    UInt32;

            class VM;
            class Value;

            // Runs the script comparison function on two values; a negative result puts the first one ahead.
            int AS3_Impl_CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);

            // Gives the payload of a value back to what owns it.
            void AS3_Value_ReleaseInternal(Value& value);
            void AS3_Value_ReleaseWeakRef(Value& value);

            class Value
            {
            public:
                // The type tag of a value; every tag above Object holds a reference counted payload.
                enum ValueType
                {
                    VT_Undefined = 0,
                    VT_Null,
                    VT_Boolean,
                    VT_Int,
                    VT_UInt,
                    VT_Number,
                    VT_String,
                    VT_Namespace,
                    VT_Function,
                    VT_Object
                };

                // Side data of a value: the counter of a weak reference or the object of a strong one.
                struct Side
                {
                    uint64_t Bits;
                };

                // The payload of a value, 16 bytes wide whatever the active type.
                struct VU
                {
                    union
                    {
                        double      Number;
                        uint64_t    Bits;
                        int32_t     Int32;
                    };
                    uint64_t        Tail;
                };

                Value(int32_t number)
                {
                    Flags = VT_Int;
                    SideData.Bits = 0;
                    value.Int32 = number;
                }

                // Gives the payload back once the type word stops naming the object it held.
                void Release()
                {
                    if ((ValueType)(Flags & 0x1f) > VT_Object)
                    {
                        if (((UInt8)(Flags >> 9)) & 1)
                            AS3_Value_ReleaseWeakRef(*this);
                        else
                            AS3_Value_ReleaseInternal(*this);
                    }
                }

            public:
                UInt32          Flags;      // 00
                Side            SideData;   // 08
                VU              value;      // 10
            };

            template <class T>
            class VectorBase
            {
            public:
                // Orders two elements of the vector through the script comparison function.
                struct CompareValuePtr
                {
                    VM&          Vm;    // 00
                    const Value& Func;  // 08

                    bool operator()(const T* a, const T* b) const
                    {
                        Value vb(*b);
                        Value va(*a);
                        bool result = AS3_Impl_CompareFunct(Vm, Func, va, vb) < 0;
                        va.Release();
                        vb.Release();
                        return result;
                    }
                };
            };

            template class VectorBase<unsigned long>;
        }
    }
}
}   // namespace f4m_1422bb760

// @f4 0x1422bb800
// Scaleform::GFx::AS3::VectorBase<double>::CompareValuePtr::operator()   as3_obj_vec_vectorbase.h:256
namespace f4m_1422bb810 {
namespace Scaleform
{
    typedef unsigned char       UInt8;
    typedef unsigned int        UInt32;
    typedef unsigned __int64    UPInt;

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Value;

            // Drops the reference a value of a reference-counted type holds.
            void AS3_Value_ReleaseInternal(Value& value);

            class Value
            {
            public:
                enum TypeCode
                {
                    Type_Number     = 4,
                    Type_Mask       = 0x1f,
                    Type_WeakRef    = 0x200
                };

                // The number and the word the VM keeps beside it.
                struct NumberBox
                {
                    double  Number;     // 10
                    UPInt   Tail;       // 18
                };

                UInt32      Flags;      // 00
                UInt32      Pad04;      // 04
                void*       Bonus;      // 08
                NumberBox   Box;        // 10

                explicit Value(double number) : Flags(Type_Number), Bonus(0)
                {
                    Box.Number = number;
                }

                void Release()
                {
                    int flags = (int)Flags;
                    if ((flags & Type_Mask) > 9)
                    {
                        if ((UInt8)((UInt32)flags >> 9) & 1)
                            ReleaseWeakRef();
                        else
                            AS3_Value_ReleaseInternal(*this);
                    }
                }

            private:
                void ReleaseWeakRef();
            };

            namespace Impl
            {
                // Orders a pair of values; a negative result means the first sorts before the second.
                int CompareFunct(VM& vm, const Value& func, const Value& first, const Value& second);
            }

            template <class T>
            class VectorBase
            {
            public:
                struct CompareValuePtr
                {
                    VM&             Vm;     // 00
                    const Value&    Func;   // 08

                    bool operator()(const T* a, const T* b) const;
                };
            };

            // src: PC_PDB_2019 0x1422bb810
            template <class T>
            bool VectorBase<T>::CompareValuePtr::operator()(const T* a, const T* b) const
            {
                Value vb(*b);
                Value va(*a);
                bool const negative = Impl::CompareFunct(Vm, Func, va, vb) < 0;
                va.Release();
                vb.Release();
                return negative;
            }

            template bool VectorBase<double>::CompareValuePtr::operator()(const double* a, const double* b) const;
        }
    }
}
}   // namespace f4m_1422bb810

// @f4 0x1422bb970
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::CompareValuePtr::operator()   as3_obj_vec_vectorbase.h:1045
namespace f4m_1422bb980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int AS3_Impl_CompareFunct(void*, void*, void*, void*);

bool VectorBase_CompareValuePtr_op_call(Object* apArg1, void* apArg2, void* apArg3)
{
    return ((AS3_Impl_CompareFunct(apArg1->m0, apArg1->m8, apArg2, apArg3)) < 0);
}
}   // namespace f4m_1422bb980

// @f4 0x1422bb990
// Scaleform::GFx::AS3::VectorBase<long>::Value2NumberCollector::operator()   as3_obj_vec_vectorbase.cpp:137
namespace f4m_1422bb9a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

template <class C1, class C2>
struct Pair
{
    C1 First;
    C2 Second;
    Pair(const C1& a, const C2& b) : First(a), Second(b) {}
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

namespace GFx { namespace AS3 {

template <class T>
class VectorBase
{
public:
    struct ArrayFunc
    {
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    struct Value2NumberCollector : ArrayFunc
    {
        ArrayDH<Pair<double, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
        virtual void operator()(unsigned long ind, const T& v);
    };
};

// src: PC_PDB_2019 0x1422bb9a0
template <class T>
void VectorBase<T>::Value2NumberCollector::operator()(unsigned long ind, const T& v)
{
    Pairs.PushBack(Pair<double, unsigned long>((double)v, ind));
}

template class VectorBase<long>;
template void VectorBase<long>::Value2NumberCollector::operator()(unsigned long, const long&);

} } }
}   // namespace f4m_1422bb9a0

// @f4 0x1422bba20
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2NumberCollector::operator()   as3_obj_vec_vectorbase.cpp:128
namespace f4m_1422bba30 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<double, unsigned long>, AllocatorDH<Pair<double, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bba30
template <>
void VectorBase<unsigned long>::Value2NumberCollector::operator()(unsigned long ind, const unsigned long& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace f4m_1422bba30

// @f4 0x1422bbab0
// Scaleform::GFx::AS3::VectorBase<double>::Value2NumberCollector::operator()   as3_obj_vec_vectorbase.cpp:119
namespace f4m_1422bbac0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<T, unsigned long>, AllocatorDH<Pair<T, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bbac0
template <>
void VectorBase<double>::Value2NumberCollector::operator()(unsigned long ind, const double& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace f4m_1422bbac0

// @f4 0x1422bbc30
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2NumberCollector::operator()   as3_obj_vec_vectorbase.cpp:94
namespace f4m_1422bbc40 {
// src: PC_PDB_2019 0x1422bbc40 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Pair)
template <class C1, class C2>
struct Pair {
    Pair(const C1& first, const C2& second) : First(first), Second(second) {}

    C1 First;
    C2 Second;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

// src: Scaleform SDK (AllocatorDH)
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source)
    {
        ::new (p) T(source);
    }
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
struct ArrayBase {
    template <class T>
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    operator bool() const { return Result; }

    bool Result;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Value)
class Value {
public:
    typedef double Number;

    CheckResult Convert2Number(Number& result) const;

    unsigned long Flags;
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase {
public:
    struct ArrayFunc {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const Value& v) = 0;
    };

    struct Value2NumberCollector : public ArrayFunc {
        virtual void operator()(unsigned long ind, const Value& v)
        {
            Value::Number num;
            if (v.Convert2Number(num))
                Pairs.PushBack(Pair<Value::Number, unsigned long>(num, ind));
        }

        ArrayDH<Pair<Value::Number, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
    };
};

template void VectorBase<Value>::Value2NumberCollector::operator()(unsigned long ind, const Value& v);

}
}
}
}   // namespace f4m_1422bbc40

// @f4 0x1422bbf00
// Scaleform::GFx::AS3::VectorBase<double>::Value2StrCollector::operator()   as3_obj_vec_vectorbase.cpp:170
namespace f4m_1422bbf10 {
// src: PC_PDB_2019 0x1422bbf10

struct ASStringNode {
    char reserved[0x18];
    int refCount;
};

extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void AS3_Value_ReleaseInternal(void* value);
extern "C" void AS3_Value_ReleaseWeakRef(void* value);

struct ASString {
    ASStringNode* node;
    ASString(ASStringNode* n) : node(n) { ++node->refCount; }
    ASString(const ASString& other) : node(other.node) { ++node->refCount; }
    ~ASString() { ASStringNode* n = node; if (--n->refCount == 0) GFx_ASStringNode_ReleaseNode(n); }
};

struct ConstStringTable {
    char reserved[0x40];
    ASStringNode emptyString;
};

struct StringManager {
    ConstStringTable* strings;
    ASString CreateEmptyString() { return ASString(&strings->emptyString); }
};

struct VmData {
    char reserved[0x208];
    StringManager stringManager;
};

struct VM {
    char reserved[0x10];
    VmData* data;
    StringManager& GetStringManager() const { return data->stringManager; }
};

extern "C" bool* AS3_Value_Convert2String(void* value, bool* ok, ASString* str);

struct CheckResult {
    bool* ok;
    operator bool() const { return *ok != 0; }
};

struct Value {
    unsigned int type;
    char reserved[4];
    void* object;
    double number;

    Value(double d) : type(4), object(nullptr), number(d) {}
    ~Value()
    {
        if (static_cast<int>(type & 0x1f) > 9)
        {
            if ((static_cast<unsigned char>(type >> 9) & 1) != 0)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    CheckResult Convert2String(ASString& str) const
    {
        bool ok;
        CheckResult r;
        r.ok = AS3_Value_Convert2String(const_cast<Value*>(this), &ok, &str);
        return r;
    }
};

struct StringIndPair {
    ASString first;
    unsigned long second;
    StringIndPair(const ASString& s, unsigned long i) : first(s), second(i) {}
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(void* pairs, void* hint, uint64_t newSize);

struct StringPairArray {
    StringIndPair* data;
    uint64_t size;
    char reserved[0x8];
    void* hint;

    void PushBack(const StringIndPair& item)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, hint, size + 1);
        StringIndPair* slot = reinterpret_cast<StringIndPair*>(reinterpret_cast<char*>(data) - 0x10) + size;
        if (slot != nullptr)
        {
            slot->first.node = item.first.node;
            ++slot->first.node->refCount;
            slot->second = item.second;
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    class ArrayFunc {
    public:
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    class Value2StrCollector : public ArrayFunc {
    public:
        Value2StrCollector(VM& vm, StringPairArray& p) : Vm(vm), Pairs(p) {}
        virtual void operator()(unsigned long ind, const T& v);
        VM& GetVM() { return Vm; }
    private:
        VM& Vm;
        StringPairArray& Pairs;
    };
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform::GFx::AS3::VectorBase<double>::Value2StrCollector::operator()(unsigned long ind, double const& v)
{
    ASString str(&GetVM().GetStringManager().strings->emptyString);
    if (!Value(v).Convert2String(str))
        return;

    Pairs.PushBack(StringIndPair(str, ind));
}
}   // namespace f4m_1422bbf10

// @f4 0x1422bc150
// Scaleform::GFx::AS3::VectorBase<long>::ValuePtrCollector::operator()   as3_obj_vec_vectorbase.h:326
namespace f4m_1422bc160 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc160(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::ValuePtrCollector::Call_1422bc160(unsigned long, const long& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc160

// @f4 0x1422bc1d0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::ValuePtrCollector::operator()   as3_obj_vec_vectorbase.h:326
namespace f4m_1422bc1e0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc1e0(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::ValuePtrCollector::Call_1422bc1e0(unsigned long, const unsigned long& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc1e0

// @f4 0x1422bc250
// Scaleform::GFx::AS3::VectorBase<double>::ValuePtrCollector::operator()   as3_obj_vec_vectorbase.h:326
namespace f4m_1422bc260 {
// src: PC_PDB_2019 0x1422bc260
// void Scaleform::GFx::AS3::VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v) (AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase
{
public:
    // Visitor over the elements of a vector.
    struct ArrayFunc
    {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    // Collects the address of every element.
    struct ValuePtrCollector : public ArrayFunc
    {
        virtual void operator()(unsigned long, const T& v);

        ArrayDH<const T*>& Ptrs;   // 08
    };
};

template <>
void VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v)
{
    Ptrs.PushBack(&v);
}

}
}
}
}   // namespace f4m_1422bc260

// @f4 0x1422bc2d0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::ValuePtrCollector::operator()   as3_obj_vec_vectorbase.h:326
namespace f4m_1422bc2e0 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T> class Ptr { public: T* pObject; };
namespace GFx { struct ASStringNode; }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc2e0(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::ValuePtrCollector::Call_1422bc2e0(unsigned long, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc2e0

// @f4 0x1422bc350
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ValuePtrCollector::operator()   as3_obj_vec_vectorbase.h:326
namespace f4m_1422bc360 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint8_t unk00[0x20]; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call_1422bc360(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ValuePtrCollector::Call_1422bc360(unsigned long, const Scaleform::GFx::AS3::Value& v) {
    Pairs->PushBack(&v);
}
}   // namespace f4m_1422bc360

// @f4 0x1422bc3d0
// Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>::`scalar deleting destructor'
namespace f4m_1422bc3e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad[0x18];
    uint32_t RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

} // namespace GFx

template <typename T1, typename T2>
struct Pair {
    T1 First;
    T2 Second;
};

} // namespace Scaleform

void FreeDefaultAlignedAllocation(void* ptr);

void* Scaleform_Pair_scalar_deleting_destructor(Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>* self, unsigned int flags) {
    Scaleform::GFx::ASStringNode* node = self->First.pNode;
    if (--node->RefCount == 0) {
        node->ReleaseNode();
    }
    if ((flags & 1) != 0) {
        FreeDefaultAlignedAllocation(self);
    }
    return self;
}
}   // namespace f4m_1422bc3e0

// @f4 0x1422bc410
// Scaleform::GFx::AS3::VectorBase<long>::`scalar deleting destructor'
namespace f4m_1422bc420 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc420

// @f4 0x1422bc460
// Scaleform::GFx::AS3::VectorBase<unsigned long>::`scalar deleting destructor'
namespace f4m_1422bc470 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor_2(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc470

// @f4 0x1422bc4b0
// Scaleform::GFx::AS3::VectorBase<double>::`scalar deleting destructor'
namespace f4m_1422bc4c0 {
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
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void op_delete(void*);

void* AS3_VectorBase_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc4c0

// @f4 0x1422bc500
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::`scalar deleting destructor'
namespace f4m_1422bc510 {
void op_delete(void*);
void AS3_VectorBase_dtor_4(void*, int);

void* AS3_VectorBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    AS3_VectorBase_dtor_4(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc510

// @f4 0x1422bc530
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::`scalar deleting destructor'
namespace f4m_1422bc540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142ee55f8[];
void op_delete(void*);
void Scaleform_ArrayDataBase_dtor_3(void*, int);

void* AS3_VectorBase_scalar_deleting_destructor_5(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142ee55f8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc540

// @f4 0x1422bc570
// Scaleform::GFx::AS3::ArrayBase::`scalar deleting destructor'
namespace f4m_1422bc580 {
void op_delete(void *object);

extern void *DAT_142ee55f8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *AS3_ArrayBase_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ee55f8;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1422bc580

// @f4 0x1422bc5a0
// Scaleform::GFx::AS3::VectorBase<long>::ArrayFunc::`scalar deleting destructor'
namespace f4m_1422bc5b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ArrayFunc_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc5b0

// @f4 0x1422bc5d0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::ArrayFunc::`scalar deleting destructor'
namespace f4m_1422bc5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ArrayFunc_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc5e0

// @f4 0x1422bc600
// Scaleform::GFx::AS3::VectorBase<double>::ArrayFunc::`scalar deleting destructor'
namespace f4m_1422bc610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ArrayFunc_scalar_deleting_destructor_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc610

// @f4 0x1422bc630
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::ArrayFunc::`scalar deleting destructor'
namespace f4m_1422bc640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void op_delete(Object*, unsigned char);

void* VectorBase_ArrayFunc_scalar_deleting_destructor_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc640

// @f4 0x1422bc660
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ArrayFunc::`scalar deleting destructor'
namespace f4m_1422bc670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void op_delete(Object*, unsigned char);

void* VectorBase_ArrayFunc_scalar_deleting_destructor_5(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc670

// @f4 0x1422bc690
// Scaleform::GFx::AS3::VectorBase<long>::Value2NumberCollector::`scalar deleting destructor'
namespace f4m_1422bc6a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2NumberCollector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc6a0

// @f4 0x1422bc6c0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2NumberCollector::`scalar deleting destructor'
namespace f4m_1422bc6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2NumberCollector_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc6d0

// @f4 0x1422bc6f0
// Scaleform::GFx::AS3::VectorBase<double>::Value2NumberCollector::`scalar deleting destructor'
namespace f4m_1422bc700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2NumberCollector_scalar_deleting_destructor_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc700

// @f4 0x1422bc720
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Value2NumberCollector::`scalar deleting destructor'
namespace f4m_1422bc730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2NumberCollector_scalar_deleting_destructor_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc730

// @f4 0x1422bc750
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2NumberCollector::`scalar deleting destructor'
namespace f4m_1422bc760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2NumberCollector_scalar_deleting_destructor_5(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc760

// @f4 0x1422bc780
// Scaleform::GFx::AS3::VectorBase<long>::Value2StrCollector::`scalar deleting destructor'
namespace f4m_1422bc790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2StrCollector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc790

// @f4 0x1422bc7b0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2StrCollector::`scalar deleting destructor'
namespace f4m_1422bc7c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2StrCollector_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc7c0

// @f4 0x1422bc7e0
// Scaleform::GFx::AS3::VectorBase<double>::Value2StrCollector::`scalar deleting destructor'
namespace f4m_1422bc7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2StrCollector_scalar_deleting_destructor_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc7f0

// @f4 0x1422bc810
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Value2StrCollector::`scalar deleting destructor'
namespace f4m_1422bc820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2StrCollector_scalar_deleting_destructor_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc820

// @f4 0x1422bc840
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2StrCollector::`scalar deleting destructor'
namespace f4m_1422bc850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void op_delete(Object*, unsigned char);

void* VectorBase_Value2StrCollector_scalar_deleting_destructor_5(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc850

// @f4 0x1422bc870
// Scaleform::GFx::AS3::VectorBase<long>::ValuePtrCollector::`scalar deleting destructor'
namespace f4m_1422bc880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62e8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ValuePtrCollector_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62e8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc880

// @f4 0x1422bc8a0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::ValuePtrCollector::`scalar deleting destructor'
namespace f4m_1422bc8b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62c8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ValuePtrCollector_scalar_deleting_destructor_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62c8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc8b0

// @f4 0x1422bc8d0
// Scaleform::GFx::AS3::VectorBase<double>::ValuePtrCollector::`scalar deleting destructor'
namespace f4m_1422bc8e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee62a8[];
void op_delete(Object*, unsigned char);

void* VectorBase_ValuePtrCollector_scalar_deleting_destructor_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee62a8;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc8e0

// @f4 0x1422bc900
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::ValuePtrCollector::`scalar deleting destructor'
namespace f4m_1422bc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6288[];
void op_delete(Object*, unsigned char);

void* VectorBase_ValuePtrCollector_scalar_deleting_destructor_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6288;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc910

// @f4 0x1422bc930
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ValuePtrCollector::`scalar deleting destructor'
namespace f4m_1422bc940 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6268[];
void op_delete(Object*, unsigned char);

void* VectorBase_ValuePtrCollector_scalar_deleting_destructor_5(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee6268;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422bc940

// @f4 0x1422bc960
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector::`scalar deleting destructor'
namespace f4m_1422bc970 {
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

Traits* target_1422bc970(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422bc970

// @f4 0x1422bc9d0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::`scalar deleting destructor'
namespace f4m_1422bc9e0 {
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

void* fl_vec_Vector_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bc9e0

// @f4 0x1422bca10
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bca20 {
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

Traits* target_1422bca20(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422bca20

// @f4 0x1422bca80
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bca90 {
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

void* fl_vec_Vector_String_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bca90

// @f4 0x1422bcac0
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bcad0 {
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

void* fl_vec_Vector_String_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcad0

// @f4 0x1422bcb00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::`scalar deleting destructor'
namespace f4m_1422bcb10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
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
void AS3_Instance_dtor(void*);
void AS3_VectorBase_dtor_4(void*, int);

void* fl_vec_Vector_String_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    AS3_VectorBase_dtor_4(&apArg1->m40, apArg2);
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcb10

// @f4 0x1422bcb50
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcb60 {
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

Traits* target_1422bcb60(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422bcb60

// @f4 0x1422bcbc0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcbd0 {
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

void* fl_vec_Vector_double_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcbd0

// @f4 0x1422bcc00
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcc10 {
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

void* fl_vec_Vector_double_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcc10

// @f4 0x1422bcc40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::`scalar deleting destructor'
namespace f4m_1422bcc50 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void* fl_vec_Vector_double_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcc50

// @f4 0x1422bcca0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bccb0 {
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

Traits* target_1422bccb0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422bccb0

// @f4 0x1422bcd10
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bcd20 {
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

void* fl_vec_Vector_int_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcd20

// @f4 0x1422bcd50
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bcd60 {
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

void* fl_vec_Vector_int_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcd60

// @f4 0x1422bcd90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::`scalar deleting destructor'
namespace f4m_1422bcda0 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void* fl_vec_Vector_int_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcda0

// @f4 0x1422bcdf0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce00 {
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
void fl_vec_Vector_object_dtor_2(void*, int);

void* fl_vec_Vector_object_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    fl_vec_Vector_object_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce00

// @f4 0x1422bce30
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce40 {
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

void* fl_vec_Vector_object_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce40

// @f4 0x1422bce70
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bce80 {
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
void InstanceTraits_RTraits_dtor(void*, int);

void* fl_vec_Vector_object_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_RTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bce80

// @f4 0x1422bceb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::`scalar deleting destructor'
namespace f4m_1422bcec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    unsigned char m58; // +0x58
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
extern unsigned char DAT_142ee55f8[];
void Scaleform_ArrayDataBase_dtor_3(void*, int);
void AS3_Instance_dtor(void*);

void* fl_vec_Vector_object_scalar_deleting_destructor_4(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_3(&apArg1->m58, apArg2);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcec0

// @f4 0x1422bcf00
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bcf10 {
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

Traits* target_1422bcf10(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422bcf10

// @f4 0x1422bcf70
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bcf80 {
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

void* fl_vec_Vector_uint_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcf80

// @f4 0x1422bcfb0
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bcfc0 {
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

void* fl_vec_Vector_uint_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bcfc0

// @f4 0x1422bcff0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::`scalar deleting destructor'
namespace f4m_1422bd000 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee55f8[];
void AS3_Instance_dtor(void*);

void* fl_vec_Vector_uint_scalar_deleting_destructor_3(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bd000

// @f4 0x1422bd050
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3Constructor   as3_obj_vec_vector_string.cpp:295
namespace f4m_1422bd060 {
namespace Scaleform
{
template<class T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<Ptr<ASStringNode> > V;
};

// src: PC_PDB_2019 0x1422bd060
void Vector_String::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd060

// @f4 0x1422bd0c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3Constructor   as3_obj_vec_vector_double.cpp:295
namespace f4m_1422bd0d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422bd0d0
void Vector_double::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd0d0

// @f4 0x1422bd130
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3Constructor   as3_obj_vec_vector_int.cpp:295
namespace f4m_1422bd140 {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422bd140
void Vector_int::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd140

// @f4 0x1422bd210
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3Constructor   as3_obj_vec_vector_object.cpp:296
namespace f4m_1422bd220 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(unsigned __int64 newSize);
    void* pData;
    bool Fixed;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x38];
};
}
namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    VectorBase<Value> V;    // 0x40
};

// src: PC_PDB_2019 0x1422bd220
void Vector_object::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length).Result)
            return;
        if (!V.Resize(length).Result)
            return;
    }
    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}

}}}}}
}   // namespace f4m_1422bd220

// @f4 0x1422bd280
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3Constructor   as3_obj_vec_vector_uint.cpp:295
namespace f4m_1422bd290 {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<unsigned long> V;
};

// src: PC_PDB_2019 0x1422bd290
void Vector_uint::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd290

// @f4 0x1422bd360
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat   as3_obj_vec_vector_string.cpp:232
namespace f4m_1422bd370 {
// src: REASONED 0x1422bd370 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd370

// @f4 0x1422bd380
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat   as3_obj_vec_vector_double.cpp:232
namespace f4m_1422bd390 {
// src: REASONED 0x1422bd390 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd390

// @f4 0x1422bd3a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat   as3_obj_vec_vector_int.cpp:232
namespace f4m_1422bd3b0 {
// src: REASONED 0x1422bd3b0 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3b0

// @f4 0x1422bd3c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3concat   as3_obj_vec_vector_object.cpp:233
namespace f4m_1422bd3d0 {
void AS3_VectorBase_Concat(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_object_AS3concat(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Concat((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd3d0

// @f4 0x1422bd3e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat   as3_obj_vec_vector_uint.cpp:232
namespace f4m_1422bd3f0 {
// src: PC_PDB_2019 0x1422bd3f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3f0

// @f4 0x1422bd400
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3every   as3_obj_vec_vector_string.cpp:193
namespace f4m_1422bd410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_String_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd410

// @f4 0x1422bd430
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3every   as3_obj_vec_vector_double.cpp:193
namespace f4m_1422bd440 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_double_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd440

// @f4 0x1422bd460
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3every   as3_obj_vec_vector_int.cpp:193
namespace f4m_1422bd470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_int_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd470

// @f4 0x1422bd490
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3every   as3_obj_vec_vector_object.cpp:194
namespace f4m_1422bd4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_object_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4a0

// @f4 0x1422bd4c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3every   as3_obj_vec_vector_uint.cpp:193
namespace f4m_1422bd4d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Every(void*, void*, void*, void*);

void fl_vec_Vector_uint_AS3every(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Every(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4d0

// @f4 0x1422bd4f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3filter   as3_obj_vec_vector_string.cpp:238
namespace f4m_1422bd500 {
void AS3_VectorBase_Filter(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_String_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Filter((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd500

// @f4 0x1422bd510
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3filter   as3_obj_vec_vector_double.cpp:238
namespace f4m_1422bd520 {
void AS3_VectorBase_Filter_2(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_double_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Filter_2((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd520

// @f4 0x1422bd530
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter   as3_obj_vec_vector_int.cpp:238
namespace f4m_1422bd540 {
// src: REASONED 0x1422bd540 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3filter(SPtr<Vector_int>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter(
    SPtr<Vector_int>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd540

// @f4 0x1422bd550
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter   as3_obj_vec_vector_object.cpp:239
namespace f4m_1422bd560 {
// src: REASONED 0x1422bd560 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3filter(SPtr<Vector_object>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Value> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter(
    SPtr<Vector_object>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd560

// @f4 0x1422bd570
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter   as3_obj_vec_vector_uint.cpp:238
namespace f4m_1422bd580 {
// src: PC_PDB_2019 0x1422bd580

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3filter(SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter(
    SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd580

// @f4 0x1422bd590
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3forEach   as3_obj_vec_vector_string.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5a0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_String_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5a0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3forEach   as3_obj_vec_vector_double.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5c0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_double_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5c0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3forEach   as3_obj_vec_vector_int.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5e0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_int_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5e0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3forEach   as3_obj_vec_vector_object.cpp:200
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd600 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_object_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd600
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd610
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3forEach   as3_obj_vec_vector_uint.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd620 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void fl_vec_Vector_uint_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd620
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd630
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3indexOf   as3_obj_vec_vector_string.cpp:281
namespace f4m_1422bd640 {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd640
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    v2 = (uint64_t)(from < 0 ? from + *(int *)(self + 0x60) : from);
    if (v2 < *(uint32_t *)(self + 0x60)) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB_1422bd68c;
            }
            v2 = v2 + 1;
            v3 = v3 + 1;
        } while (v2 < *(uint32_t *)(self + 0x60));
    }
    *a1 = -1;
LAB_1422bd68c:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace f4m_1422bd640

// @f4 0x1422bd6a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3indexOf   as3_obj_vec_vector_double.cpp:281
namespace f4m_1422bd6b0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void indexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::indexOf(SInt32& result, double value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd6b0

// @f4 0x1422bd6f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3indexOf   as3_obj_vec_vector_int.cpp:281
namespace f4m_1422bd700 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void indexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::indexOf(SInt32& result, SInt32 value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd700

// @f4 0x1422bd730
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3indexOf   as3_obj_vec_vector_object.cpp:282
namespace f4m_1422bd740 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_IndexOf(void*);

void fl_vec_Vector_object_AS3indexOf(Object* apArg1)
{
    AS3_VectorBase_IndexOf(&apArg1->m40);
}
}   // namespace f4m_1422bd740

// @f4 0x1422bd740
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3indexOf   as3_obj_vec_vector_uint.cpp:281
namespace f4m_1422bd750 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void indexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::indexOf(SInt32& result, UInt32 value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd750

// @f4 0x1422bd780
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3join   as3_obj_vec_vector_string.cpp:187
namespace f4m_1422bd790 {
struct RefCounted_1422b9bd0;

struct RefCounted_1422bd790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd790
{
    RefCounted_1422bd790* ptr;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);

RefCounted_1422bd790** AS3_ArrayBase_ToString(void* self, RefCounted_1422bd790** out);

void fl_vec_Vector_String_AS3join(void* self, Holder_1422bd790* holder)
{
    RefCounted_1422bd790* temp;
    RefCounted_1422bd790** result = AS3_ArrayBase_ToString((char*)self + 0x40, &temp);
    RefCounted_1422bd790* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd790* previous = holder->ptr;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)previous);

    RefCounted_1422bd790* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422b9bd0*)old);
}
}   // namespace f4m_1422bd790

// @f4 0x1422bd7d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3join   as3_obj_vec_vector_double.cpp:187
namespace f4m_1422bd7e0 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd7e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd7e0
{
    RefCounted_1422bd7e0* ptr;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
RefCounted_1422bd790** AS3_ArrayBase_ToString(void*, RefCounted_1422bd790**);

void fl_vec_Vector_double_AS3join(void* self, Holder_1422bd7e0* holder)
{
    RefCounted_1422bd7e0* temp;
    RefCounted_1422bd7e0** result = reinterpret_cast<RefCounted_1422bd7e0**>(AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd7e0* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd7e0* previous = holder->ptr;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd7e0* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd7e0

// @f4 0x1422bd820
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3join   as3_obj_vec_vector_int.cpp:187
namespace f4m_1422bd830 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd830
{
    RefCounted_1422bd830* ptr;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
RefCounted_1422bd790** AS3_ArrayBase_ToString(void*, RefCounted_1422bd790**);

void fl_vec_Vector_int_AS3join(void* self, Holder_1422bd830* holder)
{
    RefCounted_1422bd830* temp;
    RefCounted_1422bd830** result = reinterpret_cast<RefCounted_1422bd830**>(AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd830* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd830* previous = holder->ptr;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd830* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd830

// @f4 0x1422bd870
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3join   as3_obj_vec_vector_object.cpp:188
namespace f4m_1422bd880 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd880
{
    RefCounted_1422bd880* ptr;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1422b9bd0*);
RefCounted_1422bd790** AS3_ArrayBase_ToString(void*, RefCounted_1422bd790**);

void fl_vec_Vector_object_AS3join(void* self, Holder_1422bd880* holder)
{
    RefCounted_1422bd880* temp;
    RefCounted_1422bd880** result = reinterpret_cast<RefCounted_1422bd880**>(AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd880* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd880* previous = holder->ptr;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd880* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd880

// @f4 0x1422bd8c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3join   as3_obj_vec_vector_uint.cpp:187
namespace f4m_1422bd8d0 {
struct ASStringNode_2bd8d0
{
    uint8_t pad00[0x18];
    int refCount;
};

struct ASString
{
    ASStringNode_2bd8d0* node;
};

struct ArrayBase
{
};

struct Vector_uint
{
    uint8_t pad00[0x40];
    ArrayBase V;

    void AS3join(ASString& result, const ASString& separator);
};

extern "C" ASString* AS3_ArrayBase_ToString(const ArrayBase* self, ASString* result, const ASString& separator);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode_2bd8d0* node);

// src: PC_PDB_2019 0x1422bd8d0
void Vector_uint::AS3join(ASString& result, const ASString& separator)
{
    ASString temporary;
    ASString* value = AS3_ArrayBase_ToString(&V, &temporary, separator);
    ASStringNode_2bd8d0* node = value->node;
    ++node->refCount;

    ASStringNode_2bd8d0* previous = result.node;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    result.node = node;

    ASStringNode_2bd8d0* oldTemporary = temporary.node;
    if (--oldTemporary->refCount == 0)
        GFx_ASStringNode_ReleaseNode(oldTemporary);
}
}   // namespace f4m_1422bd8d0

// @f4 0x1422bd910
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3lastIndexOf   as3_obj_vec_vector_string.cpp:287
namespace f4m_1422bd920 {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd920
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    int64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    if (from < 0) {
        from = from + *(int *)(self + 0x60);
    }
    v2 = (uint64_t)*(uint32_t *)(self + 0x60) - 1;
    if ((int64_t)from < (int64_t)((uint64_t)*(uint32_t *)(self + 0x60) - 1)) {
        v2 = (int64_t)from;
    }
    if (v2 >= 0) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB_1422bd974;
            }
            v2 = v2 + -1;
            v3 = v3 + -1;
        } while (v2 >= 0);
    }
    *a1 = -1;
LAB_1422bd974:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace f4m_1422bd920

// @f4 0x1422bd990
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3lastIndexOf   as3_obj_vec_vector_double.cpp:287
namespace f4m_1422bd9a0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void lastIndexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<double> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::lastIndexOf(SInt32& result, double value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bd9a0

// @f4 0x1422bd9e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3lastIndexOf   as3_obj_vec_vector_int.cpp:287
namespace f4m_1422bd9f0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void lastIndexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<SInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::lastIndexOf(SInt32& result, SInt32 value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bd9f0

// @f4 0x1422bda30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3lastIndexOf   as3_obj_vec_vector_object.cpp:288
namespace f4m_1422bda40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_LastIndexOf(void*);

void fl_vec_Vector_object_AS3lastIndexOf(Object* apArg1)
{
    AS3_VectorBase_LastIndexOf(&apArg1->m40);
}
}   // namespace f4m_1422bda40

// @f4 0x1422bda40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3lastIndexOf   as3_obj_vec_vector_uint.cpp:287
namespace f4m_1422bda50 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void lastIndexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<UInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::lastIndexOf(SInt32& result, UInt32 value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bda50

// @f4 0x1422bda90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3map   as3_obj_vec_vector_string.cpp:206
namespace f4m_1422bdaa0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Map(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422bdaa0
void fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Map((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422bdaa0

// @f4 0x1422bdab0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map   as3_obj_vec_vector_double.cpp:206
namespace f4m_1422bdac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_double>& result, const Value& mapper, const Value& thisObj);

    VectorBase<double> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdac0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdac0

// @f4 0x1422bdad0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map   as3_obj_vec_vector_int.cpp:206
namespace f4m_1422bdae0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_int : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_int>& result, const Value& mapper, const Value& thisObj);

    VectorBase<long> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdae0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdae0

// @f4 0x1422bdaf0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map   as3_obj_vec_vector_object.cpp:207
namespace f4m_1422bdb00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_object>& result, const Value& mapper, const Value& thisObj);

    VectorBase<Value> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdb00
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdb00

// @f4 0x1422bdb10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3map   as3_obj_vec_vector_uint.cpp:206
namespace f4m_1422bdb20 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T> class SPtr { public: T* pObject; };
template <class T>
class VectorBase {
public:
    template <class V>
    void Map(SPtr<V>& result, const Value& func, const Value& thisObj, V* currObj);
    uint64_t data[7];
};
namespace Instances { namespace fl_vec {
class Vector_uint {
public:
    void AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    VectorBase<unsigned long> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bdb20
void Instances::fl_vec::Vector_uint::AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject) {
    V.Map(result, callback, thisObject, this);
}
}   // namespace f4m_1422bdb20

// @f4 0x1422bdb30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3pop   as3_obj_vec_vector_string.cpp:244
namespace f4m_1422bdb40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_3(void*);

void fl_vec_Vector_String_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_3(&apArg1->m40);
}
}   // namespace f4m_1422bdb40

// @f4 0x1422bdb40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3pop   as3_obj_vec_vector_double.cpp:244
namespace f4m_1422bdb50 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop(void*);

void fl_vec_Vector_double_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop(&apArg1->m40);
}
}   // namespace f4m_1422bdb50

// @f4 0x1422bdb50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3pop   as3_obj_vec_vector_int.cpp:244
namespace f4m_1422bdb60 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_4(void*);

void fl_vec_Vector_int_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_4(&apArg1->m40);
}
}   // namespace f4m_1422bdb60

// @f4 0x1422bdb60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3pop   as3_obj_vec_vector_object.cpp:245
namespace f4m_1422bdb70 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_2(void*);

void fl_vec_Vector_object_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_2(&apArg1->m40);
}
}   // namespace f4m_1422bdb70

// @f4 0x1422bdb70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3pop   as3_obj_vec_vector_uint.cpp:244
namespace f4m_1422bdb80 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Pop_5(void*);

void fl_vec_Vector_uint_AS3pop(Object* apArg1)
{
    AS3_VectorBase_Pop_5(&apArg1->m40);
}
}   // namespace f4m_1422bdb80

// @f4 0x1422bdd30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3push   as3_obj_vec_vector_object.cpp:213
namespace f4m_1422bdd40 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3push(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* AS3_Traits_GetConstructor(void* apTraits);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_VectorBase_PushBack(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422bdd40
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3push(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = AS3_Traits_GetConstructor(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    AS3_VectorBase_PushBack(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace f4m_1422bdd40

// @f4 0x1422bde60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3reverse   as3_obj_vec_vector_string.cpp:250
namespace f4m_1422bde70 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void Scaleform_Alg_ReverseArray(void*, void*);
void AS3_SPtr_SetPtr(void*, void*);

void fl_vec_Vector_String_AS3reverse(Object* apArg1, void* apArg2)
{
    Scaleform_Alg_ReverseArray(&apArg1->m58, apArg2);
    AS3_SPtr_SetPtr(apArg2, apArg1);
}
}   // namespace f4m_1422bde70

// @f4 0x1422bde90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3reverse   as3_obj_vec_vector_double.cpp:250
namespace f4m_1422bdea0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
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
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_double
{
public:
    void reverse(SPtr<fl_vec::Vector_double>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::reverse(SPtr<fl_vec::Vector_double>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdea0

// @f4 0x1422bdef0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3reverse   as3_obj_vec_vector_int.cpp:250
namespace f4m_1422bdf00 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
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
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_int
{
public:
    void reverse(SPtr<fl_vec::Vector_int>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::reverse(SPtr<fl_vec::Vector_int>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdf00

// @f4 0x1422bdf40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3reverse   as3_obj_vec_vector_object.cpp:251
namespace f4m_1422bdf50 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void Scaleform_Alg_ReverseArray_2(void*, void*);
void AS3_SPtr_SetPtr_2(void*, void*);

void fl_vec_Vector_object_AS3reverse(Object* apArg1, void* apArg2)
{
    Scaleform_Alg_ReverseArray_2(&apArg1->m58, apArg2);
    AS3_SPtr_SetPtr_2(apArg2, apArg1);
}
}   // namespace f4m_1422bdf50

// @f4 0x1422bdf70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3reverse   as3_obj_vec_vector_uint.cpp:250
namespace f4m_1422bdf80 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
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
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_uint
{
public:
    void reverse(SPtr<fl_vec::Vector_uint>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::reverse(SPtr<fl_vec::Vector_uint>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdf80

// @f4 0x1422bdfc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3shift   as3_obj_vec_vector_string.cpp:257
namespace f4m_1422bdfd0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Shift(void*);

void fl_vec_Vector_String_AS3shift(Object* apArg1)
{
    AS3_VectorBase_Shift(&apArg1->m40);
}
}   // namespace f4m_1422bdfd0

// @f4 0x1422bdfd0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3shift   as3_obj_vec_vector_double.cpp:257
namespace f4m_1422bdfe0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Shift_2(void*);

void fl_vec_Vector_double_AS3shift(Object* apArg1)
{
    AS3_VectorBase_Shift_2(&apArg1->m40);
}
}   // namespace f4m_1422bdfe0

// @f4 0x1422bdfe0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3shift   as3_obj_vec_vector_int.cpp:257
namespace f4m_1422bdff0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Shift_3(void*);

void fl_vec_Vector_int_AS3shift(Object* apArg1)
{
    AS3_VectorBase_Shift_3(&apArg1->m40);
}
}   // namespace f4m_1422bdff0

// @f4 0x1422bdff0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3shift   as3_obj_vec_vector_object.cpp:258
namespace f4m_1422be000 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Shift_4(void*);

void fl_vec_Vector_object_AS3shift(Object* apArg1)
{
    AS3_VectorBase_Shift_4(&apArg1->m40);
}
}   // namespace f4m_1422be000

// @f4 0x1422be000
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3shift   as3_obj_vec_vector_uint.cpp:257
namespace f4m_1422be010 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void AS3_VectorBase_Shift_5(void*);

void fl_vec_Vector_uint_AS3shift(Object* apArg1)
{
    AS3_VectorBase_Shift_5(&apArg1->m40);
}
}   // namespace f4m_1422be010

// @f4 0x1422be010
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3slice   as3_obj_vec_vector_string.cpp:263
namespace f4m_1422be020 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Slice(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be020
void fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Slice((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be020

// @f4 0x1422be030
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice   as3_obj_vec_vector_double.cpp:263
namespace f4m_1422be040 {
// src: REASONED 0x1422be040 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422be040

// @f4 0x1422be050
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3slice   as3_obj_vec_vector_int.cpp:263
namespace f4m_1422be060 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void AS3_VectorBase_Slice_2(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be060
void fl_vec_Vector_int_AS3slice(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    AS3_VectorBase_Slice_2((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422be060

// @f4 0x1422be070
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3slice   as3_obj_vec_vector_object.cpp:264
namespace f4m_1422be080 {
void AS3_VectorBase_Slice_3(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_object_AS3slice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Slice_3((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be080

// @f4 0x1422be090
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice   as3_obj_vec_vector_uint.cpp:263
namespace f4m_1422be0a0 {
// src: PC_PDB_2019 0x1422be0a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be0a0

// @f4 0x1422be0b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3some   as3_obj_vec_vector_string.cpp:219
namespace f4m_1422be0c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_String_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0c0

// @f4 0x1422be0e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3some   as3_obj_vec_vector_double.cpp:219
namespace f4m_1422be0f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_double_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be0f0

// @f4 0x1422be110
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3some   as3_obj_vec_vector_int.cpp:219
namespace f4m_1422be120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_int_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be120

// @f4 0x1422be140
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3some   as3_obj_vec_vector_object.cpp:220
namespace f4m_1422be150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_object_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be150

// @f4 0x1422be170
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3some   as3_obj_vec_vector_uint.cpp:219
namespace f4m_1422be180 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char AS3_ArrayBase_Some(void*, void*, void*, void*);

void fl_vec_Vector_uint_AS3some(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = AS3_ArrayBase_Some(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422be180

// @f4 0x1422be1a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3sort   as3_obj_vec_vector_string.cpp:269
namespace f4m_1422be1b0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
template <class T> class Ptr;
namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value;
template <class T> class SPtr;

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    template <class V>
    void Sort(SPtr<V>& result, const Value& compare, V& vector);
};

namespace Instances {
namespace fl_vec {

class Vector_String
{
public:
    void sort(SPtr<fl_vec::Vector_String>& result, const Value& compare);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<Ptr<ASStringNode>> elements;
};

// src: STRING "sort" (method of the ActionScript class __AS3__.vec.Vector_String)
void Vector_String::sort(SPtr<fl_vec::Vector_String>& result, const Value& compare)
{
    elements.Sort(result, compare, *this);
}

}
}
}
}
}
}   // namespace f4m_1422be1b0

// @f4 0x1422be1b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3sort   as3_obj_vec_vector_double.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1c0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_double { public: unsigned char unknown[0x40]; VectorBase<double> elements; };
}}}}}

void fl_vec_Vector_double_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1c0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3sort   as3_obj_vec_vector_int.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1d0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_int { public: unsigned char unknown[0x40]; VectorBase<long> elements; };
}}}}}

void fl_vec_Vector_int_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1d0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3sort   as3_obj_vec_vector_object.cpp:270
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1e0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_object { public: unsigned char unknown[0x40]; VectorBase<Value> elements; };
}}}}}

void fl_vec_Vector_object_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1e0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3sort   as3_obj_vec_vector_uint.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace f4m_1422be1f0 {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned char unknown[0x40]; VectorBase<unsigned long> elements; };
}}}}}

void fl_vec_Vector_uint_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>& result, const Scaleform::GFx::AS3::Value& compare)
{
    self->elements.Sort(result, compare, *self);
}
}   // namespace f4m_1422be1f0
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3splice   as3_obj_vec_vector_string.cpp:275
namespace f4m_1422be200 {
void AS3_VectorBase_Splice(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_String_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Splice((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be200

// @f4 0x1422be210
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3splice   as3_obj_vec_vector_double.cpp:275
namespace f4m_1422be220 {
void AS3_VectorBase_Splice_2(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void fl_vec_Vector_double_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    AS3_VectorBase_Splice_2((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422be220

// @f4 0x1422be230
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice   as3_obj_vec_vector_int.cpp:275
namespace f4m_1422be240 {
// src: REASONED 0x1422be240 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422be240

// @f4 0x1422be250
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice   as3_obj_vec_vector_object.cpp:276
namespace f4m_1422be260 {
// src: PC_PDB_2019 0x1422be260
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice
// Forwards the AS3 splice request to the vector base member of the instance.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        template <typename T_OBJECT>
        void Splice(Value& result, unsigned int argc, Value const* const argv, T_OBJECT& object);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void AS3splice(Value& result, unsigned int argc, Value const* const argv);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<Value> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* const argv)
{
    V.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, argc, argv, *this);
}
}   // namespace f4m_1422be260

// @f4 0x1422be270
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice   as3_obj_vec_vector_uint.cpp:275
namespace f4m_1422be280 {
// src: PC_PDB_2019 0x1422be280

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422be280

// @f4 0x1422be3b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3toLocaleString   as3_obj_vec_vector_object.cpp:182
namespace f4m_1422be3c0 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString() throw() {}
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* node = o.pNode;
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringManager
{
    char pad[0x70];
    ASString comma;     // 0x70
};

class VM
{
public:
    char pad0[0x10];
    StringManager* pStringManager;      // 0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;                            // 0x80
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits;                    // 0x28
    char pad30[0x10];
};
}

namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    void AS3toLocaleString(ASString& result);
    ArrayBase V;                        // 0x40
};

// src: PC_PDB_2019 0x1422be3c0
void Vector_object::AS3toLocaleString(ASString& result)
{
    VM& vm = *pTraits->pVM;
    result = V.ToString(vm.pStringManager->comma);
}

}}}}}
}   // namespace f4m_1422be3c0

// @f4 0x1422be470
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3toString   as3_obj_vec_vector_string.cpp:175
namespace f4m_1422be480 {
// src: reasoned 0x1422be480
struct ASStringNode_x { char pad[0x18]; int RefCount; void GFx_ASStringNode_ReleaseNode(); };
struct ASStr_x { ASStringNode_x* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASStr_x* AS3_ArrayBase_ToString(const ArrayBase_x* ab, ASStr_x* ret, const ASStr_x* sep);
struct ArrayBase_x { char b; };
struct Vec_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
};
void fl_vec_Vector_String_AS3toString(Vec_x* self, ASStr_x* result)
{
    ASStr_x tmp;
    ASStr_x* r = AS3_ArrayBase_ToString(&self->V, &tmp, (const ASStr_x*)(self->vm28->h->h + 0x70));
    ASStringNode_x* n = r->pNode;
    n->RefCount++;
    ASStringNode_x* old = result->pNode;
    if (--old->RefCount == 0) old->GFx_ASStringNode_ReleaseNode();
    result->pNode = n;
    ASStringNode_x* t = tmp.pNode;
    if (--t->RefCount == 0) t->GFx_ASStringNode_ReleaseNode();
}
}   // namespace f4m_1422be480

// @f4 0x1422be530
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3toString   as3_obj_vec_vector_int.cpp:175
namespace f4m_1422be540 {
// src: reasoned 0x1422be540
struct ASStringNode_x { char pad[0x18]; int RefCount; void GFx_ASStringNode_ReleaseNode(); };
struct ASStr_x { ASStringNode_x* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASStr_x* AS3_ArrayBase_ToString(const ArrayBase_x* ab, ASStr_x* ret, const ASStr_x* sep);
struct ArrayBase_x { char b; };
struct Vec_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
};
void fl_vec_Vector_int_AS3toString(Vec_x* self, ASStr_x* result)
{
    ASStr_x tmp;
    ASStr_x* r = AS3_ArrayBase_ToString(&self->V, &tmp, (const ASStr_x*)(self->vm28->h->h + 0x70));
    ASStringNode_x* n = r->pNode;
    n->RefCount++;
    ASStringNode_x* old = result->pNode;
    if (--old->RefCount == 0) old->GFx_ASStringNode_ReleaseNode();
    result->pNode = n;
    ASStringNode_x* t = tmp.pNode;
    if (--t->RefCount == 0) t->GFx_ASStringNode_ReleaseNode();
}
}   // namespace f4m_1422be540

// @f4 0x1422be5f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3toString   as3_obj_vec_vector_uint.cpp:175
namespace f4m_1422be600 {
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
    ASString(const ASString& other) throw() : pNode(other.pNode) { ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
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

struct StringManager { char pad[0x70]; ASString Comma; };
struct VMImpl { char pad[0x10]; StringManager* pStringManager; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

template <class T>
class VectorBase : public ArrayBase { };

namespace Instances {

class Object
{
public:
    char pad[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x10];
};

namespace fl_vec {

class Vector_uint : public Object
{
public:
    VectorBase<unsigned long> V;        // 0x40
    char pad[0x38];
    void AS3toString(ASString& result) throw();
};

// src: PC_PDB_2019 0x1422be600
void Vector_uint::AS3toString(ASString& result) throw()
{
    result = V.ToString(pTraits->pVM->pStringManager->Comma);
}

} } } } }
}   // namespace f4m_1422be600

// @f4 0x1422be6e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3unshift   as3_obj_vec_vector_double.cpp:225
namespace f4m_1422be6f0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
}}}
void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v);   // Value::ReleaseInternal (unnamed)
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class Traits; }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kSNodeIDX, kThunk, kVTableInd, kThunkFunction, kKindMask = 0x1f };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        double VNumber;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void SetUInt32(uint32_t v) {
        Release();
        SetKind(kUInt);
        value = V(v);
    }
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
class VM {
public:
    const ClassTraits::Traits& GetClassTraitsNumber() const { return *TraitsNumber; }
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
    ClassTraits::Traits* TraitsNumber;   // 1f8
};
class Traits {
public:
    VM& GetVM() const { return *pVM; }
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
    VM* pVM;   // 80
};
template <class T>
class VectorBase {
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);
    size_t GetSize() const { return Size; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    T* Data;       // 18
    size_t Size;   // 20
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return pTraits->GetVM(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_double : public Object {
public:
    void AS3unshift(Value& result, unsigned argc, const Value* const argv);
    VectorBase<double> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be6f0
void Vector_double::AS3unshift(Value& result, unsigned argc, const Value* const argv) {
    V.Unshift(argc, argv, GetVM().GetClassTraitsNumber());
    result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
}
}   // namespace f4m_1422be6f0

// @f4 0x1422be770
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3unshift   as3_obj_vec_vector_int.cpp:225
namespace f4m_1422be780 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    namespace ClassTraits
    {
        class Traits;
    }

    class Value
    {
    public:
        union VU
        {
            uint32_t VUInt;
            struct
            {
                void* first;
                void* second;
            } VS;
        };

        union
        {
            uint32_t Flags;
            struct
            {
                uint32_t kind : 5;
                uint32_t unused : 4;
                uint32_t weakRef : 1;
                uint32_t rest : 22;
            } bits;
        };
        uint64_t Bonus;
        VU value;

        int GetKind() const { return bits.kind; }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return bits.weakRef != 0; }

        void Release()
        {
            if (IsRefCounted())
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    AS3_Value_ReleaseInternal();
            }
        }

        void SetUInt32(uint32_t v)
        {
            Release();
            Flags = (Flags & ~0x1cu) | 3;
            VU number;
            number.VUInt = v;
            value = number;
        }

    private:
        void ReleaseWeakRef();
        void AS3_Value_ReleaseInternal();
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        void* unk10;
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        void* pHeap;

        uint64_t GetSize() const { return Size; }
        void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& traits);
    };

    class VM;

    // The class traits for int live at +0x200 in the VM.
    inline const ClassTraits::Traits& GetClassTraitsSInt(const VM& vm)
    {
        return **reinterpret_cast<ClassTraits::Traits* const*>(reinterpret_cast<const char*>(&vm) + 0x200);
    }

    class Traits
    {
    public:
        const void* const* vtable;

        // The owning VM is stored at +0x80.
        VM& GetVM() const { return **reinterpret_cast<VM* const*>(reinterpret_cast<const char*>(this) + 0x80); }
    };

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        Traits* pTraits;
        void* unk30;
        void* unk38;

        VM& GetVM() const { return pTraits->GetVM(); }
    };
}

namespace fl_vec
{
    class Vector_int : public fl::Object
    {
    public:
        VectorBase<long> V;

        void AS3unshift(Value& result, unsigned int argc, const Value* const argv);
    };

    // Inserts the arguments at the front of the vector and returns the new length.
    // src: PC_PDB_2019 0x1422be780
    void Vector_int::AS3unshift(Value& result, unsigned int argc, const Value* const argv)
    {
        V.Unshift(argc, argv, GetClassTraitsSInt(GetVM()));
        result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
    }
}
}
}
}
}
}   // namespace f4m_1422be780

// @f4 0x1422be800
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3unshift   as3_obj_vec_vector_object.cpp:226
namespace f4m_1422be810 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* AS3_Traits_GetConstructor(void* apTraits);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_VectorBase_Unshift(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422be810
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3unshift(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = AS3_Traits_GetConstructor(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    AS3_VectorBase_Unshift(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace f4m_1422be810

// @f4 0x1422be970
// Scaleform::GFx::AS3::VectorBase<long>::Append   as3_obj_vec_vectorbase.h:362
namespace f4m_1422be980 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422be980
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<long>::Append(const VectorBase<long>& other);

} } }
}   // namespace f4m_1422be980

// @f4 0x1422bef30
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Append   as3_obj_vec_vectorbase.h:362
namespace f4m_1422bef40 {
namespace Scaleform {

namespace GFx { struct ASStringNode; }

template <class T>
class Ptr
{
public:
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->RefCount++;
        pObject = other.pObject;
    }

    T* pObject;
};

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            new (slot) T(val);
    }
};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422bef40
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<Ptr<ASStringNode> >::Append(const VectorBase<Ptr<ASStringNode> >& other);

} } }
}   // namespace f4m_1422bef40

// @f4 0x1422bf400
// Scaleform::GFx::AS3::ArrayBase::Append   as3_obj_vec_vectorbase.cpp:362
namespace f4m_1422bf410 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: Type and ReleaseNode from the symbol map. Fields describe string storage and ownership.
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    void Release() // src: PC_PDB_2019 0x1420c65c0
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode; // src: The string owns a reference to its interned node.
};

namespace AS3
{
class Object;
class Namespace;

namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

// src: PC_PDB_2019 Value layout. Union alternatives describe the stored references and scalar values.
class Value
{
    union Extra
    {
        Object* Closure;
        Namespace* Ns;
    };

    union VU
    {
        double Number;
        Object* Obj;
        ASStringNode* Str;
        struct
        {
            void* Method;
            Object* Receiver;
        } Callable;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    enum ErrorID
    {
        kCheckTypeFailedError = 1034, // src: AS3 type coercion error number.
        kVectorFixedError = 1126     // src: AS3 fixed vector length error number.
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;      // src: The constructor receives the error identifier.
        ASString Message; // src: The error owns its formatted message.
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d87c0
    // Q14: The error is reported through the VM without unwinding.
    void ThrowUninitializedError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d8800
};

// src: CheckResult is the return type of the ArrayBase validation methods.
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result; // src: The value records whether validation succeeded.
};

// src: PC_PDB_2019 ArrayBase layout and VectorBase virtual overrides.
class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long index, Value& value) const = 0;
    virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

    void Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    virtual void PushBackValueUnsafe(const Value& value) = 0;

public:
    bool CanChangeLength() const;
    bool CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

private:
    bool Fixed;
    VM& VMRef;
};

// src: Reports whether changing the vector length is allowed.
inline bool ArrayBase::CanChangeLength() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::kVectorFixedError, vm));
    }
    return !Fixed;
}

// src: Validates all arguments against the vector's element type.
__forceinline bool ArrayBase::CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
{
    for (unsigned int index = 0; index < argc; ++index)
    {
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[index])))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::kCheckTypeFailedError, vm));
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x1422bf410
void ArrayBase::Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CanChangeLength() && CheckResult(CheckArgumentTypes(argc, argv, tr)))
    {
        const Value* arg = argv;
        for (size_t remaining = argc; remaining != 0; --remaining, ++arg)
            PushBackValueUnsafe(*arg);
    }
}
}
}
}
}   // namespace f4m_1422bf410

// @f4 0x1422bf5f0
// Scaleform::GFx::AS3::ArrayBase::AppendCoerce   as3_obj_vec_vectorbase.cpp:397
namespace f4m_1422bf600 {
struct Value_1422bf600
{
    uint32_t flags;
    uint64_t data;
    uint64_t unk10;
    uint64_t unk18;
};

struct ErrorNode_1422bf600
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Error_1422bf600
{
    void* unk00;
    ErrorNode_1422bf600* node;
};

struct VM_1422bf600
{
};

Error_1422bf600* VM_Error_ctor(Error_1422bf600* error, uint32_t id, VM_1422bf600& vm);
void AS3_VM_ThrowRangeError(VM_1422bf600* vm, const Error_1422bf600* error);
void AS3_VM_ThrowTypeError(VM_1422bf600* vm, const Error_1422bf600* error);
void GFx_ASStringNode_ReleaseNode(ErrorNode_1422bf600* node);
void AS3_Value_ReleaseWeakRef(Value_1422bf600* value);
void AS3_Value_ReleaseInternal(Value_1422bf600* value);

static inline void ReleaseValue_1422bf600(Value_1422bf600* value)
{
    uint32_t flags = value->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

struct Array_1422bf600
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(Value_1422bf600* value) = 0;

    bool fixed;
    VM_1422bf600* vm;
};

struct SourceArray_1422bf600
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(uint32_t index, Value_1422bf600* value) = 0;
};

struct Coercer_1422bf600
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
    virtual bool unk58(const Value_1422bf600* input, Value_1422bf600* output) = 0;
};

// src: PC_PDB_2019 0x1422bf600
void AS3_ArrayBase_AppendCoerce(Array_1422bf600* arr, SourceArray_1422bf600* tr, Coercer_1422bf600* coercer)
{
    if (arr->fixed)
    {
        VM_1422bf600* vm = arr->vm;
        Error_1422bf600 error;
        AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&error, 0x466, *vm));
        ErrorNode_1422bf600* node = error.node;
        if (--node->refCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }
    if (!arr->fixed)
    {
        uint32_t count = tr->unk08();
        uint32_t index = 0;
        while (index < count)
        {
            Value_1422bf600 r;
            Value_1422bf600 v;
            r.flags = 0;
            r.data = 0;
            v.flags = 0;
            v.data = 0;
            tr->unk18(index, &v);
            if (!coercer->unk58(&v, &r))
            {
                VM_1422bf600* vm = arr->vm;
                Error_1422bf600 error;
                AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&error, 0x40a, *vm));
                ErrorNode_1422bf600* node = error.node;
                if (--node->refCount == 0)
                    GFx_ASStringNode_ReleaseNode(node);
                ReleaseValue_1422bf600(&v);
                ReleaseValue_1422bf600(&r);
                return;
            }
            arr->unk20(&r);
            ReleaseValue_1422bf600(&v);
            ReleaseValue_1422bf600(&r);
            ++index;
        }
    }
}
}   // namespace f4m_1422bf600

// @f4 0x1422bf920
// Scaleform::GFx::AS3::ArrayBase::AppendCoerce   as3_obj_vec_vectorbase.cpp:416
namespace f4m_1422bf930 {
// src: PC_PDB_2019 0x1422bf930 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers, template arguments)
namespace Scaleform
{
    template <class T> class Ptr;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class VM;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinTraitsType
            {
                Traits_Vector_object = 11
            };

            // src: PDB 1.10.155 (members, GetTraitsType, IsClassTraits)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }

                uint8_t unknown000[0x70];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };

                namespace fl
                {
                    class Array : public Traits
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public Traits
                    {
                    };

                    class Vector_uint : public Traits
                    {
                    };

                    class Vector_double : public Traits
                    {
                    };

                    class Vector_String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Object* GetObject() const { return value.VS._1.VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, class traits getters, IsException)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;

                const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
                const ClassTraits::fl_vec::Vector_int& GetClassTraitsVectorSInt() const { return *TraitsVector_int; }
                const ClassTraits::fl_vec::Vector_uint& GetClassTraitsVectorUInt() const { return *TraitsVector_uint; }
                const ClassTraits::fl_vec::Vector_double& GetClassTraitsVectorNumber() const { return *TraitsVector_Number; }
                const ClassTraits::fl_vec::Vector_String& GetClassTraitsVectorString() const { return *TraitsVector_String; }

                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x16f];
                SPtr<ClassTraits::fl::Array> TraitsArray;
                uint8_t unknown220[0x18];
                SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
                SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
                SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
                SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (slot, members, GetVM, AppendCoerce)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }

                bool AppendCoerce(const Value& value, const ClassTraits::Traits& tr);
                void AppendCoerce(const ArrayBase& other, const ClassTraits::Traits& tr);
                void AppendCoerce(const Instances::fl::Array& array, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base, size)
            template <class T>
            class VectorBase : public ArrayBase
            {
                uint8_t unknown018[0x20];
            };

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member V, GetArrayBase)
                    class Vector_int : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<long> V;
                    };

                    class Vector_uint : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<unsigned long> V;
                    };

                    class Vector_double : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<double> V;
                    };

                    class Vector_String : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Ptr<ASStringNode> > V;
                    };

                    class Vector_object : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Value> V;
                    };
                }
            }

            bool ArrayBase::AppendCoerce(const Value& value, const ClassTraits::Traits& tr)
            {
                VM& vm = GetVM();
                const ClassTraits::Traits& valueTraits = vm.GetClassTraits(value);

                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsArray()))
                {
                    // the value is an Array
                    AppendCoerce(*static_cast<Instances::fl::Array*>(value.GetObject()), tr);
                    return !GetVM().IsException();
                }

                // the value is one of the vectors
                const ArrayBase* source = 0;
                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorSInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_int*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorUInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_uint*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorNumber()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_double*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorString()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_String*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.GetTraitsType() == Traits_Vector_object && valueTraits.IsClassTraits())
                {
                    source = &static_cast<Instances::fl_vec::Vector_object*>(value.GetObject())->GetArrayBase();
                }

                if (source)
                {
                    AppendCoerce(*source, tr);
                    return !vm.IsException();
                }

                return false;
            }
        }
    }
}
}   // namespace f4m_1422bf930

// @f4 0x1422bfa90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AppendCoerce   as3_obj_vec_vector_object.h:117
namespace f4m_1422bfaa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};

Object2* AS3_Traits_GetConstructor(void*, void*);
void AS3_ArrayBase_AppendCoerce_2(void*, void*, void*);

void fl_vec_Vector_object_AppendCoerce(Object* apArg1, void* apArg2)
{
    AS3_ArrayBase_AppendCoerce_2(&apArg1->m40, apArg2, ((AS3_Traits_GetConstructor(apArg1->m28, apArg2))->m28)->md0);
}
}   // namespace f4m_1422bfaa0

// @f4 0x1422bfaf0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::ApplyTypeArgs   as3_obj_vec_vector.cpp:104
namespace f4m_1422bfb00 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned long RefCount;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

namespace AS3 {

class VM;
class Object;

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    Object* pObject;
    void* pad2;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsObject() const { return (Flags & 0x1f) == 13; }
    bool IsNull() const
    {
        unsigned long kind = Flags & 0x1f;
        return (kind - 12 <= 3 || kind == 10) && pObject == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
};

class Traits {
public:
    char pad[0x100];
};

namespace ClassTraits {
class Traits {
public:
    char pad[0xc8];
    AS3::Traits* pInstanceTraits;
};
}

class Object {
public:
    char pad[0x28];
    ClassTraits::Traits* pTraits;
    char pad2[0x40 - 0x30];
};

class Class : public Object {
public:
    char pad3[0x50 - 0x40];
};

namespace Classes {
namespace fl_vec {
class Vector_uint : public Class {
public:
    char pad4[0x8];
};
}
}

class VM {
public:
    enum ErrorID { eWrongTypeArgCount = 0x468, eTypeAppOfNonType = 0x453 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
    Classes::fl_vec::Vector_uint& GetClassVectorUInt() const throw();

    char pad[0x1d8];
    ClassTraits::Traits* TraitsObject;
    char pad1[0x1f8 - 0x1e0];
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUInt;
    ClassTraits::Traits* TraitsString;
};

class Traits2 { public: char pad[0x80]; VM* pVM; };

namespace Classes {
namespace fl_vec {

class VectorX : public Class {
public:
    // Vector::ApplyTypeArgs (a private class named Vector is refused by Q5)
    Class& fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw();
    // Vector::Resolve2Vector (a private class named Vector is refused by Q5)
    const ClassTraits::Traits& fl_vec_Vector_Resolve2Vector(const ClassTraits::Traits& elem) const throw();
};

}
}
}
}
}

using namespace Scaleform::GFx::AS3;

Class& AS3_VM_GetClassVectorSInt(VM* vm) throw();
Class& AS3_VM_GetClassVectorNumber(VM* vm) throw();
Class& AS3_VM_GetClassVectorString(VM* vm) throw();
Class& AS3_Traits_GetConstructor_2(Traits* t) throw();

struct VMHolder { char pad[0x28]; Traits2* pTraits; };

// src: PC_PDB_2019 0x1422bfb00
Class& Classes::fl_vec::VectorX::fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw()
{
    if (argc != 1) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eWrongTypeArgCount, vm));
        return *this;
    }
    const Value& arg = argv[0];
    if (!arg.IsObject() && !arg.IsNullOrUndefined()) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eTypeAppOfNonType, vm));
        return *this;
    }
    Class* elem;
    if (arg.IsNullOrUndefined())
    {
        Traits* it = ((VMHolder*)this)->pTraits->pVM->TraitsObject->pInstanceTraits;
        elem = &AS3_Traits_GetConstructor_2(it);
    }
    else
        elem = (Class*)arg.pObject;
    ClassTraits::Traits* tr = elem->pTraits;
    VM* v = ((VMHolder*)this)->pTraits->pVM;
    if (tr == v->TraitsInt)
        return AS3_VM_GetClassVectorSInt(v);
    if (tr == v->TraitsUInt)
        return v->GetClassVectorUInt();
    if (tr == v->TraitsNumber)
        return AS3_VM_GetClassVectorNumber(v);
    if (tr == v->TraitsString)
        return AS3_VM_GetClassVectorString(v);
    return AS3_Traits_GetConstructor_2(fl_vec_Vector_Resolve2Vector(*tr).pInstanceTraits);
}
}   // namespace f4m_1422bfb00

// @f4 0x1422bfc80
// Scaleform::GFx::AS3::Value::AssignUnsafe   as3_value.h:526
namespace f4m_1422bfc90 {
// src: PC_PDB_2019 0x1422bfc90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void AssignUnsafe(unsigned long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::AssignUnsafe(unsigned long v)
{
    Flags = (Flags & ~0x1dul) | 2ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422bfc90

// @f4 0x1422bfcb0
// Scaleform::GFx::AS3::Value::AssignUnsafe   as3_value.h:543
namespace f4m_1422bfcc0 {
// src: PC_PDB_2019 0x1422bfcc0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void AS3_Value_AssignUnsafe_2(unsigned long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::AS3_Value_AssignUnsafe_2(unsigned long v)
{
    Flags = (Flags & ~0x1cul) | 3ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422bfcc0

// @f4 0x1422bfce0
// Scaleform::GFx::AS3::Value::AssignUnsafe   as3_value.h:579
namespace f4m_1422bfcf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void AssignUnsafe(double v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bfcf0
void Scaleform::GFx::AS3::Value::AssignUnsafe(double v)
{
    Flags = (Flags & ~0x1Bu) | 4u;
    value = v;
}
}   // namespace f4m_1422bfcf0

// @f4 0x1422c0650
// Scaleform::GFx::AS3::ArrayBase::CheckCorrectType   as3_obj_vec_vectorbase.cpp:265
namespace f4m_1422c0660 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422c0660
CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    bool result = true;
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::eVectorTypeError, vm));
            result = false;
            break;
        }
    }
    return CheckResult(result);
}

}
}
}
}   // namespace f4m_1422c0660

// @f4 0x1422c0840
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1422c0850 {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c0850

// @f4 0x1422c08a0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1422c08b0 {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_2(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c08b0

// @f4 0x1422c0900
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1422c0910 {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_3(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422c0910

// @f4 0x1422c0970
// Scaleform::GFx::AS3::Impl::CompareAsStringInd::Compare   as3_obj_vec_vectorbase.cpp:28
namespace f4m_1422c0980 {
namespace Scaleform
{

class String
{
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

namespace GFx
{

// Reference-counted string node the AS strings point at; its first member is the character data.
class ASStringNode
{
public:
    char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    unsigned    GetLength() const;
    int         LocaleCompare_CaseCheck(const char* pstr, size_t len, bool caseCheck) const;
};

class ASString : public ASConstString
{
};

namespace AS3
{
namespace Impl
{

class CompareAsStringInd
{
public:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

private:
    int Compare(const ASString& a, const ASString& b) const;
};

// src: PC_PDB_2019 0x1422c0980
int CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        // A locale comparison cannot be negated cheaply, so for descending order the two strings are swapped instead.
        if (Desc)
        {
            bool        caseCheck = !CaseInsensitive;
            const char* pstr = a.ToCStr();
            return b.LocaleCompare_CaseCheck(pstr, a.GetLength(), caseCheck);
        }
        bool        caseCheck = !CaseInsensitive;
        const char* pstr = b.ToCStr();
        return a.LocaleCompare_CaseCheck(pstr, b.GetLength(), caseCheck);
    }

    int result;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = strcmp(a.ToCStr(), b.ToCStr());

    return Desc ? -result : result;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0980

// @f4 0x1422c0e10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::DeleteProperty   as3_obj_vec_vector_string.cpp:371
namespace f4m_1422c0e20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0x7];
    unsigned int m60;
};

struct Object3
{
    unsigned char m0;
};

extern "C" void AS3_Object_DeleteProperty(void*, void*, void*);
extern "C" Object* GFx_AS3_GetVectorInd(void*, void*, void*);
extern "C" void Scaleform_ArrayBase_RemoveAt(void*, unsigned __int64);

void* fl_vec_Vector_String_DeleteProperty(Object2* apArg1, Object3* apArg2, void* apArg3)
{
    unsigned int ind;
    char tmp2;
    Object* check = GFx_AS3_GetVectorInd(&tmp2, apArg3, &ind);
    if (check->m0 != 0)
    {
        unsigned int index = ind;
        if (index >= apArg1->m60)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
        Scaleform_ArrayBase_RemoveAt(&apArg1->m58, index);
        apArg2->m0 = 1;
        return apArg2;
    }
    AS3_Object_DeleteProperty(apArg1, apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_1422c0e20

// @f4 0x1422c0eb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::DeleteProperty   as3_obj_vec_vector_double.cpp:371
namespace f4m_1422c0ec0 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void RemoveAt(UPInt index);

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {};

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname;

CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

class Object {
public:
    virtual ~Object();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};

template <class T>
class VectorBase {
public:
    UInt32 GetSize() const { return static_cast<UInt32>(V.GetSize()); }

    CheckResult RemoveAt(UInt32 ind) {
        if (ind >= GetSize()) {
            return false;
        }
        V.RemoveAt(ind);
        return true;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    ArrayDH<T> V;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object {};
} // namespace fl

namespace fl_vec {
class Vector_double : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422c0ec0
CheckResult Vector_double::DeleteProperty(const Multiname& prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.RemoveAt(ind);
    }
    return fl::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0ec0

// @f4 0x1422c0f50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::DeleteProperty   as3_obj_vec_vector_int.cpp:371
namespace f4m_1422c0f60 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    uint32_t Size;
    uint32_t Pad;
    size_t Policy;
    void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void RemoveAt(size_t index);
};

namespace GFx {
namespace AS3 {

class Multiname;

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    uint8_t Pad08[56];
};

template <class T>
class VectorBase {
public:
    uint8_t Pad00[24];
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> > V;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {};

} // namespace fl

namespace fl_vec {

class Vector_int : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422c0f60
CheckResult Vector_int::DeleteProperty(const Multiname& prop_name) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind >= V.V.Data.Size) {
            return false;
        }
        V.V.RemoveAt(ind);
        return true;
    }

    return AS3::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0f60

// @f4 0x1422c0ff0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::DeleteProperty   as3_obj_vec_vector_object.cpp:388
namespace f4m_1422c1000 {
struct Target_1422c1000
{
    uint64_t unk00;                     
};

struct Object_1422c1000
{
    uint8_t unk00[0x58];                
    Target_1422c1000 target;            
    uint32_t count;                     
};

struct Key_1422c1000
{
    uint64_t unk00;                     
};

extern bool* GFx_AS3_GetVectorInd(uint8_t* scratch, Key_1422c1000* key, uint32_t* value);
extern void Scaleform_ArrayBase_RemoveAt_2(Target_1422c1000* target, uint64_t value);
extern void AS3_Object_DeleteProperty(Object_1422c1000* object, bool* out, Key_1422c1000* key);

bool* fl_vec_Vector_object_DeleteProperty(Object_1422c1000* object, bool* out, Key_1422c1000* key)
{
    uint8_t scratch;
    uint32_t value;
    bool* found = GFx_AS3_GetVectorInd(&scratch, key, &value);

    if (*found)
    {
        if (value >= object->count)
        {
            *out = false;
            return out;
        }
        Scaleform_ArrayBase_RemoveAt_2(&object->target, value);
        *out = true;
        return out;
    }

    AS3_Object_DeleteProperty(object, out, key);
    return out;
}
}   // namespace f4m_1422c1000

// @f4 0x1422c1090
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::DeleteProperty   as3_obj_vec_vector_uint.cpp:371
namespace f4m_1422c10a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    char m0;
};

struct Object2
{
    uint8_t pad0[0x58];
    uint8_t m58;
    uint8_t pad59[0x7];
    uint32_t m60;
};

struct Object3
{
    char m0;
};

void AS3_Object_DeleteProperty(void*, void*, void*);
Object* GFx_AS3_GetVectorInd(void*, void*, void*) throw();
void Scaleform_ArrayBase_RemoveAt_3(void*, uint64_t);

void* fl_vec_Vector_uint_DeleteProperty(Object2* apArg1, Object3* __restrict apArg2, void* __restrict apArg3)
{
    uint32_t tmp;
    int8_t tmp2;
    if ((GFx_AS3_GetVectorInd(&tmp2, apArg3, &tmp))->m0 != 0)
    {
        uint32_t index = tmp;
        if (index >= apArg1->m60)
        {
            (&apArg2->m0)[0] = 0;
            return apArg2;
        }
        Scaleform_ArrayBase_RemoveAt_3(&apArg1->m58, index);
        (&apArg2->m0)[0] = 1;
        return apArg2;
    }
    AS3_Object_DeleteProperty(apArg1, apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_1422c10a0

// @f4 0x1422c1220
// Scaleform::ConstructorMov<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long> >::DestructArray   sf_allocator.h:365
namespace f4m_1422c1230 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1422c1230
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };



    namespace GFx
    {
        class ASStringManager;

        class ASStringNode
        {
        public:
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
        public:
            ~ASConstString() { pNode->Release(); }

        protected:
            mutable ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };
    }

    template<class T1, class T2>
    struct Pair
    {
        T1 First;
        T2 Second;
    };

    template void ConstructorMov<Pair<GFx::ASString, unsigned long> >::DestructArray(Pair<GFx::ASString, unsigned long>* p, UPInt count);
}
}   // namespace f4m_1422c1230

// @f4 0x1422c1270
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::DestructArray   sf_allocator.h:365
namespace f4m_1422c1280 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void GFx_ASStringNode_ReleaseNode(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1422c1280
template <>
void ConstructorMov<Ptr<GFx::ASStringNode> >::DestructArray(Ptr<GFx::ASStringNode>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
    {
        p->~Ptr();
    }
}
}
}   // namespace f4m_1422c1280

// @f4 0x1422c12e0
// Scaleform::GFx::AS3::Impl::CompareAsStringInd::Equal   as3_obj_vec_vectorbase.h:110
namespace f4m_1422c12f0 {
int Impl_CompareAsStringInd_Compare();

bool Impl_CompareAsStringInd_Equal()
{
    return (Impl_CompareAsStringInd_Compare() == 0);
}
}   // namespace f4m_1422c12f0

// @f4 0x1422c1460
// Scaleform::GFx::AS3::VectorBase<double>::CompareValuePtr::Equal   as3_obj_vec_vectorbase.h:260
namespace f4m_1422c1470 {
struct FlagsStruct_1422c9770;

struct State_1422c1470 {
    void* unk00;    
    void* unk08;    
};

struct Variant_1422c1470 {
    uint32_t bits;  
    uint64_t unk08; 
    double number;  
    uint64_t unk18; 

    Variant_1422c1470(uint32_t value, uint64_t data, double numberValue) : bits(value), unk08(data), number(numberValue) {}
};

extern "C" int AS3_Impl_CompareFunct(void* first, void* second, Variant_1422c1470* left, Variant_1422c1470* right);
void AS3_Value_ReleaseWeakRef(FlagsStruct_1422c9770*);
void AS3_Value_ReleaseInternal(FlagsStruct_1422c9770*);

static inline void ReleaseVariant_1422c1470(Variant_1422c1470* variant)
{
    uint32_t bits = variant->bits;
    if ((int32_t)(bits & 0x1f) > 9) {
        if ((uint8_t)(bits >> 9) & 1)
            AS3_Value_ReleaseWeakRef(reinterpret_cast<FlagsStruct_1422c9770*>(variant));
        else
            AS3_Value_ReleaseInternal(reinterpret_cast<FlagsStruct_1422c9770*>(variant));
    }
}

bool VectorBase_CompareValuePtr_Equal(State_1422c1470* state, const double* leftValue, const double* rightValue)
{
    Variant_1422c1470 right(4, 0, *rightValue);
    Variant_1422c1470 left(4, 0, *leftValue);
    int status = AS3_Impl_CompareFunct(state->unk00, state->unk08, &left, &right);
    bool equal = (status == 0);
    ReleaseVariant_1422c1470(&left);
    ReleaseVariant_1422c1470(&right);
    return equal;
}
}   // namespace f4m_1422c1470

// @f4 0x1422c15d0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::CompareValuePtr::Equal   as3_obj_vec_vectorbase.h:1052
namespace f4m_1422c15e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int AS3_Impl_CompareFunct(void*, void*, void*, void*);

bool VectorBase_CompareValuePtr_Equal_2(Object* apArg1, void* apArg2, void* apArg3)
{
    return ((AS3_Impl_CompareFunct(apArg1->m0, apArg1->m8, apArg2, apArg3)) == 0);
}
}   // namespace f4m_1422c15e0

// @f4 0x1422c1970
// Scaleform::GFx::AS3::VectorBase<long>::ForEach   as3_obj_vec_vectorbase.h:235
namespace f4m_1422c1980 {
struct Visitor_1422c1980 {
    virtual void unk00();
    virtual void unk08(uint32_t index, uint32_t* value);
};

struct Container_1422c1980 {
    uint8_t unk00[0x18];
    uint32_t* values;
    uint64_t count;
};

void AS3_VectorBase_ForEach(Container_1422c1980* container, Visitor_1422c1980* visitor)
{
    uint64_t count = container->count;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t offset = index;
        do {
            visitor->unk08(index, &container->values[offset]);
            ++index;
            offset = index;
        } while (offset < count);
    }
}
}   // namespace f4m_1422c1980

// @f4 0x1422c19f0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::ForEach   as3_obj_vec_vectorbase.h:235
namespace f4m_1422c1a00 {
struct Visitor_1422c1a00 {
    virtual void unk00();
    virtual void visit(uint32_t index, uint32_t* value);
};

struct Container_1422c1a00 {
    uint8_t unk00[0x18];
    uint32_t* values;
    uint64_t count;
};

void AS3_VectorBase_ForEach_2(Container_1422c1a00* container, Visitor_1422c1a00* visitor)
{
    uint64_t count = container->count;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t offset = index;
        do {
            visitor->visit(index, &container->values[offset]);
            ++index;
            offset = index;
        } while (offset < count);
    }
}
}   // namespace f4m_1422c1a00

// @f4 0x1422c1a70
// Scaleform::GFx::AS3::VectorBase<double>::ForEach   as3_obj_vec_vectorbase.h:235
namespace f4m_1422c1a80 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    T* Data;       // 18
    size_t Size;   // 20
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c1a80
template <>
void VectorBase<double>::ForEach(ArrayFunc& f) const {
    const size_t size = Size;
    for (unsigned i = 0; i < size; ++i)
        f(i, Data[i]);
}
}   // namespace f4m_1422c1a80

// @f4 0x1422c1af0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::ForEach   as3_obj_vec_vectorbase.h:235
namespace f4m_1422c1b00 {
// src: PC_PDB_2019 0x1422c1b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode;
    }

    class MemoryHeap;

    template <class> class Ptr;
    template <class, int> class AllocatorDH;
    template <class, class, class> struct ArrayDataBase;
    template <class, class, class> struct ArrayDataDH;
    template <class> class ArrayBase;
    template <class, int, class> class ArrayDH;

    template <>
    class Ptr<GFx::ASStringNode>
    {
    public:
        GFx::ASStringNode* pObject;
    };

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <>
    struct ArrayDataBase<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
    {
        Ptr<GFx::ASStringNode>* Data;
        unsigned __int64 Size;
        ArrayDefaultPolicy Policy;
    };

    template <>
    struct ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
        : public ArrayDataBase<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
    {
        const MemoryHeap* pHeap;
    };

    template <>
    class ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >
    {
    public:
        ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> Data;
    };

    template <>
    class ArrayDH<Ptr<GFx::ASStringNode>, 2, ArrayDefaultPolicy>
        : public ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                uint8_t unknown008[0x10];
            };

            template <class> class VectorBase;

            template <>
            class VectorBase<Ptr<ASStringNode> > : public ArrayBase
            {
            public:
                class ArrayFunc
                {
                public:
                    virtual ~ArrayFunc();
                    virtual void operator()(unsigned long, const Ptr<ASStringNode>&) = 0;
                };

                void ForEach(ArrayFunc& f) const;

                ArrayDH<Ptr<ASStringNode>, 2, ArrayDefaultPolicy> ValueA;
            };

            void VectorBase<Ptr<ASStringNode> >::ForEach(ArrayFunc& f) const
            {
                const unsigned __int64 size = ValueA.Data.Size;
                for (unsigned long i = 0; i < size; ++i)
                {
                    f(i, ValueA.Data.Data[i]);
                }
            }
        }
    }
}
}   // namespace f4m_1422c1b00

// @f4 0x1422c1b70
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ForEach   as3_obj_vec_vectorbase.h:235
namespace f4m_1422c1b80 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <typename T, int SID, typename SizePolicy>
class ArrayDH {
public:
    T* Data;
    size_t Size;
    size_t Policy;
    void* pHeap;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    uint8_t data[0x20];
};

class ArrayBase {
public:
    uint8_t pad00[0x18];
};

template <typename T>
class VectorBase : public ArrayBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc() {}
        virtual void operator()(uint32_t ind, const T& v) = 0;
    };

    void ForEach(ArrayFunc& f) const;

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422c1b80
template <typename T>
void VectorBase<T>::ForEach(ArrayFunc& f) const {
    const size_t size = ValueA.Size;
    for (uint32_t i = 0; i < size; ++i) {
        f(i, ValueA.Data[i]);
    }
}

template void VectorBase<Value>::ForEach(ArrayFunc& f) const;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c1b80

// @f4 0x1422c1f00
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ForEachChild_GC   as3_obj_vec_vectorbase.h:930
namespace f4m_1422c1f10 {
// src: PC_PDB_2019 0x1422c1f10
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ForEachChild_GC

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned HeapId>
class RefCountBaseGC {};

template <unsigned HeapId>
class RefCountCollector {};

typedef void (*GcChildOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

class Value;

void ForEachChild_GC_Internal(RefCountCollector<328>*, Value const&, GcChildOp);

// The first word of a Value holds a five-bit type tag and, in bit nine, a flag
// marking values that need no further traversal.  src: PC_PDB_2019
union ValueFlags {
    unsigned int Raw;
    struct {
        unsigned int Type : 5;
        unsigned int Reserved : 4;
        unsigned int Resolved : 1;
        unsigned int Rest : 22;
    } Bits;
};

class Value {
public:
    ValueFlags Flags;                 // +0x00
    unsigned char Payload[28];        // +0x04 .. +0x1f
};

template <class T>
class ArrayDH {
    T* mData;                         // +0x00
    uint64_t mSize;                   // +0x08
    uint64_t mCapacity;               // +0x10
    uint64_t mPad;                    // +0x18
public:
    uint64_t Size() const { return mSize; }
    T const& operator[](uint64_t index) const { return mData[index]; }
};

class ArrayBase {
    unsigned char mBase[24];
};

template <class T>
class VectorBase : public ArrayBase {
    ArrayDH<T> ValueA;                // +0x18
public:
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcChildOp op) const;
};

// src: PC_PDB_2019 0x1422c1f10
template <>
void VectorBase<Value>::ForEachChild_GC(RefCountCollector<328>* prcc, GcChildOp op) const
{
    for (uint64_t i = 0, n = ValueA.Size(); i < n; ++i)
    {
        Value const& value = ValueA[i];
        int type = value.Flags.Bits.Type;
        unsigned char resolved = (unsigned char)(value.Flags.Raw >> 9) & 1;
        if (type > 10 && resolved == 0)
            ForEachChild_GC_Internal(prcc, value, op);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c1f10

// @f4 0x1422c1f80
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::ForEachChild_GC   as3_obj_vec_vector_object.cpp:604
namespace f4m_1422c1f90 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat> class RefCountBaseGC {};
template <int Stat> class RefCountCollector {};
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** child);
namespace InstanceTraits { class Traits; }
namespace ClassTraits {
class Traits {
public:
    virtual ~Traits();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
    void ClassTraits_Traits_ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;   // Traits::ForEachChild_GC (folded)
};
namespace fl_vec {
class Vector_object : public Traits {
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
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
    RefCountBaseGC<328>* pVectorTraits;   // d0
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c1f90
void ClassTraits::fl_vec::Vector_object::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    ClassTraits_Traits_ForEachChild_GC(prcc, op);
    const RefCountBaseGC<328>** pchild = const_cast<const RefCountBaseGC<328>**>(&pVectorTraits);
    if (*pchild)
        (*op)(prcc, pchild);
}
}   // namespace f4m_1422c1f90

// @f4 0x1422c1fc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::ForEachChild_GC   as3_obj_vec_vector_object.cpp:314
namespace f4m_1422c1fd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_Object_ForEachChild_GC(void*, void*, void*);
void AS3_VectorBase_ForEachChild_GC(void*, void*, void*);

void fl_vec_Vector_object_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    AS3_VectorBase_ForEachChild_GC(&apArg1->m40, apArg2, apArg3);
}
}   // namespace f4m_1422c1fd0

// @f4 0x1422c2720
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,17,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1422c2730 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581398;
extern void (*AS3_ThunkFunc0_Method)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method(DAT_146581398 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422c2730

// @f4 0x1422c2740
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,15,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1422c2750 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581378;
extern void (*AS3_ThunkFunc0_Method_2)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_2(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_2(DAT_146581378 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422c2750

// @f4 0x1422c3bf0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c3c00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void AS3_Value_AddRefInternal(const Value* value);
extern "C" void AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void AS3_Value_ReleaseInternal(Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& AS3_Value_GetNull();
extern "C" const Value& AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_AddRefWeakRef(value);
        else
            AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_1465818c8;
extern "C" void (*AS3_ThunkFunc2_Method)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c3c00
void AS3_ThunkFunc2_Func(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = AS3_Value_GetNull();
    Value undefinedValue = AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        AS3_ThunkFunc2_Method((unsigned char*)objValue + DAT_1465818c8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c3c00

// @f4 0x1422c40b0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c40c0 {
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
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc2_Method_2)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c40c0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_String, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    (self->*AS3_ThunkFunc2_Method_2)(result, argc, argv);
}
}   // namespace f4m_1422c40c0

// @f4 0x1422c40d0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c40e0 {
extern "C" int32_t DAT_146581968;
extern "C" void (*AS3_ThunkFunc2_Method_3)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_2(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_3(DAT_146581968 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c40e0

// @f4 0x1422c40f0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c4100 {
extern "C" int32_t DAT_146581988;
extern "C" void (*AS3_ThunkFunc2_Method_4)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_4(DAT_146581988 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c4100

// @f4 0x1422c46a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c46b0 {
extern "C" int32_t DAT_146581908;
extern "C" void (*AS3_ThunkFunc2_Method_5)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_4(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_5(DAT_146581908 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c46b0

// @f4 0x1422c46c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c46d0 {
extern "C" int32_t DAT_146581918;
extern "C" void (*AS3_ThunkFunc2_Method_6)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_5(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_6(DAT_146581918 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c46d0

// @f4 0x1422c50a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c50b0 {
extern "C" int32_t DAT_146581778;
extern "C" void (*AS3_ThunkFunc2_Method_7)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_6(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_7(DAT_146581778 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50b0

// @f4 0x1422c50c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c50d0 {
extern "C" int32_t DAT_1465817f8;
extern "C" void (*AS3_ThunkFunc2_Method_8)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_7(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_8(DAT_1465817f8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50d0

// @f4 0x1422c50e0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c50f0 {
extern "C" int32_t DAT_146581818;
extern "C" void (*AS3_ThunkFunc2_Method_9)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_8(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_9(DAT_146581818 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50f0

// @f4 0x1422c5580
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c5590 {
extern "C" int32_t DAT_146581798;
extern "C" void (*AS3_ThunkFunc2_Method_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_9(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_10(DAT_146581798 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5590

// @f4 0x1422c55a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c55b0 {
extern "C" int32_t DAT_1465817a8;
extern "C" void (*AS3_ThunkFunc2_Method_11)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_10(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_11(DAT_1465817a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c55b0

// @f4 0x1422c5ac0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c5ad0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void AS3_Value_AddRefInternal(const Value* value);
extern "C" void AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void AS3_Value_ReleaseInternal(Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& AS3_Value_GetNull();
extern "C" const Value& AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_AddRefWeakRef(value);
        else
            AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_146581478;
extern "C" void (*AS3_ThunkFunc2_Method_12)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c5ad0
void AS3_ThunkFunc2_Func_11(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = AS3_Value_GetNull();
    Value undefinedValue = AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        AS3_ThunkFunc2_Method_12((unsigned char*)objValue + DAT_146581478, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c5ad0

// @f4 0x1422c5f80
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c5f90 {
extern "C" int32_t DAT_146581498;
extern "C" void (*AS3_ThunkFunc2_Method_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_12(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_13(DAT_146581498 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5f90

// @f4 0x1422c5fa0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c5fb0 {
extern "C" int32_t DAT_146581518;
extern "C" void (*AS3_ThunkFunc2_Method_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_13(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_14(DAT_146581518 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5fb0

// @f4 0x1422c5fc0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c5fd0 {
extern "C" int32_t DAT_146581538;
extern "C" void (*AS3_ThunkFunc2_Method_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_14(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_15(DAT_146581538 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5fd0

// @f4 0x1422c6430
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c6440 {
extern "C" int32_t DAT_1465814b8;
extern "C" void (*AS3_ThunkFunc2_Method_16)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_15(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_16(DAT_1465814b8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6440

// @f4 0x1422c6450
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c6460 {
extern "C" int32_t DAT_1465814c8;
extern "C" void (*AS3_ThunkFunc2_Method_17)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_16(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_17(DAT_1465814c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6460

// @f4 0x1422c6970
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c6980 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void AS3_Value_AddRefInternal(const Value* value);
extern "C" void AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void AS3_Value_ReleaseInternal(Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& AS3_Value_GetNull();
extern "C" const Value& AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_AddRefWeakRef(value);
        else
            AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_146581308;
extern "C" void (*AS3_ThunkFunc2_Method_18)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c6980
void AS3_ThunkFunc2_Func_17(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = AS3_Value_GetNull();
    Value undefinedValue = AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        AS3_ThunkFunc2_Method_18((unsigned char*)objValue + DAT_146581308, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c6980

// @f4 0x1422c6e30
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c6e40 {
extern "C" int32_t DAT_146581328;
extern "C" void (*AS3_ThunkFunc2_Method_19)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_18(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_19(DAT_146581328 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e40

// @f4 0x1422c6e50
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c6e60 {
extern "C" int32_t DAT_1465813a8;
extern "C" void (*AS3_ThunkFunc2_Method_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_19(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_20(DAT_1465813a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e60

// @f4 0x1422c6e70
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c6e80 {
extern "C" int32_t DAT_1465813c8;
extern "C" void (*AS3_ThunkFunc2_Method_21)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_20(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_21(DAT_1465813c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e80

// @f4 0x1422c7480
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c7490 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    uint64_t m_flags;
    uint64_t m_bonus;
    void* m_obj;
};

namespace Instances {
namespace fl_vec {

struct VectorBaseA {
    void* m_a;
};

struct VectorBaseB {
    void* m_b;
};

class Vector_object : public VectorBaseA, public VectorBaseB {
};

} // namespace fl_vec
} // namespace Instances

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    typedef void (T::*TMethod)(R&, A1, A2);
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::ThunkFunc2<
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,
    13,
    Scaleform::GFx::AS3::Value,
    unsigned int,
    const Scaleform::GFx::AS3::Value*> VectorObjectThunk13;

extern VectorObjectThunk13::TMethod AS3_ThunkFunc2_Method_22;

// src: PC_PDB_2019 0x1422c7490
template <>
void VectorObjectThunk13::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM&,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self =
        static_cast<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*>(obj.m_obj);
    (self->*AS3_ThunkFunc2_Method_22)(result, argc, argv);
}
}   // namespace f4m_1422c7490

// @f4 0x1422c74a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c74b0 {
extern "C" int32_t DAT_146581358;
extern "C" void (*AS3_ThunkFunc2_Method_23)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_21(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_23(DAT_146581358 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c74b0

// @f4 0x1422c79c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c79d0 {
// src: PC_PDB_2019 0x1422c79d0
// Scaleform::GFx::AS3::ThunkFunc2<...>::Func

struct Value {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    union {
        __m128 Vec;                 // +16
        unsigned long long Parts[2];
    };
};

#pragma pack(push, 1)
struct TempValue {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    float V[4];                // +16
};
#pragma pack(pop)

extern "C" {
    const Value& AS3_Value_GetNull();  // GetNull
    const Value& AS3_Value_GetUndefined();  // GetUndefined
    void AS3_Value_AddRefInternal(Value*);    // AddRefInternal
    void AS3_Value_AddRefWeakRef(Value*);    // AddRefWeakRef
    void AS3_Value_ReleaseWeakRef(Value*);    // ReleaseWeakRef
    void AS3_Value_ReleaseInternal(Value*);    // ReleaseInternal
    extern int DAT_1465815e8;
    typedef void (*ThunkCall)(void*, void*, const Value*, const Value*);
    extern ThunkCall AS3_ThunkFunc2_Method_24;
}

static inline void AddRefValue(const void* vp)
{
    const Value* v = (const Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) AS3_Value_AddRefWeakRef((Value*)v);
        else AS3_Value_AddRefInternal((Value*)v);
    }
}

static inline void ReleaseValue(void* vp)
{
    Value* v = (Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) AS3_Value_ReleaseWeakRef(v);
        else AS3_Value_ReleaseInternal(v);
    }
}

static inline void CopyScalar(TempValue* dst, const Value* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    ((unsigned long long*)dst->V)[0] = src->Parts[0];
    ((unsigned long long*)dst->V)[1] = src->Parts[1];
}

static inline void CopyVector(Value* dst, const TempValue* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    const TempValue* raw = (const TempValue*)src;
    __m128 pair = _mm_loadu_ps(&raw->V[0]);
    dst->Vec = pair;
}

struct VM {
    char Pad[0xa8];
    bool HandleException;  // +0xa8
};

void AS3_ThunkFunc2_Func_22(const int& __formal, VM& vm, const Value& obj, Value& result,
                   unsigned int argc, const Value* argv)
{
    (void)__formal;
    void* base = (void*)obj.Parts[0];
    TempValue t1;
    const Value& u1 = AS3_Value_GetNull();
    CopyScalar(&t1, &u1);
    AddRefValue(&u1);

    TempValue t0;
    const Value& u0 = AS3_Value_GetUndefined();
    CopyScalar(&t0, &u0);
    AddRefValue(&u0);

    Value def_ags[2];
    CopyVector(&def_ags[0], &t0);
    AddRefValue(&t0);

    CopyVector(&def_ags[1], &t1);
    AddRefValue(&t1);

    ReleaseValue(&t0);
    ReleaseValue(&t1);

    const Value* def0p = &def_ags[0];
    const Value* def1p = &def_ags[1];
    const Value* a0 = argc ? argv : def0p;
    const Value* a1 = argc > 1 ? argv + 1 : def1p;

    if (!vm.HandleException) {
        void* target = (void*)((char*)base + (long long)DAT_1465815e8);
        AS3_ThunkFunc2_Method_24(target, &result, a0, a1);
    }

    ReleaseValue(&def_ags[1]);
    ReleaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c79d0

// @f4 0x1422c7e80
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c7e90 {
extern "C" int32_t DAT_146581608;
extern "C" void (*AS3_ThunkFunc2_Method_25)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_23(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_25(DAT_146581608 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c7e90

// @f4 0x1422c7ea0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c7eb0 {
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
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_uint : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc2_Method_26)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c7eb0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_uint, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_uint* self = static_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    (self->*AS3_ThunkFunc2_Method_26)(result, argc, argv);
}
}   // namespace f4m_1422c7eb0

// @f4 0x1422c7ec0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c7ed0 {
extern "C" int32_t DAT_1465816a8;
extern "C" void (*AS3_ThunkFunc2_Method_27)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_24(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_27(DAT_1465816a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c7ed0

// @f4 0x1422c8330
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c8340 {
extern "C" int32_t DAT_146581628;
extern "C" void (*AS3_ThunkFunc2_Method_28)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_25(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_28(DAT_146581628 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c8340

// @f4 0x1422c8350
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422c8360 {
extern "C" int32_t DAT_146581638;
extern "C" void (*AS3_ThunkFunc2_Method_29)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_26(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_29(DAT_146581638 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c8360

// @f4 0x1422c86f0
// Scaleform::GFx::AS3::VectorBase<long>::GetArraySize   as3_obj_vec_vectorbase.h:348
namespace f4m_1422c8700 {
struct Record_1422c8700
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int AS3_VectorBase_GetArraySize(const Record_1422c8700* record)
{
    return record->value;
}
}   // namespace f4m_1422c8700

// @f4 0x1422c8700
// Scaleform::GFx::AS3::VectorBase<unsigned long>::GetArraySize   as3_obj_vec_vectorbase.h:348
namespace f4m_1422c8710 {
struct Record_1422c8710
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int AS3_VectorBase_GetArraySize_2(const Record_1422c8710* record)
{
    return record->value;
}
}   // namespace f4m_1422c8710

// @f4 0x1422c8710
// Scaleform::GFx::AS3::VectorBase<double>::GetArraySize   as3_obj_vec_vectorbase.h:348
namespace f4m_1422c8720 {
struct Record_1422c8720
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int AS3_VectorBase_GetArraySize_3(const Record_1422c8720* record)
{
    return record->value;
}
}   // namespace f4m_1422c8720

// @f4 0x1422c8720
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::GetArraySize   as3_obj_vec_vectorbase.h:348
namespace f4m_1422c8730 {
struct Record_1422c8730
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int AS3_VectorBase_GetArraySize_4(const Record_1422c8730* record)
{
    return record->value;
}
}   // namespace f4m_1422c8730

// @f4 0x1422c8730
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::GetArraySize   as3_obj_vec_vectorbase.h:348
namespace f4m_1422c8740 {
struct Record_1422c8740
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int AS3_VectorBase_GetArraySize_5(const Record_1422c8740* record)
{
    return record->value;
}
}   // namespace f4m_1422c8740

// @f4 0x1422c8740
// Scaleform::ArrayDataBase<long const *,Scaleform::AllocatorDH<long const *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c8750 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8750

// @f4 0x1422c8750
// Scaleform::ArrayDataBase<unsigned long const *,Scaleform::AllocatorDH<unsigned long const *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c8760 {
// Scaleform_ArrayDataBase_GetCapacity_2: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_2(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8760

// @f4 0x1422c8760
// Scaleform::ArrayDataBase<double const *,Scaleform::AllocatorDH<double const *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c8770 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_3(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8770

// @f4 0x1422c8770
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c8780 {
// Scaleform_ArrayDataBase_GetCapacity_4: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_4(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8780

// @f4 0x1422c8780
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Value const *,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value const *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c8790 {
// Scaleform_ArrayDataBase_GetCapacity_5: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_5(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8790

// @f4 0x1422c8790
// Scaleform::ArrayDataBase<Scaleform::Pair<double,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<double,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c87a0 {
// Scaleform_ArrayDataBase_GetCapacity_6: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_6(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87a0

// @f4 0x1422c87a0
// Scaleform::ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::GetCa   sf_array.h:100
namespace f4m_1422c87b0 {
// Scaleform_ArrayDataBase_GetCapacity_7: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_7(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87b0

// @f4 0x1422c87b0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422c87c0 {
// Scaleform_ArrayDataBase_GetCapacity_8: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_8(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87c0

// @f4 0x1422c87c0
// Scaleform::GFx::AS3::VectorBase<long>::GetDefaultValue   as3_obj_vec_vectorbase.h:356
namespace f4m_1422c87d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int AS3_VectorBase_GetDefaultValue();
};

int BGSActionData::AS3_VectorBase_GetDefaultValue() {
    return 0;
}
}   // namespace f4m_1422c87d0

// @f4 0x1422c87d0
// Scaleform::GFx::AS3::VectorBase<double>::GetDefaultValue   as3_obj_vec_vectorbase.h:356
namespace f4m_1422c87e0 {
float AS3_VectorBase_GetDefaultValue_2()
{
    return 0.0f;
}
}   // namespace f4m_1422c87e0

// @f4 0x1422c87e0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::GetDefaultValue   as3_obj_vec_vectorbase.h:1030
namespace f4m_1422c87f0 {
// src: PC_PDB_2019 0x1422c87f0
//
// VectorBase<Ptr<ASStringNode>>::GetDefaultValue: the default value of a string
// vector is the string the traits' manager keeps, handed out with a reference
// taken on it.

namespace Scaleform
{
class ASStringNode
{
};

template <class T>
class Ptr
{
public:
	Ptr(T* p) : pObject(p)
	{
		if (pObject)
			++*(long*)((char*)pObject + 0x18);
	}

	T* pObject;
};

namespace GFx
{
namespace AS3
{
template <typename T>
class VectorBase
{
public:
	T GetDefaultValue() const;
};

template <typename T>
T VectorBase<T>::GetDefaultValue() const
{
	void* pTraits = *(void* const*)((const char*)this + 0x10);
	void* pGlobals = *(void* const*)((const char*)pTraits + 0x10);
	unsigned char* pManager = *(unsigned char* const*)((const char*)pGlobals + 0x208);
	return T((ASStringNode*)(pManager + 0x68));
}

template Ptr<ASStringNode> VectorBase<Ptr<ASStringNode> >::GetDefaultValue() const;
}
}
}
}   // namespace f4m_1422c87f0

// @f4 0x1422c8800
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::GetDefaultValue   as3_obj_vec_vectorbase.h:1037
namespace f4m_1422c8810 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus) {
        value = o.value;
        if (o.IsRefCounted())
            o.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void AddRef() const {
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
    struct { void* p1; void* p2; } value;
};
class ArrayBase { public: uint64_t a, b, c; };
template <class T>
class VectorBase : public ArrayBase {
public:
    Value GetDefaultValue() const;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c8810
template <>
Value VectorBase<Value>::GetDefaultValue() const {
    return Value::GetNull();
}
}   // namespace f4m_1422c8810

// @f4 0x1422c8860
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetDynamicProperty   as3_obj_vec_vector_string.cpp:366
namespace f4m_1422c8870 {
// src: PC_PDB_2019 0x1422c8870
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty
// Forwards the lookup of a dynamic vector property to the vector base member.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

        private:
            // The vtable pointer and the Object base of the instance precede the
            // vector base member.
            unsigned char m_inheritedState[0x38];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    V.GetDynamicProperty(ind, value);
}
}   // namespace f4m_1422c8870

// @f4 0x1422c8880
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty   as3_obj_vec_vector_double.cpp:366
namespace f4m_1422c8890 {
// src: PC_PDB_2019 0x1422c8890
// Forwards the lookup of a dynamic vector property to the vector base member.
// This address is the twin of the neighbouring vector getters, whose symbol name it
// shares in the pack; the placeholder name keeps the unit's symbols distinct.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        struct VectorInstance
        {
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void fl_vec_Vector_double_GetDynamicProperty(Scaleform::GFx::AS3::Instances::fl_vec::VectorInstance* self, Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    self->V.GetDynamicProperty(ind, value);
}
}   // namespace f4m_1422c8890

// @f4 0x1422c88a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetDynamicProperty   as3_obj_vec_vector_int.cpp:366
namespace f4m_1422c88b0 {
// src: PC_PDB_2019 0x1422c88b0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty(
	Scaleform::GFx::AS3::AbsoluteIndex a_ind, Scaleform::GFx::AS3::Value& a_value)
{
	V.GetDynamicProperty(a_ind, a_value);
}
}   // namespace f4m_1422c88b0

// @f4 0x1422c88c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty   as3_obj_vec_vector_object.cpp:383
namespace f4m_1422c88d0 {
// src: PC_PDB_2019 0x1422c88d0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fl_vec_Vector_object_GetDynamicProperty:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void fl_vec_Vector_object_GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void fl_vec_Vector_object_GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fl_vec_Vector_object_GetDynamicProperty(
	Scaleform::GFx::AS3::AbsoluteIndex a_ind, Scaleform::GFx::AS3::Value& a_value)
{
	V.fl_vec_Vector_object_GetDynamicProperty(a_ind, a_value);
}
}   // namespace f4m_1422c88d0

// @f4 0x1422c88e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetDynamicProperty   as3_obj_vec_vector_uint.cpp:366
namespace f4m_1422c88f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class AbsoluteIndex {
public:
    __int64 Index;
};

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

template <typename T>
class VectorBase {
public:
    virtual ~VectorBase();
    virtual void vfn1();
    virtual void Get(AbsoluteIndex ind, Value& v);
};

namespace Instances {
namespace fl_vec {

class Vector_uint {
public:
    uint8_t pad08[0x38];
    VectorBase<unsigned long> V;

    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

// src: PC_PDB_2019 0x1422c88f0
void Vector_uint::GetDynamicProperty(AbsoluteIndex ind, Value& value) {
    V.Get(ind, value);
}

}
}
}
}
}
}   // namespace f4m_1422c88f0

// @f4 0x1422c8960
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetEnclosedClassTraits   as3_obj_vec_vector_object.h:434
namespace f4m_1422c8970 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);

uint64_t fl_vec_Vector_object_GetEnclosedClassTraits(int64_t argument1)
{
  int64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  return *(uint64_t *)(*(int64_t *)(value1 + 0x28) + 0xd0);
}
}   // namespace f4m_1422c8970

// @f4 0x1422c8980
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_object::GetFilePtr   as3_obj_vec_vector_object.cpp:611
namespace f4m_1422c8990 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAbcFile;

namespace ClassTraits { namespace fl_vec {

struct Traits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual VMAbcFile* unknown038();
};

struct Vector_object
{
    uint8_t unknown000[0xd0];
    Traits* enclosedClassTraits;
};

VMAbcFile* fl_vec_Vector_object_GetFilePtr(const Vector_object* object)
{
    Traits* enclosedClassTraits = object->enclosedClassTraits;
    if (enclosedClassTraits != nullptr)
        return enclosedClassTraits->unknown038();
    return nullptr;
}

} } } } }
}   // namespace f4m_1422c8990

// @f4 0x1422c89a0
// Scaleform::GFx::AS3::ArrayBase::GetNextArrayIndex   as3_obj_vec_vectorbase.cpp:343
namespace f4m_1422c89b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const = 0;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c89b0
AbsoluteIndex ArrayBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned int size = GetSize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex();
    }
    else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
    {
        AbsoluteIndex next = { ind.Get() + 1 };
        return next;
    }
    AbsoluteIndex invalid = { -1 };
    return invalid;
}

} } }
}   // namespace f4m_1422c89b0

// @f4 0x1422c8a00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextArrayIndex   as3_obj_vec_vector_string.h:125
namespace f4m_1422c8a10 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a10
AbsoluteIndex Vector_String::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a10

// @f4 0x1422c8a70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetNextArrayIndex   as3_obj_vec_vector_double.h:124
namespace f4m_1422c8a80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a80
AbsoluteIndex Vector_double::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a80

// @f4 0x1422c8ae0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetNextArrayIndex   as3_obj_vec_vector_int.h:125
namespace f4m_1422c8af0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8af0
AbsoluteIndex Vector_int::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8af0

// @f4 0x1422c8b50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextArrayIndex   as3_obj_vec_vector_object.h:134
namespace f4m_1422c8b60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_object
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8b60
AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8b60

// @f4 0x1422c8bc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextArrayIndex   as3_obj_vec_vector_uint.h:125
namespace f4m_1422c8bd0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_uint
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8bd0
AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8bd0

// @f4 0x1422c8c30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextDynPropIndex   as3_obj_vec_vector_string.cpp:321
namespace f4m_1422c8c40 {
// src: PC_PDB_2019 0x1422c8c40
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex_1422c8c40(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex_1422c8c40(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace f4m_1422c8c40

// @f4 0x1422c8ca0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetNextDynPropIndex   as3_obj_vec_vector_double.cpp:321
namespace f4m_1422c8cb0 {
// src: PC_PDB_2019 0x1422c8cb0

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace f4m_1422c8cb0

// @f4 0x1422c8d10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetNextDynPropIndex   as3_obj_vec_vector_int.cpp:321
namespace f4m_1422c8d20 {
// src: PC_PDB_2019 0x1422c8d20


namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances {
namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
} // namespace fl

namespace fl_vec {

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const;
};

class Vector_int : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<long> V;

    inline AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned long size = V.GetArraySize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex(0);
            return AbsoluteIndex(-1);
        }
        int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
        if (b)
            return AbsoluteIndex(ind.Get() + 1);
        return AbsoluteIndex(-1);
    }

    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8d20
GlobalSlotIndex Vector_int::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c8d20

// @f4 0x1422c8d80
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextDynPropIndex   as3_obj_vec_vector_object.cpp:329
namespace f4m_1422c8d90 {
namespace Scaleform { namespace GFx { namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances { namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
}}

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const { return 0; }
};

class Value {};

namespace Instances { namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<Value> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

// src: PC_PDB_2019 0x1422c8d90
GlobalSlotIndex Vector_object::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

}} // namespace Instances::fl_vec
}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422c8d90

// @f4 0x1422c8df0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextDynPropIndex   as3_obj_vec_vector_uint.cpp:321
namespace f4m_1422c8e00 {
#pragma warning(disable: 4806)

// src: PC_PDB_2019 0x1422c8e00

namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef uint32_t UInt32;

class AbsoluteIndex;

class GlobalSlotIndex
{
public:
    unsigned long Index;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
    bool IsValid() const { return Index != 0; }
};

class AbsoluteIndex
{
public:
    SPInt Index;

    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

template <typename T>
class VectorBase
{
public:
    virtual ~VectorBase();
    virtual unsigned long GetArraySize() const;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[56];
};
} // namespace fl

namespace fl_vec {

class Vector_uint : public Instances::fl::Object
{
public:
    VectorBase<unsigned long> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

GlobalSlotIndex Vector_uint::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c8e00

// @f4 0x1422c8e60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextPropertyName   as3_obj_vec_vector_string.cpp:313
namespace f4m_1422c8e70 {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c8e70
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                AS3_Value_ReleaseWeakRef(&name);
            else
                AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&name);
        else
            AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c8e70

// @f4 0x1422c8ef0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetNextPropertyName   as3_obj_vec_vector_double.cpp:313
namespace f4m_1422c8f00 {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f00
void Vector_double::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace f4m_1422c8f00

// @f4 0x1422c8f80
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetNextPropertyName   as3_obj_vec_vector_int.cpp:313
namespace f4m_1422c8f90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f90
void Vector_int::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace f4m_1422c8f90

// @f4 0x1422c9010
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextPropertyName   as3_obj_vec_vector_object.cpp:321
namespace f4m_1422c9020 {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9020
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                AS3_Value_ReleaseWeakRef(&name);
            else
                AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&name);
        else
            AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c9020

// @f4 0x1422c90a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextPropertyName   as3_obj_vec_vector_uint.cpp:313
namespace f4m_1422c90b0 {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c90b0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                AS3_Value_ReleaseWeakRef(&name);
            else
                AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&name);
        else
            AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c90b0

// @f4 0x1422c9760
// Scaleform::GFx::AS3::VectorBase<long>::GetValue   as3_obj_vec_vectorbase.h:351
namespace f4m_1422c9770 {
struct Data_1422c9770
{
    uint32_t value;   
    uint32_t unk04;   
    uint64_t unk08;   
};

struct FlagsStruct_1422c9770
{
    uint32_t flags;   
    uint32_t unk04;   
    uint64_t unk08;   
    Data_1422c9770 data; 
};

struct SourceObject_1422c9770
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint32_t* values; 
};

void AS3_Value_ReleaseWeakRef(FlagsStruct_1422c9770* flags);
void AS3_Value_ReleaseInternal(FlagsStruct_1422c9770* flags);

void AS3_VectorBase_GetValue(SourceObject_1422c9770* source, uint32_t index, FlagsStruct_1422c9770* flags)
{
    uint32_t value = source->values[index];
    uint32_t flagsValue = flags->flags;

    int lowBits = (int)(flagsValue & 0x1f);
    if (lowBits > 9)
    {
        if (((uint8_t)(flagsValue >> 9) & 1) != 0)
            AS3_Value_ReleaseWeakRef(flags);
        else
            AS3_Value_ReleaseInternal(flags);
    }

    flags->flags &= 0xffffffe2;
    flags->flags |= 2;

    Data_1422c9770 data;
    data.value = value;
    flags->data = data;
}
}   // namespace f4m_1422c9770

// @f4 0x1422c97c0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::GetValue   as3_obj_vec_vectorbase.h:351
namespace f4m_1422c97d0 {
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
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c97d0
template <class T>
void Scaleform::GFx::AS3::VectorBase<T>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const unsigned int uiValue = static_cast<unsigned int>(m_pData[ind]);
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&v);
        else
            AS3_Value_ReleaseInternal(&v);
    }
    v.Flags &= 0xffffffe3;
    v.Flags |= 3;
    Value::VU temp;
    temp.uiValue = uiValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<unsigned long>;
}   // namespace f4m_1422c97d0

// @f4 0x1422c9820
// Scaleform::GFx::AS3::VectorBase<double>::GetValue   as3_obj_vec_vectorbase.h:351
namespace f4m_1422c9830 {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9830
template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const double dValue = m_pData[ind];
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&v);
        else
            AS3_Value_ReleaseInternal(&v);
    }
    v.Flags &= 0xffffffe4;
    v.Flags |= 4;
    Value::VU temp;
    temp.dValue = dValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<double>;
}   // namespace f4m_1422c9830

// @f4 0x1422c9880
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::GetValue   as3_obj_vec_vectorbase.h:351
namespace f4m_1422c9890 {
struct TableHolder_1422c9890
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;   
};

void AS3_Value_Assign_3(void* target, void* entry);

void AS3_VectorBase_GetValue_2(TableHolder_1422c9890* holder, uint32_t index, void* target)
{
    void* entry = holder->entries[index];
    AS3_Value_Assign_3(target, entry);
}
}   // namespace f4m_1422c9890

// @f4 0x1422c98a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::GetValue   as3_obj_vec_vectorbase.h:351
namespace f4m_1422c98b0 {
extern void AS3_Value_Assign_2(uint64_t, uint64_t);

void AS3_VectorBase_GetValue_3(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  AS3_Value_Assign_2((uint64_t)(argument3), (uint64_t)((uint64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1422c98b0

// @f4 0x1422c98c0
// Scaleform::GFx::AS3::VectorBase<long>::GetValueUnsafe   as3_obj_vec_vectorbase.h:352
namespace f4m_1422c98d0 {
// addr: 0x1422c98d0
// src: reasoned from the instruction sequence

struct TableHolder_1422c98d0 {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint32_t* table;
};

struct Record_1422c98d0 {
    uint64_t first;
    uint64_t second;
};

struct Target_1422c98d0 {
    uint32_t flags;
    uint8_t pad04[12];
    Record_1422c98d0 data;
};

void AS3_VectorBase_GetValueUnsafe(TableHolder_1422c98d0* holder, uint32_t idx, Target_1422c98d0* out)
{
    Record_1422c98d0 local;
    *(uint32_t*)&local.first = holder->table[idx];
    out->flags = (out->flags & 0xFFFFFFE2u) | 2u;
    out->data = local;
}
}   // namespace f4m_1422c98d0

// @f4 0x1422c9900
// Scaleform::GFx::AS3::VectorBase<unsigned long>::GetValueUnsafe   as3_obj_vec_vectorbase.h:352
namespace f4m_1422c9910 {
// addr: 0x1422c9910
// src: reasoned from instruction semantics

struct IndexTable_1422c9910 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* indices;
};

struct Data_1422c9910 {
    uint32_t x;
    uint32_t y;
    uint64_t z;
};

struct FlagsObject_1422c9910 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    Data_1422c9910 data;
};

void AS3_VectorBase_GetValueUnsafe_2(IndexTable_1422c9910* table, uint32_t index, FlagsObject_1422c9910* object)
{
    Data_1422c9910 d;
    d.x = table->indices[index];

    object->flags = (object->flags & 0xffffffe3) | 3;
    object->data = d;
}
}   // namespace f4m_1422c9910

// @f4 0x1422c9940
// Scaleform::GFx::AS3::VectorBase<double>::GetValueUnsafe   as3_obj_vec_vectorbase.h:352
namespace f4m_1422c9950 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value {
public:
    struct V1U {
        double VNumber;
        double VNumber2;
    };
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    V1U value;

    __forceinline void SetNumber(double n) {
        V1U tmp;
        tmp.VNumber = n;
        Flags = (Flags & ~0x1fu) | 4u;
        value = tmp;
    }
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    void* pVM;
    T* Data;
    size_t Size;
    void GetValueUnsafe_1422c9950(uint32_t ind, Value& v) const;
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValueUnsafe_1422c9950(uint32_t ind, Value& v) const {
    v.SetNumber(Data[ind]);
}
}   // namespace f4m_1422c9950

// @f4 0x1422c9980
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::GetValueUnsafe   as3_obj_vec_vectorbase.h:352
namespace f4m_1422c9990 {
struct TableHolder_1422c9990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;   
};

void AS3_Value_AssignUnsafe_3(void* target, void* entry);

void AS3_VectorBase_GetValueUnsafe_3(TableHolder_1422c9990* holder, uint32_t index, void* target)
{
    void* entry = holder->entries[index];
    AS3_Value_AssignUnsafe_3(target, entry);
}
}   // namespace f4m_1422c9990

// @f4 0x1422c99a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::GetValueUnsafe   as3_obj_vec_vectorbase.h:352
namespace f4m_1422c99b0 {
extern void AS3_Value_AssignUnsafe_4(uint64_t, uint64_t);

void AS3_VectorBase_GetValueUnsafe_4(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  AS3_Value_AssignUnsafe_4((uint64_t)(argument3), (uint64_t)((uint64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1422c99b0

// @f4 0x1422c99c0
// Scaleform::GFx::AS3::VM::GetVectorNamespace   as3_vm.h:2328
namespace f4m_1422c99d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b8];
    void* m1b8; // +0x1b8
};


void* AS3_VM_GetVectorNamespace(Object* apArg1)
{
    return apArg1->m1b8;
}
}   // namespace f4m_1422c99d0

// @f4 0x1422c99d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::HasProperty   as3_obj_vec_vector_string.cpp:381
namespace f4m_1422c99e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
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
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool fl_vec_Vector_String_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c99e0

// @f4 0x1422c9a40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::HasProperty   as3_obj_vec_vector_double.cpp:381
namespace f4m_1422c9a50 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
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
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool fl_vec_Vector_double_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9a50

// @f4 0x1422c9ab0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::HasProperty   as3_obj_vec_vector_int.cpp:381
namespace f4m_1422c9ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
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
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool fl_vec_Vector_int_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9ac0

// @f4 0x1422c9b20
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::HasProperty   as3_obj_vec_vector_object.cpp:398
namespace f4m_1422c9b30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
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
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool fl_vec_Vector_object_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9b30

// @f4 0x1422c9b90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::HasProperty   as3_obj_vec_vector_uint.cpp:381
namespace f4m_1422c9ba0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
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
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool fl_vec_Vector_uint_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9ba0

// @f4 0x1422c9d10
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::IndexOf   as3_obj_vec_vectorbase.h:984
namespace f4m_1422c9d20 {
extern uint64_t GFx_AS3_StrictEqual(uint64_t, uint64_t);

void AS3_VectorBase_IndexOf(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4)
{
  char value1;
  uint64_t value2;
  int64_t value3;

  value2 = (uint64_t)argument4;
  if (value2 < *(uint32_t *)(argument1 + 0x20)) {
    value3 = value2 << 5;
    do {
      value1 = (char)GFx_AS3_StrictEqual((uint64_t)(*(int64_t *)(argument1 + 0x18) + value3), (uint64_t)(argument3));
      if (value1 != '\0') {
        *argument2 = (int)value2;
        return;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x20;
    } while (value2 < *(uint32_t *)(argument1 + 0x20));
  }
  *argument2 = 0xffffffff;
  return;
}
}   // namespace f4m_1422c9d20

// @f4 0x1422c9da0
// Scaleform::GFx::AS3::VectorBase<long>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9db0 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<long>;

}
}
}
}   // namespace f4m_1422c9db0

// @f4 0x1422c9e80
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9e90 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<unsigned long>;

}
}
}
}   // namespace f4m_1422c9e90

// @f4 0x1422c9f60
// Scaleform::GFx::AS3::VectorBase<double>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422c9f70 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
    operator double() const
    {
        return value.Number;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<double>;

}
}
}
}   // namespace f4m_1422c9f70

// @f4 0x1422ca050
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422ca060 {
// src: PC_PDB_2019 0x1422ca060
extern "C" void* __cdecl memmove_f(void* dst, const void* src, size_t n);
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {
        if (pObject)
            ++pObject->refCount;
    }
    ~Ptr() throw() {
        T* p = pObject;
        if (p && --p->refCount == 0)
            p->ReleaseNode();
    }
    Ptr(Ptr const& other) throw() {
        T* p = other.pObject;
        if (p)
            ++p->refCount;
        pObject = p;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    const void* pHeap;
    void ResizeNoConstruct(const void* heap, unsigned __int64 size) throw();
};

template <class T, int SID, class Policy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, Policy> D;
};

namespace GFx {
struct ASStringNode {
    char pad[0x18];
    long refCount;
    void ReleaseNode() throw();
};

namespace AS3 {
class Value {
public:
    char pad[16];
    struct VU {
        ASStringNode* pObject;
        char tail[8];
    } value;
};

template <class T>
class VectorBase {
    char base[24];
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
protected:
    void Insert(unsigned __int64 pos, unsigned int argc, Value const* argv);
};

template <>
void VectorBase<Ptr<ASStringNode> >::Insert(unsigned __int64 pos, unsigned int argc, Value const* argv)
{
    unsigned __int64 n = argc;
    if ((unsigned int)n == 0)
        return;

    unsigned __int64 posOffset = pos * sizeof(Ptr<ASStringNode>);
    do {
        ASStringNode* value = argv->value.pObject;
        if (value)
            ++value->refCount;
        ArrayDataBase<Ptr<ASStringNode>, AllocatorDH<Ptr<ASStringNode>, 2>, ArrayDefaultPolicy>& a = ValueA.D;
        unsigned __int64 oldSize = a.Size;
        unsigned __int64 newSize = oldSize + 1;
        a.ResizeNoConstruct(a.pHeap, newSize);
        if (newSize > oldSize) {
            void** p = (void**)a.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            while (count != 0) {
                if (p)
                    *p = 0;
                ++p;
                --count;
            }
        }

        if (pos < a.Size - 1) {
            unsigned char* data = (unsigned char*)a.Data;
            memmove_f(data + posOffset + 8, data + posOffset,
                         (a.Size - pos - 1) * sizeof(Ptr<ASStringNode>));
        }

        Ptr<ASStringNode>* slot = (Ptr<ASStringNode>*)((unsigned char*)a.Data + posOffset);
        if (slot) {
            if (value)
                ++value->refCount;
            slot->pObject = value;
        }
        if (value && --value->refCount == 0)
            value->ReleaseNode();
        posOffset += 8;
        ++argv;
        ++pos;
        --n;
    } while (n != 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca060

// @f4 0x1422ca260
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::InsertAt   sf_array.h:597
namespace f4m_1422ca270 {
// src: PC_PDB_2019 0x1422ca270

// The linker's entry for the block move the array uses.
void memmove_f(void* dst, const void* src, unsigned __int64 count);

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <typename T, int N>
struct AllocatorDH
{
};

template <typename T, typename Allocator, typename Policy>
class ArrayDataDH
{
public:
    void Resize(unsigned __int64 size);

    T* m_pData;               // 0x00
    unsigned __int64 m_size;  // 0x08
};

template <typename Data>
class ArrayBase
{
public:
    void InsertAt(unsigned __int64 index, const long& val);

    Data m_data;  // 0x00
};

typedef ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy> LongArrayData;

void ArrayBase<LongArrayData>::InsertAt(unsigned __int64 index, const long& val)
{
    m_data.Resize(m_data.m_size + 1);

    if (index < m_data.m_size - 1)
        memmove_f(&m_data.m_pData[index + 1], &m_data.m_pData[index],
                      (m_data.m_size - index - 1) * sizeof(long));

    long* pSlot = &m_data.m_pData[index];
    if (pSlot != 0)
        *pSlot = val;
}

template class ArrayBase<LongArrayData>;

}  // namespace Scaleform
}   // namespace f4m_1422ca270

// @f4 0x1422ca2d0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::InsertAt   sf_array.h:597
namespace f4m_1422ca2e0 {
namespace Scaleform
{
struct ArrayDefaultPolicy_2ca2e0
{
};

template <typename T, int N>
struct AllocatorDH_2ca2e0
{
};

template <typename T, typename Allocator, typename Policy>
struct ArrayDataDH
{
    uint64_t Data;
    uint64_t Size;

    void Resize(uint64_t size);
};

template <typename DataT>
class ArrayBase_2ca2e0
{
public:
    void InsertAt(uint64_t index, const unsigned long& val);

    DataT Data;
};
}

void Scaleform_ArrayDataDH_Resize_3(void* obj, uint64_t size);
void memmove_f(void* dst, const void* src, uint64_t size);

// src: PC_PDB_2019 0x1422ca2e0
void Scaleform::ArrayBase_2ca2e0<Scaleform::ArrayDataDH<unsigned long, Scaleform::AllocatorDH_2ca2e0<unsigned long, 2>, Scaleform::ArrayDefaultPolicy_2ca2e0>>::InsertAt(uint64_t index, const unsigned long& val)
{
    uint64_t newSize = Data.Size + 1;
    Scaleform_ArrayDataDH_Resize_3(&Data, newSize);

    uint64_t tailSize = Data.Size - index;
    if (index < Data.Size - 1)
    {
        memmove_f(reinterpret_cast<uint8_t*>(Data.Data) + (index + 1) * 4,
                      reinterpret_cast<uint8_t*>(Data.Data) + index * 4,
                      tailSize * 4 - 4);
    }

    uint32_t* slot = reinterpret_cast<uint32_t*>(Data.Data) + index;
    if (slot != nullptr)
    {
        *slot = val;
    }
}
}   // namespace f4m_1422ca2e0

// @f4 0x1422ca340
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::InsertAt   sf_array.h:597
namespace f4m_1422ca350 {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataDH_Resize(Buffer* object, uint64_t count);
extern "C" void memmove_f(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_InsertAt(Buffer* object, uint64_t index, void* const& source)
{
    Scaleform_ArrayDataDH_Resize(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        memmove_f(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = source;
}
}   // namespace f4m_1422ca350

// @f4 0x1422ca3b0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Insert   sf_array.h:597
namespace f4m_1422ca3c0 {
// src: PDB 1.10.155

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* self, const void* heap, size_t newSize);
extern "C" void* memmove_f(void* dst, const void* src, size_t n);

struct RefObj_1422ca3c0 {
    uint64_t f00[3];
    uint32_t RefCount;
};

struct Ptr_1422ca3c0 {
    RefObj_1422ca3c0* pObject;
    Ptr_1422ca3c0() : pObject(0) {}
    Ptr_1422ca3c0(const Ptr_1422ca3c0& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
};

struct ArrDataDH_1422ca3c0 {
    Ptr_1422ca3c0* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    void Resize(size_t newSize) {
        size_t oldSize = Size;
        Scaleform_ArrayDataBase_ResizeNoConstruct_2(this, pHeap, newSize);
        if (newSize > oldSize) {
            Ptr_1422ca3c0* p = Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (size_t i = 0; i < cnt; ++i, ++p) {
                ::new (p) Ptr_1422ca3c0();
            }
        }
    }
};

struct ArrBase_1422ca3c0 {
    ArrDataDH_1422ca3c0 Data;

    void InsertAt_1422ca3c0(size_t index, const Ptr_1422ca3c0& val);
};

void ArrBase_1422ca3c0::InsertAt_1422ca3c0(size_t index, const Ptr_1422ca3c0& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1) {
        memmove_f(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(Ptr_1422ca3c0));
    }
    ::new (Data.Data + index) Ptr_1422ca3c0(val);
}
}   // namespace f4m_1422ca3c0

// @f4 0x1422ca480
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::InsertMultipleAt   sf_array.h:613
namespace f4m_1422ca490 {
extern "C" void Scaleform_ArrayDataDH_Resize_2(void* self, size_t count);
extern "C" void memmove_f(void* dst, const void* src, size_t count);

struct ArrayBase
{
    int* m_data;
    size_t m_size;
};

// src: PC_PDB_2019 0x1422ca490
void Scaleform_ArrayBase_InsertMultipleAt(ArrayBase* self, size_t index, size_t count, const int& value)
{
    Scaleform_ArrayDataDH_Resize_2(self, self->m_size + count);
    size_t size = self->m_size;
    if (index < size - count)
    {
        memmove_f(self->m_data + index + count, self->m_data + index, (size - index - count) * 4);
    }
    if (count)
    {
        size_t offset = index * 4;
        do
        {
            int* slot = (int*)((char*)self->m_data + offset);
            if (slot)
                *slot = value;
            offset += 4;
        } while (--count != 0);
    }
}
}   // namespace f4m_1422ca490

// @f4 0x1422ca520
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::InsertMultipleAt   sf_array.h:613
namespace f4m_1422ca530 {
// src: PC_PDB_2019 0x1422ca530 (declaration types; members are read and written at byte offsets)

void Scaleform_ArrayDataDH_Resize_3(uint8_t*, uint64_t);
void memmove_f(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_InsertMultipleAt_2(uint8_t* self, uint64_t a1, uint64_t a2, uint8_t* a3)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    Scaleform_ArrayDataDH_Resize_3(self, (*(uint64_t*)(self + 0x8) + a2));
    if ((a1 < (*(uint64_t*)(self + 0x8) - a2))) {
        memmove_f((*(uint64_t*)(self) + ((a1 + a2) * (uint64_t)4)), (*(uint64_t*)(self) + (a1 * (uint64_t)4)), (((*(uint64_t*)(self + 0x8) - a1) - a2) << (uint8_t)0x2), *(uint64_t*)(self));
    }
    if ((a2 != (uint64_t)0)) {
        v0 = (a1 * (uint64_t)4);
        v1 = a2;
        do {
            if (((*(uint64_t*)(self) + v0) != (uint64_t)0)) {
                *(uint32_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)(self) + v0)) = *(uint32_t*)(a3);
            }
            v0 = (v0 + (uint64_t)4);
            v1 = (v1 - (uint64_t)1);
        } while ((v1 != (uint64_t)0));
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
}
}   // namespace f4m_1422ca530

// @f4 0x1422ca5c0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::InsertMultipleAt   sf_array.h:613
namespace f4m_1422ca5d0 {
extern "C" void* memmove(void* dst, const void* src, size_t count);

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {};

template <class T, class A, class P>
struct ArrayDataDH {
    T* pData;
    size_t Size;
    size_t Capacity;
    char reserved[8];

    void Resize(size_t newSize);
};

template <class D>
struct ArrayBase {
    D Data;

    void InsertMultipleAt(size_t index, size_t num, double const& val);
};

} // namespace Scaleform

typedef Scaleform::ArrayBase<Scaleform::ArrayDataDH<double, Scaleform::AllocatorDH<double, 2>, Scaleform::ArrayDefaultPolicy> > DoubleArrayBase;

void DoubleArrayBase::InsertMultipleAt(size_t index, size_t num, double const& val) // src: PC_PDB_2019 0x1422ca5d0
{
    Data.Resize(Data.Size + num);
    if (index < Data.Size - num)
        memmove(Data.pData + index + num, Data.pData + index, (Data.Size - index - num) * sizeof(double));
    for (size_t i = 0; i < num; ++i) {
        double* dest = Data.pData + index + i;
        if (dest)
            *dest = val;
    }
}
}   // namespace f4m_1422ca5d0

// @f4 0x1422ca6d0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Insert   sf_array.h:613
namespace f4m_1422ca6e0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting several copies of one element; later elements move up.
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

namespace GFx {
struct ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};
}

// src: PC_PDB_2019 0x1422ca6e0
template void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::InsertMultipleAt(UPInt index, UPInt num, const ValueType& val);

}
}   // namespace f4m_1422ca6e0

// @f4 0x1422caac0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::LastIndexOf   as3_obj_vec_vectorbase.h:1000
namespace f4m_1422caad0 {
struct SearchElement_1422caad0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
};

struct SearchTable_1422caad0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    SearchElement_1422caad0* elements;       
    uint32_t count;                          
};

bool GFx_AS3_StrictEqual(SearchElement_1422caad0* element, void* context);

void AS3_VectorBase_LastIndexOf(SearchTable_1422caad0* table, int32_t* result, void* context, int32_t startIndex)
{
    uint32_t count = table->count;
    int64_t requested = (int64_t)startIndex;
    int64_t index = (int64_t)count - 1;
    if (requested < index)
        index = requested;

    for (; index >= 0; --index)
    {
        if (GFx_AS3_StrictEqual(&table->elements[index], context))
        {
            *result = (int32_t)index;
            return;
        }
    }

    *result = -1;
}
}   // namespace f4m_1422caad0

// @f4 0x1422cab50
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_String::MakeInstance   as3_obj_vec_vector_string.h:323
namespace f4m_1422cab60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5648[];
extern uint8_t DAT_142ee5dd0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*) throw();
void* fl_vec_Vector_String_MakeInstance(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m0 = DAT_142ee5dd0;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5648;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cab60

// @f4 0x1422cabf0
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_double::MakeInstance   as3_obj_vec_vector_double.h:325
namespace f4m_1422cac00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5b58[];
extern uint8_t DAT_142ee5b80[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*) throw();
void* fl_vec_Vector_double_MakeInstance(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m0 = DAT_142ee5b80;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5b58;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cac00

// @f4 0x1422cac90
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_int::MakeInstance   as3_obj_vec_vector_int.h:323
namespace f4m_1422caca0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5670[];
extern uint8_t DAT_142ee56a0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*) throw();
void* fl_vec_Vector_int_MakeInstance(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m0 = DAT_142ee56a0;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5670;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422caca0

// @f4 0x1422cad30
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::MakeInstance   as3_obj_vec_vector_object.h:332
namespace f4m_1422cad40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee5620[];
extern uint8_t DAT_142ee6020[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*) throw();
void* fl_vec_Vector_object_MakeInstance(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m0 = DAT_142ee6020;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee5620;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cad40

// @f4 0x1422cadd0
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_uint::MakeInstance   as3_obj_vec_vector_uint.h:323
namespace f4m_1422cade0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t DAT_142ee58e8[];
extern uint8_t DAT_142ee5910[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*) throw();
void* fl_vec_Vector_uint_MakeInstance(Object* __restrict apArg1, Object3* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m0 = DAT_142ee5910;
        void* __restrict value3 = (&apArg2->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = apArg2->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = DAT_142ee58e8;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace f4m_1422cade0

// @f4 0x1422cae70
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_String::MakeObject   as3_obj_vec_vector_string.cpp:463
namespace f4m_1422cae80 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5dd0[];
extern unsigned char DAT_142ee5648[];
void fl_Object_ctor_3(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);

void fl_vec_Vector_String_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ee5dd0;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5648;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    AS3_Value_Pick(apArg2, value8);
}
}   // namespace f4m_1422cae80

// @f4 0x1422caf00
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_double::MakeObject   as3_obj_vec_vector_double.cpp:463
namespace f4m_1422caf10 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5b80[];
extern unsigned char DAT_142ee5b58[];
void fl_Object_ctor_3(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);

void fl_vec_Vector_double_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ee5b80;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5b58;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    AS3_Value_Pick(apArg2, value8);
}
}   // namespace f4m_1422caf10

// @f4 0x1422caf90
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_int::MakeObject   as3_obj_vec_vector_int.cpp:463
namespace f4m_1422cafa0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee56a0[];
extern unsigned char DAT_142ee5670[];
void fl_Object_ctor_3(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);

void fl_vec_Vector_int_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ee56a0;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5670;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    AS3_Value_Pick(apArg2, value8);
}
}   // namespace f4m_1422cafa0

// @f4 0x1422cb020
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::MakeObject   as3_obj_vec_vector_object.cpp:495
namespace f4m_1422cb030 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee6020[];
extern unsigned char DAT_142ee5620[];
void fl_Object_ctor_3(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);

void fl_vec_Vector_object_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ee6020;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee5620;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    AS3_Value_Pick(apArg2, value8);
}
}   // namespace f4m_1422cb030

// @f4 0x1422cb0b0
// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_uint::MakeObject   as3_obj_vec_vector_uint.cpp:463
namespace f4m_1422cb0c0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

extern unsigned char DAT_142ee5910[];
extern unsigned char DAT_142ee58e8[];
void fl_Object_ctor_3(Object*, void*);
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);

void fl_vec_Vector_uint_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value8;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ee5910;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)apArg3 + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)apArg3 + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = DAT_142ee58e8;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    AS3_Value_Pick(apArg2, value8);
}
}   // namespace f4m_1422cb0c0

// @f4 0x1422cb140
// Scaleform::GFx::AS3::ArrayBase::OfCorrectType   as3_obj_vec_vectorbase.cpp:225
namespace f4m_1422cb150 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422cb150
CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            return CheckResult(false);
        }
    }
    return CheckResult(true);
}

}
}
}
}   // namespace f4m_1422cb150

// @f4 0x1422cb1d0
// Scaleform::GFx::AS3::ArrayBase::OfCorrectType   as3_obj_vec_vectorbase.h:154
namespace f4m_1422cb1e0 {
extern uint64_t AS3_VM_GetClassTraits(uint64_t, uint64_t);
extern uint64_t ClassTraits_Traits_IsParentTypeOf(uint64_t, uint64_t);

uint8_t * AS3_ArrayBase_OfCorrectType(int64_t argument1,uint8_t *argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t value1;
  uint64_t value2;

  value2 = AS3_VM_GetClassTraits((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument3));
  value1 = (uint8_t)ClassTraits_Traits_IsParentTypeOf((uint64_t)(argument4), (uint64_t)(value2));
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1422cb1e0

// @f4 0x1422cb210
// Scaleform::GFx::AS3::ArrayBase::OfCorrectType   as3_obj_vec_vectorbase.cpp:212
namespace f4m_1422cb220 {
struct Container_1422cb220 {
    uint8_t unk00[0x10];
    void* context;
};

void* AS3_VM_GetClassTraits(void* context, void* entry);
bool ClassTraits_Traits_IsParentTypeOf(void* arg, void* result);

bool* AS3_ArrayBase_OfCorrectType_2(Container_1422cb220* self, bool* result, uint32_t count, void* entries, void* arg)
{
    for (uint32_t i = 0; i < count; i++)
    {
        uint64_t index = i;
        void* entry = (uint8_t*)entries + (index << 5);
        void* value = AS3_VM_GetClassTraits(self->context, entry);
        if (!ClassTraits_Traits_IsParentTypeOf(arg, value))
        {
            *result = false;
            return result;
        }
    }
    *result = true;
    return result;
}
}   // namespace f4m_1422cb220

// @f4 0x1422cb290
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>::Pick   as3_abc_type.h:223
namespace f4m_1422cb2a0 {
// src: PC_PDB_2019 0x1422cb2a0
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
				namespace fl_vec
				{
					class Vector_String : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>;
		}
	}
}
}   // namespace f4m_1422cb2a0

// @f4 0x1422cb2f0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>::Pick   as3_abc_type.h:223
namespace f4m_1422cb300 {
// src: PC_PDB_2019 0x1422cb300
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
				namespace fl_vec
				{
					class Vector_double : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>;
		}
	}
}
}   // namespace f4m_1422cb300

// @f4 0x1422cb350
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>::Pick   as3_abc_type.h:223
namespace f4m_1422cb360 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void* _vftable;
    void* _pad08;
    void* _pad10;
    void* _pad18;
    mutable uint32_t RefCount;

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public RefCountBaseGC<328> {
};

}
}

template <class T>
class SPtr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x1422cb360
    SPtr<T>& Pick(Pickable<T> v)
    {
        if (v.pV != pObject) {
            if (pObject) {
                if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = v.pV;
        }
        return *this;
    }
};

template SPtr<Instances::fl_vec::Vector_int>&
SPtr<Instances::fl_vec::Vector_int>::Pick(Pickable<Instances::fl_vec::Vector_int> v);

}
}
}
}   // namespace f4m_1422cb360

// @f4 0x1422cb3b0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>::Pick   as3_abc_type.h:223
namespace f4m_1422cb3c0 {
// src: PC_PDB_2019 0x1422cb3c0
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
				namespace fl_vec
				{
					class Vector_object : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>;
		}
	}
}
}   // namespace f4m_1422cb3c0

// @f4 0x1422cb410
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>::Pick   as3_abc_type.h:223
namespace f4m_1422cb420 {
// src: PC_PDB_2019 0x1422cb420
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
				namespace fl_vec
				{
					class Vector_uint : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>;
		}
	}
}
}   // namespace f4m_1422cb420

// @f4 0x1422cb470
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::Pop   sf_array.h:531
namespace f4m_1422cb480 {
extern void Scaleform_ArrayDataDH_Resize_2(uint64_t, uint64_t);

uint32_t Scaleform_ArrayBase_Pop_2(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*argument1 + -4 + argument1[1] * 4);
  Scaleform_ArrayDataDH_Resize_2((uint64_t)(argument1), (uint64_t)(argument1[1] + -1));
  return value1;
}
}   // namespace f4m_1422cb480

// @f4 0x1422cb4a0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::Pop   sf_array.h:531
namespace f4m_1422cb4b0 {
extern void Scaleform_ArrayDataDH_Resize_3(uint64_t, uint64_t);

uint32_t Scaleform_ArrayBase_Pop_3(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*argument1 + -4 + argument1[1] * 4);
  Scaleform_ArrayDataDH_Resize_3((uint64_t)(argument1), (uint64_t)(argument1[1] + -1));
  return value1;
}
}   // namespace f4m_1422cb4b0

// @f4 0x1422cb4d0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::Pop   sf_array.h:531
namespace f4m_1422cb4e0 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// The storage of an array allocated from a given heap.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    void PopBack() { Data.Resize(Data.Size - 1); }

    // Removes the last element and returns it.  src: PC_PDB_2019 0x1422cb4e0
    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    ArrayData Data;
};

template class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >;

}
}   // namespace f4m_1422cb4e0

// @f4 0x1422cb500
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Pop   sf_array.h:531
namespace f4m_1422cb510 {
struct RefCounted_1422cb510 {
    uint8_t unk00[0x18];
    long refCount;
};

struct Object_1422cb510 {
    RefCounted_1422cb510** data;
    uint64_t size;
    uint8_t unk10[8];
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*, void*, uint64_t);

RefCounted_1422cb510** Scaleform_ArrayBase_Pop_4(Object_1422cb510* array, RefCounted_1422cb510** __restrict out)
{
    RefCounted_1422cb510** end = array->data + array->size;
    RefCounted_1422cb510* last = end[-1];
    if (last != 0)
        last->refCount++;
    *out = end[-1];

    uint64_t oldSize = array->size;
    uint64_t newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2((void*)array, (void*)array->capacity, newSize);

    if (newSize > oldSize)
    {
        RefCounted_1422cb510** slot = array->data + oldSize;
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0)
        {
            if (slot != 0)
                *slot = 0;
            slot++;
            remaining--;
        }
    }

    return out;
}
}   // namespace f4m_1422cb510

// @f4 0x1422cb5c0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::PopBac   sf_array.h:519
namespace f4m_1422cb5d0 {
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* self, void* src, uint64_t count);

struct Object_1422cb5d0
{
    void** data;       
    uint64_t size;     
    uint64_t unk10;
    void* unk18;
};

void Scaleform_ArrayBase_PopBack(Object_1422cb5d0* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    uint64_t removed = oldSize - newSize;

    Scaleform_ArrayDataBase_ResizeNoConstruct_2(self, self->unk18, removed);

    if (removed > oldSize)
    {
        void** slot = &self->data[oldSize];
        uint64_t remaining = removed - oldSize;
        while (remaining != 0)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace f4m_1422cb5d0

// @f4 0x1422cb6a0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDe   sf_array.h:503
namespace f4m_1422cb6b0 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value3 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *argument2;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)argument2[1];
  }
  return;
}
}   // namespace f4m_1422cb6b0

// @f4 0x1422cb6f0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1422cb700 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_2(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1422cb700

// @f4 0x1422cb740
// Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb750 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const void* pHeap;   // 18
};
}

using namespace Scaleform;
typedef ArrayDataDH<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy> ULongArrayDH;

// src: PC_PDB_2019 0x1422cb750
template void ULongArrayDH::PushBack(const unsigned long& val);
}   // namespace f4m_1422cb750

// @f4 0x1422cb7c0
// Scaleform::ArrayDataDH<long const *,Scaleform::AllocatorDH<long const *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb7d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb7d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::PushBack(const long* const& val);
}
}   // namespace f4m_1422cb7d0

// @f4 0x1422cb840
// Scaleform::ArrayDataDH<unsigned long const *,Scaleform::AllocatorDH<unsigned long const *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb850 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb850
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::PushBack(const unsigned long* const& val);
}
}   // namespace f4m_1422cb850

// @f4 0x1422cb8c0
// Scaleform::ArrayDataDH<double const *,Scaleform::AllocatorDH<double const *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb8d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb8d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::PushBack(const double* const& val);
}
}   // namespace f4m_1422cb8d0

// @f4 0x1422cb940
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb950 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorDH {};

template <class T> class Ptr { public: T* pObject; };

namespace GFx { struct ASStringNode; }

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
    const void* pHeap;      // 0x18

    void PushBack(const T& val);
};

typedef ArrayDataDH<const Ptr<GFx::ASStringNode>*, AllocatorDH<const Ptr<GFx::ASStringNode>*, 2>, ArrayDefaultPolicy> StrPtrArrayData;

// src: PC_PDB_2019 0x1422cb950
template <>
void StrPtrArrayData::PushBack(const Ptr<GFx::ASStringNode>* const& val)
{
    ResizeNoConstruct(pHeap, Size + 1);
    ::new (Data + Size - 1) const Ptr<GFx::ASStringNode>*(val);
}

}
}   // namespace f4m_1422cb950

// @f4 0x1422cb9c0
// Scaleform::ArrayDataDH<Scaleform::GFx::AS3::Value const *,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value const *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cb9d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class Value; } }

    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cb9d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const GFx::AS3::Value*, AllocatorDH<const GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Value* const& val);
}
}   // namespace f4m_1422cb9d0

// @f4 0x1422cba40
// Scaleform::ArrayDataDH<Scaleform::Pair<double,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<double,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cba50 {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void Scaleform_ArrayDataBase_Reserve(int64_t *a1, int64_t *a2, int64_t);

void Scaleform_ArrayDataDH_PushBack(ArrayData *arr, uint64_t *value)
{
    uint64_t newSize = arr->size;
    uint64_t *item = value;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        Scaleform_ArrayDataBase_Reserve((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        Scaleform_ArrayDataBase_Reserve((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
    }
done:
    arr->size = newSize;
    uint64_t *slot = (uint64_t *)((int64_t)arr->data + -0x10 + (int64_t)(newSize * 0x10));
    if (slot != (uint64_t *)0)
    {
        *slot = *item;
        slot[1] = item[1];
    }
    return;
}
}   // namespace f4m_1422cba50

// @f4 0x1422cbac0
// Scaleform::ArrayDataDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::PushBac   sf_array.h:306
namespace f4m_1422cbad0 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_2(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value3 = (int64_t *)(*argument1 + -0x10 + argument1[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *argument2;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)argument2[1];
  }
  return;
}
}   // namespace f4m_1422cbad0

// @f4 0x1422cbb10
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1422cbb20 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_3(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_1422cbb20

// @f4 0x1422cbb60
// Scaleform::GFx::AS3::VectorBase<long>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cbb70 {
// src: PC_PDB_2019 0x1422cbb70
// void Scaleform::GFx::AS3::VectorBase<long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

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
    long AsInt() const { return VInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        long VInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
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
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbb70
template <>
void VectorBase<long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsInt());
    }
}

}
}
}
}   // namespace f4m_1422cbb70

// @f4 0x1422cbd10
// Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack   as3_obj_vec_vectorbase.h:598
namespace f4m_1422cbd20 {
struct RefCounted_1422cedd0;

struct RefCounted_1422cbd20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Object_1422cbd20 {
    uint64_t unk00;
    uint8_t flag;               
    uint8_t unk09[7];
    void* handle;               
    uint8_t unk18[8];
};

struct Local_1422cbd20 {
    uint64_t unk00;
    RefCounted_1422cbd20* ref;  
};

void* VM_Error_ctor(Local_1422cbd20* local, int type, void* handle);
void AS3_VM_ThrowRangeError(void* handle, void* arg);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422cedd0*);
void Scaleform_ArrayDataDH_PushBack_4(void* target, void* arg);

void AS3_VectorBase_PushBack_2(Object_1422cbd20* object, void* arg)
{
    if (object->flag)
    {
        void* handle = object->handle;
        Local_1422cbd20 local;
        void* result = VM_Error_ctor(&local, 0x466, handle);
        AS3_VM_ThrowRangeError(handle, result);
        RefCounted_1422cbd20* ref = local.ref;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422cedd0*)ref);
    }

    if (!object->flag)
        Scaleform_ArrayDataDH_PushBack_4(&object->unk18, arg);
}
}   // namespace f4m_1422cbd20

// @f4 0x1422cbd80
// Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cbd90 {
// src: PC_PDB_2019 0x1422cbd90
// void Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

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
    unsigned long AsUInt() const { return VUInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        unsigned long VUInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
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
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbd90
template <>
void VectorBase<unsigned long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsUInt());
    }
}

}
}
}
}   // namespace f4m_1422cbd90

// @f4 0x1422cc350
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBack   as3_obj_vec_vectorbase.h:598
namespace f4m_1422cc360 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
class ArrayDataDH
{
public:
    void PushBack(const T& val) throw();
    void* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, N>, Policy>
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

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
    char pad[0x20];
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422cc360
template <>
void VectorBase<Value>::PushBack(const Value& v)
{
    if (Fixed)
    {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eSecurityError, *vm));
    }
    if (!Fixed)
        ValueA.PushBack(v);
}


} } }
}   // namespace f4m_1422cc360

// @f4 0x1422cc510
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::PushBack   as3_obj_vec_vector_string.h:116
namespace f4m_1422cc520 {
struct Local_1422cbd20;
struct RefCounted_1422cedd0;

struct RefCounted_1422cc520 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Queue_1422cc520 {
    void** data;
    uint64_t size;
    uint64_t capacity;
    uint64_t unk18;
};

struct Owner_1422cc520 {
    uint8_t unk00[0x48];
    bool flag48;
    uint8_t unk49[7];
    void* unk50;
    Queue_1422cc520 queue;
};
void* VM_Error_ctor(Local_1422cbd20*,int,void*);
void AS3_VM_ThrowRangeError(void* a, void* b);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422cedd0*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*,void*,uint64_t);

void fl_vec_Vector_String_PushBack(Owner_1422cc520* owner, RefCounted_1422cc520* item)
{
    if (item != 0)
        ++item->refCount;

    if (owner->flag48)
    {
        void* ctx = owner->unk50;
        uint8_t local[16];
        void* result = VM_Error_ctor((Local_1422cbd20*)local, 0x466, ctx);
        AS3_VM_ThrowRangeError(ctx, result);
        RefCounted_1422cc520* tmp = *reinterpret_cast<RefCounted_1422cc520**>(local + 8);
        if (--tmp->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1422cedd0*)tmp);
    }

    if (!owner->flag48)
    {
        Queue_1422cc520* queue = &owner->queue;
        Scaleform_ArrayDataBase_ResizeNoConstruct_2((void*)queue, (void*)queue->unk18, queue->size + 1);
        uint64_t index = queue->size - 1;
        RefCounted_1422cc520** slot = reinterpret_cast<RefCounted_1422cc520**>(queue->data) + index;
        if (slot != 0)
        {
            if (item != 0)
                ++item->refCount;
            *slot = item;
        }
    }

    if (item != 0 && --item->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422cedd0*)item);
}
}   // namespace f4m_1422cc520

// @f4 0x1422cc6a0
// Scaleform::GFx::AS3::VectorBase<long>::PushBackUnsafe   as3_obj_vec_vectorbase.h:963
namespace f4m_1422cc6b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142254750
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        long VInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    long AsInt() const { return value.VInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc6b0
template <>
void VectorBase<long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422cc6b0

// @f4 0x1422cc720
// Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBackUnsafe   as3_obj_vec_vectorbase.h:963
namespace f4m_1422cc730 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<unsigned long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x14219bf90
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    // src: PC_PDB_2019 0x14219c9a0
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;

    // src: PC_PDB_2019 0x1422cb750
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<unsigned long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        UInt32 VUInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    UInt32 AsUInt() const { return value.VUInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<unsigned long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc730
template <>
void VectorBase<unsigned long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsUInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422cc730

// @f4 0x1422cc7a0
// Scaleform::GFx::AS3::VectorBase<double>::PushBackUnsafe   as3_obj_vec_vectorbase.h:963
namespace f4m_1422cc7b0 {
// src: PC_PDB_2019 0x1422cc7b0
// void Scaleform::GFx::AS3::VectorBase<double>::PushBackUnsafe(const Value& v) (AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {
namespace AS3 {

class Value
{
public:
    typedef double Number;

    Number AsNumber() const { return value.VNumber; }

    unsigned long Flags;     // 00
    void* Bonus;             // 08
    union VU {
        Number VNumber;
    } value;                 // 10
};

class ArrayBase
{
protected:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const Value& v);

    ArrayDH<T> ValueA;       // 18
};

template <>
void VectorBase<double>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsNumber());
}

}
}
}
}   // namespace f4m_1422cc7b0

// @f4 0x1422cc820
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::PushBackUnsafe   as3_obj_vec_vectorbase.h:1023
namespace f4m_1422cc830 {
struct RefCounted_1422cedd0;

struct RefCounted_1422cc830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Object_1422cc830
{
    RefCounted_1422cc830** data;
    uint64_t size;
};

struct Container_1422cc830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1422cc830 array;
    uint64_t unk28;
    uint64_t unk30;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*,void*,uint64_t);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422cedd0*);

void AS3_VectorBase_PushBackUnsafe(Container_1422cc830* container, void* source)
{
    RefCounted_1422cc830* item = *(RefCounted_1422cc830**)((uint8_t*)source + 0x10);
    if (item != 0)
        ++item->refCount;

    uint64_t index = container->array.size + 1;
    uint64_t count = container->unk30;
    Object_1422cc830* array = &container->array;

    Scaleform_ArrayDataBase_ResizeNoConstruct_2((void*)array, (void*)count, index);

    RefCounted_1422cc830** slot = array->data + (array->size - 1);
    if (slot != 0)
    {
        if (item != 0)
            ++item->refCount;
        *slot = item;
    }

    if (item != 0 && --item->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1422cedd0*)item);
}
}   // namespace f4m_1422cc830

// @f4 0x1422cc980
// Scaleform::GFx::AS3::VectorBase<long>::PushBackValueUnsafe   as3_obj_vec_vectorbase.h:967
namespace f4m_1422cc990 {
void AS3_VectorBase_PushBackUnsafe_2();

void AS3_VectorBase_PushBackValueUnsafe(void)
{
    AS3_VectorBase_PushBackUnsafe_2();
    return;
}
}   // namespace f4m_1422cc990

// @f4 0x1422cc990
// Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBackValueUnsafe   as3_obj_vec_vectorbase.h:967
namespace f4m_1422cc9a0 {
void AS3_VectorBase_PushBackUnsafe_3();

void AS3_VectorBase_PushBackValueUnsafe_2(void)
{
    AS3_VectorBase_PushBackUnsafe_3();
    return;
}
}   // namespace f4m_1422cc9a0

// @f4 0x1422cc9a0
// Scaleform::GFx::AS3::VectorBase<double>::PushBackValueUnsafe   as3_obj_vec_vectorbase.h:967
namespace f4m_1422cc9b0 {
void AS3_VectorBase_PushBackUnsafe_4();

void AS3_VectorBase_PushBackValueUnsafe_3(void)
{
    AS3_VectorBase_PushBackUnsafe_4();
    return;
}
}   // namespace f4m_1422cc9b0

// @f4 0x1422cc9b0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::PushBackValueUnsafe   as3_obj_vec_vectorbase.h:967
namespace f4m_1422cc9c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned __int64 m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

void GFx_ASStringNode_ReleaseNode(void*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*, void*, unsigned __int64);

void AS3_VectorBase_PushBackValueUnsafe_4(Object3* apArg1, Object* apArg2)
{
    Object2* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value = apArg2->m10;
        ++apArg2->m10->m18;
        value2 = (Object2*)value;
    }
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(&apArg1->m18, apArg1->m30, apArg1->m20 + 1);
    Object4* sub = (Object4*)&apArg1->m18;
    if (((uint8_t*)sub->m0 + (sub->m8 - 1) * 8) != 0)
    {
        Object5* value6 = (Object5*)((uint8_t*)sub->m0 + (sub->m8 - 1) * 8);
        if (value2 != 0)
        {
            void* value5 = (uint8_t*)sub->m0 + (sub->m8 - 1) * 8;
            ++value2->m18;
            value6 = (Object5*)value5;
        }
        value6->m0 = value2;
    }
    if (value2 != 0)
    {
        if (--value2->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(value2);
        }
    }
}
}   // namespace f4m_1422cc9c0

// @f4 0x1422cca20
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBackValueUnsafe   as3_obj_vec_vectorbase.h:967
namespace f4m_1422cca30 {
void AS3_VectorBase_PushBackUnsafe_5();

void AS3_VectorBase_PushBackValueUnsafe_5(void)
{
    AS3_VectorBase_PushBackUnsafe_5();
    return;
}
}   // namespace f4m_1422cca30

// @f4 0x1422cca30
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>::Release   as3_abc_type.h:310
namespace f4m_1422cca40 {
// src: PC_PDB_2019 0x1422cca40

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1422cca40(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1422cca40

// @f4 0x1422cca60
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>::Release   as3_abc_type.h:310
namespace f4m_1422cca70 {
// src: PC_PDB_2019 0x1422cca70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1422cca70(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1422cca70

// @f4 0x1422cca90
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::RemoveAt   sf_array.h:578
namespace f4m_1422ccaa0 {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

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
    virtual void unknown060(void* pointer);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void memmove_f(void* destination, const void* source, uint64_t count);

void Scaleform_ArrayBase_RemoveAt_4(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        memmove_f(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace f4m_1422ccaa0

// @f4 0x1422ccb10
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::RemoveAt   sf_array.h:578
namespace f4m_1422ccb20 {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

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
    virtual void unknown060(void* pointer);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void memmove_f(void* destination, const void* source, uint64_t count);

void Scaleform_ArrayBase_RemoveAt_3(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        memmove_f(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace f4m_1422ccb20

// @f4 0x1422ccb90
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::RemoveAt   sf_array.h:578
namespace f4m_1422ccba0 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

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
    virtual void unknown060(void* pointer);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern void* memmove_f(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_5(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_f(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_1422ccba0

// @f4 0x1422ccc10
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Remove   sf_array.h:578
namespace f4m_1422ccc20 {
struct RefCounted_1422cedd0;

void* memmove_f(void* dest, const void* src, uint64_t count);
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void*, void*, uint64_t);
void GFx_ASStringNode_ReleaseNode(RefCounted_1422cedd0*);

struct Element_1422ccc20 {
    uint8_t unk00[0x18];
    int refCount;
};

struct PtrArray_1422ccc20 {
    void** data;
    uint64_t size;
    uint64_t unk10;
    void* unk18;
};

void Scaleform_ArrayBase_RemoveAt(PtrArray_1422ccc20* array, uint64_t index)
{
    if (array->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array->unk18, 0);
        return;
    }

    Element_1422ccc20* element = (Element_1422ccc20*)array->data[index];
    if (element != 0)
    {
        if (--element->refCount == 0)
            GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1422cedd0*>(element));
    }

    void** data = array->data;
    uint64_t size = array->size;
    memmove_f(&data[index], &data[index + 1], (size - index - 1) * 8);
    --array->size;
}
}   // namespace f4m_1422ccc20

// @f4 0x1422ccc90
// Scaleform::GFx::AS3::VectorBase<long>::RemoveAt   as3_obj_vec_vectorbase.h:458
namespace f4m_1422ccca0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_4(void*, uint64_t, int32_t);

void* AS3_VectorBase_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_4(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccca0

// @f4 0x1422cccd0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::RemoveAt   as3_obj_vec_vectorbase.h:458
namespace f4m_1422ccce0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_3(void*, uint64_t, int32_t);

void* AS3_VectorBase_RemoveAt_2(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_3(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccce0

// @f4 0x1422ccd10
// Scaleform::GFx::AS3::VectorBase<double>::RemoveAt   as3_obj_vec_vectorbase.h:458
namespace f4m_1422ccd20 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_5(void*, uint64_t, int32_t);

void* AS3_VectorBase_RemoveAt_3(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_5(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccd20

// @f4 0x1422ccd50
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::RemoveAt   as3_obj_vec_vectorbase.h:458
namespace f4m_1422ccd60 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt(void*, uint64_t, int32_t);

void* AS3_VectorBase_RemoveAt_4(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccd60

// @f4 0x1422ccd90
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::RemoveAt   as3_obj_vec_vectorbase.h:458
namespace f4m_1422ccda0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_2(void*, uint64_t, int32_t);

void* AS3_VectorBase_RemoveAt_5(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_2(&apArg1->m18, apArg3, apArg3);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1422ccda0

// @f4 0x1422ccdd0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::RemoveAt   as3_obj_vec_vector_string.h:130
namespace f4m_1422ccde0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt(void*, uint64_t, int32_t) throw();
void* fl_vec_Vector_String_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccde0

// @f4 0x1422cce10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::RemoveAt   as3_obj_vec_vector_double.h:129
namespace f4m_1422cce20 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_5(void*, uint64_t, int32_t) throw();
void* fl_vec_Vector_double_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_5(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422cce20

// @f4 0x1422cce50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::RemoveAt   as3_obj_vec_vector_int.h:130
namespace f4m_1422cce60 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_4(void*, uint64_t, int32_t) throw();
void* fl_vec_Vector_int_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_4(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422cce60

// @f4 0x1422cce90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::RemoveAt   as3_obj_vec_vector_object.h:139
namespace f4m_1422ccea0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_2(void*, uint64_t, int32_t) throw();
void* fl_vec_Vector_object_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_2(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccea0

// @f4 0x1422cced0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::RemoveAt   as3_obj_vec_vector_uint.h:130
namespace f4m_1422ccee0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_3(void*, uint64_t, int32_t) throw();
void* fl_vec_Vector_uint_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int apArg3)
{
    if ((uint32_t)apArg3 >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_3(&apArg1->m58, apArg3, apArg3);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace f4m_1422ccee0

// @f4 0x1422ccf10
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt   sf_array.h:558
namespace f4m_1422ccf20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace f4m_1422ccf20

// @f4 0x1422ccfa0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt   sf_array.h:558
namespace f4m_1422ccfb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt_2(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace f4m_1422ccfb0

// @f4 0x1422cd030
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt   sf_array.h:558
namespace f4m_1422cd040 {
struct Object_1422cd040 {
    uint64_t* data;        
    uint64_t size;         
    uint64_t capacity;     
};

struct Allocator_1422cd040 {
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

extern Allocator_1422cd040* Scaleform_Memory_pGlobalHeap;
void* memmove_f(void*, const void*, uint64_t);

void Scaleform_ArrayBase_RemoveMultipleAt_3(Object_1422cd040* array, uint64_t index, uint64_t count)
{
    uint64_t size = array->size;
    if (size == count)
    {
        if (size != 0)
        {
            if ((array->capacity & ~1ULL) > 0)
            {
                if (array->data != 0)
                {
                    Scaleform_Memory_pGlobalHeap->unk60(array->data);
                    array->data = nullptr;
                }
                array->capacity = 0;
            }
        }
        array->size = 0;
    }
    else
    {
        memmove_f(array->data + index, array->data + index + count, (size - index - count) * 8);
        array->size -= count;
    }
}
}   // namespace f4m_1422cd040

// @f4 0x1422cd0c0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Remove   sf_array.h:558
namespace f4m_1422cd0d0 {
struct ASStringNode_2cd0d0 {
    char pad00[0x18];
    int32_t refCount;
};

extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode_2cd0d0* node) throw();

struct ScaleformPtrASStringNode {
    ASStringNode_2cd0d0* ptr;
};

struct ScaleformArrayDataBase {
    ScaleformPtrASStringNode* data;
    uint64_t size;
    char pad10[8];
    uint64_t capacity;
};

struct ScaleformArrayDataDH {
    ScaleformArrayDataBase base;
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_2(ScaleformArrayDataBase* data, const void* value, uint64_t count) throw();

extern "C" void* memmove_f(void* destination, const void* source, uint64_t count) throw();

namespace Scaleform {
namespace GFx {
class ASStringNode_2cd0d0;
}
template<class T> class Ptr;
template<class T, class A, class P> class ArrayDataDH;
class ArrayDefaultPolicy;
template<class T, int N> class AllocatorDH;

template<class Data>
class ArrayBase {
public:
    void RemoveMultipleAt(uint64_t index, uint64_t num);
};
}

// src: PC_PDB_2019 0x1422cd0d0
void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    ScaleformArrayDataDH* data = (ScaleformArrayDataDH*)this;
    if (data->base.size == num) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_2(&data->base, (const void*)data->base.capacity, 0);
        return;
    }
    ScaleformPtrASStringNode* end = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data - 8 + (index + num) * 8);
    if (num != 0) {
        uint64_t remaining = num;
        do {
            ASStringNode_2cd0d0* node = end->ptr;
            if (node != nullptr) {
                if (--node->refCount == 0) {
                    GFx_ASStringNode_ReleaseNode(node);
                }
            }
            --end;
            --remaining;
        } while (remaining != 0);
    }
    ScaleformPtrASStringNode* begin = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + index * 8);
    ScaleformPtrASStringNode* tail = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + (index + num) * 8);
    uint64_t tailCount = data->base.size - index - num;
    memmove_f(begin, tail, tailCount * 8);
    data->base.size -= num;
}
}   // namespace f4m_1422cd0d0

// @f4 0x1422cd180
// Scaleform::ArrayDataBase<long const *,Scaleform::AllocatorDH<long const *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd190 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1422cd190
template <>
void ArrayDataBase<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const long*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (const long**)Allocator::Realloc(Data, sizeof(const long*) * newCapacity);
        } else {
            Data = (const long**)Allocator::Alloc(pheapAddr, sizeof(const long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd190

// @f4 0x1422cd230
// Scaleform::ArrayDataBase<unsigned long const *,Scaleform::AllocatorDH<unsigned long const *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd240 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1422cd240
template <>
void ArrayDataBase<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const unsigned long*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (const unsigned long**)Allocator::Realloc(Data, sizeof(const unsigned long*) * newCapacity);
        } else {
            Data = (const unsigned long**)Allocator::Alloc(pheapAddr, sizeof(const unsigned long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd240

// @f4 0x1422cd2e0
// Scaleform::ArrayDataBase<double const *,Scaleform::AllocatorDH<double const *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd2f0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1422cd2f0
	template <>
	void ArrayDataBase<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<const double*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (const double**)AllocatorDH<const double*, 2>::Realloc(Data, sizeof(const double*) * capacity);
			else
				Data = (const double**)AllocatorDH<const double*, 2>::Alloc(pheapAddr, sizeof(const double*) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1422cd2f0

// @f4 0x1422cd390
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd3a0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd3a0
template <>
void ArrayDataBase<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Realloc(Data, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        } else {
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd3a0

// @f4 0x1422cd440
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Value const *,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value const *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd450 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd450
template <>
void ArrayDataBase<const Scaleform::GFx::AS3::Value*, AllocatorDH<const Scaleform::GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::GFx::AS3::Value*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Realloc(Data, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        } else {
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd450

// @f4 0x1422cd4f0
// Scaleform::ArrayDataBase<Scaleform::Pair<double,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<double,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd500 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd500
template <>
void ArrayDataBase<Scaleform::Pair<double, unsigned long>, AllocatorDH<Scaleform::Pair<double, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Pair<double, unsigned long>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Realloc(Data, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        } else {
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd500

// @f4 0x1422cd590
// Scaleform::ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::Reser   sf_array.h:114
namespace f4m_1422cd5a0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class ASString;
}
}

namespace Scaleform {
template <class F, class S>
struct Pair;
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd5a0
template <>
void ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> Entry;
    typedef AllocatorDH<Entry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Entry*)Allocator::Realloc(Data, 16 * newCapacity);
        } else {
            Data = (Entry*)Allocator::Alloc(pheapAddr, 16 * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd5a0

// @f4 0x1422cd630
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422cd640 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd640
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd640

// @f4 0x1422cd700
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy> >::Resize   sf_array.h:458
namespace f4m_1422cd710 {
namespace Scaleform
{
	namespace GFx { struct ASStringNode; }

	template <class C> class Ptr
	{
	public:
		Ptr() : pObject(0) {}
		C* pObject;
	};

	struct ArrayDefaultPolicy { size_t Capacity; };

	template <class T, int SID>
	struct AllocatorDH
	{
		static void ConstructArray(void* p, size_t count)
		{
			T* pdata = static_cast<T*>(p);
			for (size_t i = 0; i < count; ++i, ++pdata)
				::new (pdata) T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void Resize(size_t newSize)
		{
			size_t oldSize = this->Size;
			this->ResizeNoConstruct(pHeap, newSize);
			if (newSize > oldSize)
				Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
		}
		const void* pHeap;
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		void Resize(size_t newSize);
		ArrayData Data;
	};

	// src: PC_PDB_2019 0x1422cd710
	template <>
	void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::Resize(size_t newSize)
	{
		Data.Resize(newSize);
	}
}
}   // namespace f4m_1422cd710

// @f4 0x1422cd760
// Scaleform::ArrayDataDH<long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:298
namespace f4m_1422cd770 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cd770
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1422cd770

// @f4 0x1422cd7d0
// Scaleform::ArrayDataDH<double,Scaleform::AllocatorDH<double,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:298
namespace f4m_1422cd7e0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    void ResizeNoConstructImpl(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Allocator = AllocatorDH<T, 2>, class SizePolicy = ArrayDefaultPolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize);
    const void* pHeap;   // 18
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1422cd7e0
template <>
void ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::Resize(size_t newSize) {
    this->ResizeNoConstructImpl(pHeap, newSize);
}
}   // namespace f4m_1422cd7e0

// @f4 0x1422cd840
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:298
namespace f4m_1422cd850 {
// src: PC_PDB_2019 0x1422cd850
// Scaleform ArrayDataDH::Resize: grow storage then zero the new element slots.

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* self, const void* heap, unsigned __int64 newSize);

struct ArrayData
{
    void** data;
    unsigned __int64 size;
    unsigned __int64 capacityAndFlags;
    const void* heap;
};

void Scaleform_ArrayDataDH_Resize_4(ArrayData* self, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = self->size;
    unsigned __int64 count = newSize;
    ArrayData* array = self;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array->heap, count);
    if (count <= oldSize)
        return;
    void** first = array->data + oldSize;
    count -= oldSize;
    if (count == 0)
        return;
    void* zero = nullptr;
    do
    {
        if (first != nullptr)
            *first = zero;
        ++first;
    } while (--count != 0);
}
}   // namespace f4m_1422cd850

// @f4 0x1422cd960
// Scaleform::GFx::AS3::VectorBase<double>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cd970 {
// src: PC_PDB_2019 0x1422cd970 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed())
        {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<double>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd970

// @f4 0x1422cdce0
// Scaleform::ArrayDataBase<long const *,Scaleform::AllocatorDH<long const *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cdcf0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_2(ArrData* self, void* heap, uint64_t newCap);

void target_1422cdcf0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cdcf0

// @f4 0x1422cdd40
// Scaleform::ArrayDataBase<unsigned long const *,Scaleform::AllocatorDH<unsigned long const *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cdd50 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_3(ArrData* self, void* heap, uint64_t newCap);

void target_1422cdd50(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_3(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_3(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cdd50

// @f4 0x1422cdda0
// Scaleform::ArrayDataBase<double const *,Scaleform::AllocatorDH<double const *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cddb0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_4(ArrData* self, void* heap, uint64_t newCap);

void target_1422cddb0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_4(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_4(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cddb0

// @f4 0x1422cde00
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode> const *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoCon   sf_array.h:176
namespace f4m_1422cde10 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_5(ArrData* self, void* heap, uint64_t newCap);

void target_1422cde10(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_5(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_5(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cde10

// @f4 0x1422cde60
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Value const *,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value const *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cde70 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_6(ArrData* self, void* heap, uint64_t newCap);

void target_1422cde70(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_6(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_6(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cde70

// @f4 0x1422cdec0
// Scaleform::ArrayDataBase<Scaleform::Pair<double,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<double,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cded0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1422cded0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cded0

// @f4 0x1422cdf20
// Scaleform::ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,Scaleform::AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString,unsigned long>,2>,Scaleform::ArrayDefaultPolicy>::Resiz   sf_array.h:176
namespace f4m_1422cdf30 {
// src: PDB 1.10.155

extern "C" void GFx_ASStringNode_ReleaseNode(void* p);
extern "C" void Scaleform_ArrayDataBase_Reserve_7(void* self, const void* heap, size_t newCap);

struct ASStringNode_1422cdf30 {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct Pair_1422cdf30 {
    ASStringNode_1422cdf30* pNode;
    uint32_t val;
    uint32_t unk0c;
    ~Pair_1422cdf30() {
        pNode->Release();
    }
};

struct ArrBase_1422cdf30 {
    Pair_1422cdf30* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct_1422cdf30(const void* pheapAddr, size_t newSize);
};

void ArrBase_1422cdf30::ResizeNoConstruct_1422cdf30(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Pair_1422cdf30* p = Data + newSize + count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~Pair_1422cdf30();
        }
        if (newSize < (Capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_7(this, pheapAddr, newSize);
        }
    } else if (newSize > Capacity) {
        Scaleform_ArrayDataBase_Reserve_7(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace f4m_1422cdf30

// @f4 0x1422cdfe0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422cdff0 {
namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    __declspec(nothrow) void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorDH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::ASStringNode> StringPtr;

// src: PC_PDB_2019 0x1422cdff0
template <>
void ArrayDataBase<StringPtr, AllocatorDH<StringPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorDH<StringPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1422cdff0

// @f4 0x1422ce8d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::Set   as3_obj_vec_vector_string.h:128
namespace f4m_1422ce8e0 {
namespace Scaleform {

template <class T>
class Ptr
{
};

namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 string vector; the base operation lives at 0x40.
class Vector_String
{
public:
    CheckResult fl_vec_Vector_String_Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];     // 0x00
    Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> > Base;     // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce8e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fl_vec_Vector_String_Set(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce8e0

// @f4 0x1422ce900
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::Set   as3_obj_vec_vector_double.h:127
namespace f4m_1422ce910 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 double vector; the base operation lives at 0x40.
class Vector_double
{
public:
    CheckResult fl_vec_Vector_double_Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<double> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce910
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::fl_vec_Vector_double_Set(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce910

// @f4 0x1422ce930
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::Set   as3_obj_vec_vector_int.h:128
namespace f4m_1422ce940 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// the AS3 int vector; the base operation lives at 0x40.
class Vector_int
{
public:
    CheckResult fl_vec_Vector_int_Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<long> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce940
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::fl_vec_Vector_int_Set(
    unsigned long index, Scaleform::GFx::AS3::Value const& value, Scaleform::GFx::AS3::ClassTraits::Traits const& traits)
{
    return Base.Set(index, value, traits);
}
}   // namespace f4m_1422ce940

// @f4 0x1422ce960
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::Set   as3_obj_vec_vector_object.h:137
namespace f4m_1422ce970 {
// src: PC_PDB_2019 0x1422ce970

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

class Vector_object : public VectorCommon, public VectorBase<Value>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_object::Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr)
{
    return VectorBase<Value>::Set(ind, cons, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422ce970

// @f4 0x1422ce9a0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::SetProperty   as3_obj_vec_vector_string.cpp:332
namespace f4m_1422ce9b0 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[66];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> V;

    CheckResult fl_vec_Vector_String_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::fl_vec_Vector_String_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ce9b0

// @f4 0x1422cea30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::SetProperty   as3_obj_vec_vector_double.cpp:332
namespace f4m_1422cea40 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[63];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<double> V;

    CheckResult fl_vec_Vector_double_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::fl_vec_Vector_double_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cea40

// @f4 0x1422ceac0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::SetProperty   as3_obj_vec_vector_int.cpp:332
namespace f4m_1422cead0 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[64];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<long> V;

    CheckResult fl_vec_Vector_int_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::fl_vec_Vector_int_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cead0

// @f4 0x1422ceb50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::SetProperty   as3_obj_vec_vector_object.cpp:340
namespace f4m_1422ceb60 {
struct CheckResult
{
    uint8_t value;
};

struct VMHolder
{
    uint8_t pad0[0x80];
    void* vm;
};

struct TraitsHolder
{
    uint8_t pad0[0xd0];
    void* traits;
};

struct TraitsObject
{
    uint8_t pad0[0x28];
    TraitsHolder* traits;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct ErrorState
{
    uint8_t pad0[0x8];
    RefNode* node;
};

extern "C" {
    CheckResult* GFx_AS3_GetVectorInd(CheckResult* result, void* prop_name, uint32_t* ind, void* value);
    TraitsObject* AS3_Traits_GetConstructor(void* vm);
    void* VM_Error_ctor(void* error, int id, void* vm);
    void AS3_VM_ThrowReferenceError(void* vm, void* error);
    void GFx_ASStringNode_ReleaseNode(RefNode* node);
    void AS3_VectorBase_Set(void* vector, CheckResult* result, uint32_t ind, void* value, void* traits);
}

class Vector_object
{
public:
    CheckResult* fl_vec_Vector_object_SetProperty(CheckResult* result, void* prop_name, void* value);

private:
    uint8_t pad0[0x28];
    VMHolder* vm;
    uint8_t pad30[0x10];
    uint8_t V;
};

CheckResult* Vector_object::fl_vec_Vector_object_SetProperty(CheckResult* result, void* prop_name, void* value)
{
    CheckResult checkResult;
    uint32_t ind;
    ErrorState errorState;

    CheckResult* check = GFx_AS3_GetVectorInd(&checkResult, prop_name, &ind, value);
    if (check->value != 0)
    {
        TraitsObject* traitsObject = AS3_Traits_GetConstructor(vm);
        AS3_VectorBase_Set(&V, result, ind, value, traitsObject->traits->traits);
        return result;
    }

    void* vmPtr = vm->vm;
    void* error = VM_Error_ctor(&errorState, 0x420, vmPtr);
    AS3_VM_ThrowReferenceError(vmPtr, error);

    RefNode* node = errorState.node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);

    result->value = 0;
    return result;
}
}   // namespace f4m_1422ceb60

// @f4 0x1422cec10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::SetProperty   as3_obj_vec_vector_uint.cpp:332
namespace f4m_1422cec20 {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[65];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<unsigned long> V;

    CheckResult fl_vec_Vector_uint_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::fl_vec_Vector_uint_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cec20

// @f4 0x1422ceca0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>::SetPtr   as3_abc_type.h:250
namespace f4m_1422cecb0 {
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
}   // namespace f4m_1422cecb0

// @f4 0x1422ced20
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>::SetPtr   as3_abc_type.h:250
namespace f4m_1422ced30 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_2(uint64_t* arg1, uint64_t arg2)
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
}   // namespace f4m_1422ced30

// @f4 0x1422cedc0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::SetUnsafe   as3_obj_vec_vectorbase.h:1016
namespace f4m_1422cedd0 {
struct RefCounted_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct SlotArray_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_1422cedd0** items;  
};

struct Source_1422cedd0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1422cedd0* value;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1422cedd0* object);

void AS3_VectorBase_SetUnsafe(SlotArray_1422cedd0* array, uint32_t index, Source_1422cedd0* source)
{
    RefCounted_1422cedd0* incoming = source->value;
    RefCounted_1422cedd0** slot = &array->items[index];

    if (incoming != 0)
        ++incoming->refCount;

    RefCounted_1422cedd0* previous = *slot;
    if (previous != 0 && --previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_1422cedd0

// @f4 0x1422cfa90
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fixedGet   as3_obj_vec_vector_string.cpp:169
namespace f4m_1422cfaa0 {
struct Record_1422cfaa0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_String_fixedGet(const Record_1422cfaa0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfaa0

// @f4 0x1422cfaa0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::fixedGet   as3_obj_vec_vector_double.cpp:169
namespace f4m_1422cfab0 {
struct Record_1422cfab0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_double_fixedGet(const Record_1422cfab0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfab0

// @f4 0x1422cfab0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::fixedGet   as3_obj_vec_vector_int.cpp:169
namespace f4m_1422cfac0 {
struct Record_1422cfac0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_int_fixedGet(const Record_1422cfac0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfac0

// @f4 0x1422cfac0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fixedGet   as3_obj_vec_vector_object.cpp:170
namespace f4m_1422cfad0 {
struct Record_1422cfad0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_object_fixedGet(const Record_1422cfad0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfad0

// @f4 0x1422cfad0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::fixedGet   as3_obj_vec_vector_uint.cpp:169
namespace f4m_1422cfae0 {
struct Record_1422cfae0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_uint_fixedGet(const Record_1422cfae0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_1422cfae0

// @f4 0x1422cfae0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fixedSet   as3_obj_vec_vector_string.cpp:162
namespace f4m_1422cfaf0 {
struct Record_1422cfaf0
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_String_fixedSet(Record_1422cfaf0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfaf0

// @f4 0x1422cfaf0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::fixedSet   as3_obj_vec_vector_double.cpp:162
namespace f4m_1422cfb00 {
struct Record_1422cfb00
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_double_fixedSet(Record_1422cfb00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb00

// @f4 0x1422cfb00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::fixedSet   as3_obj_vec_vector_int.cpp:162
namespace f4m_1422cfb10 {
struct Record_1422cfb10
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_int_fixedSet(Record_1422cfb10* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb10

// @f4 0x1422cfb10
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::fixedSet   as3_obj_vec_vector_object.cpp:163
namespace f4m_1422cfb20 {
struct Record_1422cfb20
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_object_fixedSet(Record_1422cfb20* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb20

// @f4 0x1422cfb20
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::fixedSet   as3_obj_vec_vector_uint.cpp:162
namespace f4m_1422cfb30 {
struct Record_1422cfb30
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void fl_vec_Vector_uint_fixedSet(Record_1422cfb30* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_1422cfb30

// @f4 0x1422cfb30
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::lengthGet   as3_obj_vec_vector_string.cpp:149
namespace f4m_1422cfb40 {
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
    void fl_vec_Vector_String_lengthGet(unsigned long& result);
};

void Vector_uint::fl_vec_Vector_String_lengthGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace f4m_1422cfb40

// @f4 0x1422cfb40
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthGet   as3_obj_vec_vector_double.cpp:149
namespace f4m_1422cfb50 {
// src: PC_PDB_2019 0x1422cfb50

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

class Vector_object
{
public:
    struct VectorBase
    {
        unsigned char unk00[0x20];
        unsigned long Size;
    };

    unsigned char unk00[0x40];
    VectorBase V;

    void lengthGet(unsigned long& result);
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet(unsigned long& result)
{
    result = V.Size;
}
}   // namespace f4m_1422cfb50

// @f4 0x1422cfb50
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet   as3_obj_vec_vector_int.cpp:149
namespace f4m_1422cfb60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

// Vector_int: 120 bytes; the vector data (VectorBase<long> V) starts at 64 and
// the element count lives at 96.
class Vector_int {
public:
    void lengthGet(unsigned long& result);

private:
    unsigned long unk00, unk04, unk08, unk0C;
    unsigned long unk10, unk14, unk18, unk1C;
    unsigned long unk20, unk24, unk28, unk2C;
    unsigned long unk30, unk34, unk38, unk3C;
    unsigned long unk40, unk44, unk48, unk4C;
    unsigned long unk50, unk54, unk58, unk5C;
    unsigned long length; // 0x60
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422cfb60
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet(unsigned long& result)
{
    result = length;
}
}   // namespace f4m_1422cfb60

// @f4 0x1422cfb60
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet   as3_obj_vec_vector_object.cpp:150
namespace f4m_1422cfb70 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned __int64 prefix[12]; unsigned long length; void lengthGet(unsigned long& result); };
// src: PC_PDB_2019 0x1422cfb70
void Vector_uint::lengthGet(unsigned long& result) { result = length; }
} } } } }
}   // namespace f4m_1422cfb70

// @f4 0x1422cfb70
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthGet   as3_obj_vec_vector_uint.cpp:149
namespace f4m_1422cfb80 {
// src: PC_PDB_2019 0x1422cfb80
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
    void fl_vec_Vector_uint_lengthGet(unsigned long& result);
};

void Vector_uint::fl_vec_Vector_uint_lengthGet(unsigned long& result)
{
    result = V.Length;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cfb80

// @f4 0x1422cfb80
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::lengthSet   as3_obj_vec_vector_string.cpp:155
namespace f4m_1422cfb90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pointer;
};

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    uint8_t unknown000[0x4];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(uint64_t count);
};

struct Value
{
    uint8_t unknown000[0x10];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    uint8_t unknown000[0x40];
    VectorBase<Ptr<ASStringNode> > V;

    void fl_vec_Vector_String_lengthSet(const Value& result, unsigned long value);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::fl_vec_Vector_String_lengthSet(const Value& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfb90

// @f4 0x1422cfba0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet   as3_obj_vec_vector_double.cpp:155
namespace f4m_1422cfbb0 {
// src: PC_PDB_2019 0x1422cfbb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet
// Sets the length of the vector, ignoring the resize check result.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfbb0

// @f4 0x1422cfbc0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthSet   as3_obj_vec_vector_int.cpp:155
namespace f4m_1422cfbd0 {
// src: PC_PDB_2019 0x1422cfbd0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet
// Sets the length of the vector, ignoring the resize check result.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<long> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace f4m_1422cfbd0

// @f4 0x1422cfbe0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet   as3_obj_vec_vector_object.cpp:156
namespace f4m_1422cfbf0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned long m_flags;  // 0x00
            };

            class CheckResult
            {
            public:
                unsigned int m_code;  // 0x00
            };

            template <class T>
            class VectorBase
            {
            public:
                CheckResult Resize(unsigned __int64 size);
            };
        }
    }
}

void fl_vec_Vector_object_lengthSet(void* pThis, const Scaleform::GFx::AS3::Value& result, unsigned int value)
{
    ((Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>*)((char*)pThis + 0x40))->Resize(value);
}
}   // namespace f4m_1422cfbf0

// @f4 0x1422cfc00
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthSet   as3_obj_vec_vector_uint.cpp:155
namespace f4m_1422cfc10 {
// src: PC_PDB_2019 0x1422cfc10
//
// Vector_uint::lengthSet: the length setter only has to resize the typed vector
// base, which answers with a result the setter drops.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

class CheckResult
{
};

template <typename T>
class VectorBase
{
public:
	CheckResult Resize(unsigned __int64 value);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
	void lengthSet(const Value& result, unsigned long value);

private:
	unsigned char m_instanceState[0x40];
	VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthSet(const Scaleform::GFx::AS3::Value& result,
                                                                  unsigned long value)
{
	m_base.Resize(value);
}
}   // namespace f4m_1422cfc10

// @f4 0x142b228c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,3,bool>::Method''   as3_obj_vec_vector_string.cpp:115
namespace f4m_142b228d0 {
struct CallbackBaseFirst142b228d0 { int firstBase; };
struct CallbackBaseSecond142b228d0 { int secondBase; };
class CallbackOwner142b228d0 : public CallbackBaseFirst142b228d0, public CallbackBaseSecond142b228d0 {
public:
    void fl_vec_Vector_String_fixedGet();
};
extern void (CallbackOwner142b228d0::*AS3_ThunkFunc0_Method_3)();

void init_Method()
{
    AS3_ThunkFunc0_Method_3 = &CallbackOwner142b228d0::fl_vec_Vector_String_fixedGet;
}
}   // namespace f4m_142b228d0

// @f4 0x142b228f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,4,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_string.cpp:116
namespace f4m_142b22900 {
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
    void fl_vec_Vector_String_AS3toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_4)();

// stores a pointer to member
void init_Method_2()
{
    AS3_ThunkFunc0_Method_4 = &PmfOwner::fl_vec_Vector_String_AS3toString;
}
}   // namespace f4m_142b22900

// @f4 0x142b22920
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,5,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_string.cpp:117
namespace f4m_142b22930 {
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
    void fl_vec_Vector_String_AS3toLocaleString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_5)();

// stores a pointer to member
void init_Method_3()
{
    AS3_ThunkFunc0_Method_5 = &PmfOwner::fl_vec_Vector_String_AS3toLocaleString;
}
}   // namespace f4m_142b22930

// @f4 0x142b22950
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,0,unsigned long>::Method''   as3_obj_vec_vector_string.cpp:112
namespace f4m_142b22960 {
struct CallbackBaseFirst142b22960 { int firstBase; };
struct CallbackBaseSecond142b22960 { int secondBase; };
class CallbackOwner142b22960 : public CallbackBaseFirst142b22960, public CallbackBaseSecond142b22960 {
public:
    void fl_vec_Vector_String_lengthGet();
};
extern void (CallbackOwner142b22960::*AS3_ThunkFunc0_Method_6)();

void init_Method_4()
{
    AS3_ThunkFunc0_Method_6 = &CallbackOwner142b22960::fl_vec_Vector_String_lengthGet;
}
}   // namespace f4m_142b22960

// @f4 0x142b22980
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >::M   as3_obj_vec_vector_string.cpp:128
namespace f4m_142b22990 {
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
    void fl_vec_Vector_String_AS3reverse();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_7)();

// stores a pointer to member
void init_Method_5()
{
    AS3_ThunkFunc0_Method_7 = &PmfOwner::fl_vec_Vector_String_AS3reverse;
}
}   // namespace f4m_142b22990

// @f4 0x142b229b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,17,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_string.cpp:129
namespace f4m_142b229c0 {
struct CallbackBaseFirst142b229c0 { int firstBase; };
struct CallbackBaseSecond142b229c0 { int secondBase; };
class CallbackOwner142b229c0 : public CallbackBaseFirst142b229c0, public CallbackBaseSecond142b229c0 {
public:
    void fl_vec_Vector_String_AS3shift();
};
extern void (CallbackOwner142b229c0::*AS3_ThunkFunc0_Method_8)();

void init_Method_6()
{
    AS3_ThunkFunc0_Method_8 = &CallbackOwner142b229c0::fl_vec_Vector_String_AS3shift;
}
}   // namespace f4m_142b229c0

// @f4 0x142b229e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,15,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_string.cpp:127
namespace f4m_142b229f0 {
struct CallbackBaseFirst142b229f0 { int firstBase; };
struct CallbackBaseSecond142b229f0 { int secondBase; };
class CallbackOwner142b229f0 : public CallbackBaseFirst142b229f0, public CallbackBaseSecond142b229f0 {
public:
    void fl_vec_Vector_String_AS3pop();
};
extern void (CallbackOwner142b229f0::*AS3_ThunkFunc0_Method_9)();

void init_Method_7()
{
    AS3_ThunkFunc0_Method_9 = &CallbackOwner142b229f0::fl_vec_Vector_String_AS3pop;
}
}   // namespace f4m_142b229f0

// @f4 0x142b22a10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,3,bool>::Method''   as3_obj_vec_vector_double.cpp:115
namespace f4m_142b22a20 {
struct CallbackBaseFirst142b22a20 { int firstBase; };
struct CallbackBaseSecond142b22a20 { int secondBase; };
class CallbackOwner142b22a20 : public CallbackBaseFirst142b22a20, public CallbackBaseSecond142b22a20 {
public:
    void fl_vec_Vector_double_fixedGet();
};
extern void (CallbackOwner142b22a20::*AS3_ThunkFunc0_Method_10)();

void init_Method_8()
{
    AS3_ThunkFunc0_Method_10 = &CallbackOwner142b22a20::fl_vec_Vector_double_fixedGet;
}
}   // namespace f4m_142b22a20

// @f4 0x142b22a40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,4,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_double.cpp:116
namespace f4m_142b22a50 {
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
    void fl_vec_Vector_double_AS3toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_11)();

// stores a pointer to member
void init_Method_9()
{
    AS3_ThunkFunc0_Method_11 = &PmfOwner::fl_vec_Vector_double_AS3toString;
}
}   // namespace f4m_142b22a50

// @f4 0x142b22a70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,5,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_double.cpp:117
namespace f4m_142b22a80 {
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
    void fl_vec_Vector_double_AS3toLocaleString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_12)();

// stores a pointer to member
void init_Method_10()
{
    AS3_ThunkFunc0_Method_12 = &PmfOwner::fl_vec_Vector_double_AS3toLocaleString;
}
}   // namespace f4m_142b22a80

// @f4 0x142b22aa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,0,unsigned long>::Method''   as3_obj_vec_vector_double.cpp:112
namespace f4m_142b22ab0 {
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
    void fl_vec_Vector_double_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_13)();

// stores a pointer to member
void init_Method_11()
{
    AS3_ThunkFunc0_Method_13 = &PmfOwner::fl_vec_Vector_double_lengthGet;
}
}   // namespace f4m_142b22ab0

// @f4 0x142b22ad0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >::M   as3_obj_vec_vector_double.cpp:128
namespace f4m_142b22ae0 {
struct CallbackBaseFirst142b22ae0 { int firstBase; };
struct CallbackBaseSecond142b22ae0 { int secondBase; };
class CallbackOwner142b22ae0 : public CallbackBaseFirst142b22ae0, public CallbackBaseSecond142b22ae0 {
public:
    void fl_vec_Vector_double_AS3reverse();
};
extern void (CallbackOwner142b22ae0::*AS3_ThunkFunc0_Method_14)();

void init_Method_12()
{
    AS3_ThunkFunc0_Method_14 = &CallbackOwner142b22ae0::fl_vec_Vector_double_AS3reverse;
}
}   // namespace f4m_142b22ae0

// @f4 0x142b22b00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,17,double>::Method''   as3_obj_vec_vector_double.cpp:129
namespace f4m_142b22b10 {
struct CallbackBaseFirst142b22b10 { int firstBase; };
struct CallbackBaseSecond142b22b10 { int secondBase; };
class CallbackOwner142b22b10 : public CallbackBaseFirst142b22b10, public CallbackBaseSecond142b22b10 {
public:
    void fl_vec_Vector_double_AS3shift();
};
extern void (CallbackOwner142b22b10::*AS3_ThunkFunc0_Method_15)();

void init_Method_13()
{
    AS3_ThunkFunc0_Method_15 = &CallbackOwner142b22b10::fl_vec_Vector_double_AS3shift;
}
}   // namespace f4m_142b22b10

// @f4 0x142b22b30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,15,double>::Method''   as3_obj_vec_vector_double.cpp:127
namespace f4m_142b22b40 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100, 1,611 copies).
// The 16-byte MSVC pointer-to-member {function, this-adjustment} needs a
// multiple-inheritance stand-in; two int bases reproduce the frame and the
// two-qword store exactly.
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_vec_Vector_double_AS3pop();
};

extern void (Handler::*AS3_ThunkFunc0_Method_16)();

void init_Method_14()
{
    AS3_ThunkFunc0_Method_16 = &Handler::fl_vec_Vector_double_AS3pop;
}
}   // namespace f4m_142b22b40

// @f4 0x142b22b60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,3,bool>::Method''   as3_obj_vec_vector_int.cpp:115
namespace f4m_142b22b70 {
struct CallbackBaseFirst142b22b70 { int firstBase; };
struct CallbackBaseSecond142b22b70 { int secondBase; };
class CallbackOwner142b22b70 : public CallbackBaseFirst142b22b70, public CallbackBaseSecond142b22b70 {
public:
    void fl_vec_Vector_int_fixedGet();
};
extern void (CallbackOwner142b22b70::*AS3_ThunkFunc0_Method_17)();

void init_Method_15()
{
    AS3_ThunkFunc0_Method_17 = &CallbackOwner142b22b70::fl_vec_Vector_int_fixedGet;
}
}   // namespace f4m_142b22b70

// @f4 0x142b22b90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,4,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_int.cpp:116
namespace f4m_142b22ba0 {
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
    void fl_vec_Vector_int_AS3toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_18)();

// stores a pointer to member
void init_Method_16()
{
    AS3_ThunkFunc0_Method_18 = &PmfOwner::fl_vec_Vector_int_AS3toString;
}
}   // namespace f4m_142b22ba0

// @f4 0x142b22bc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,5,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_int.cpp:117
namespace f4m_142b22bd0 {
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
    void fl_vec_Vector_int_AS3toLocaleString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_19)();

// stores a pointer to member
void init_Method_17()
{
    AS3_ThunkFunc0_Method_19 = &PmfOwner::fl_vec_Vector_int_AS3toLocaleString;
}
}   // namespace f4m_142b22bd0

// @f4 0x142b22bf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,0,unsigned long>::Method''   as3_obj_vec_vector_int.cpp:112
namespace f4m_142b22c00 {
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
    void fl_vec_Vector_int_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_20)();

// stores a pointer to member
void init_Method_18()
{
    AS3_ThunkFunc0_Method_20 = &PmfOwner::fl_vec_Vector_int_lengthGet;
}
}   // namespace f4m_142b22c00

// @f4 0x142b22c20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int> >::Method'   as3_obj_vec_vector_int.cpp:128
namespace f4m_142b22c30 {
struct CallbackBaseFirst142b22c30 { int firstBase; };
struct CallbackBaseSecond142b22c30 { int secondBase; };
class CallbackOwner142b22c30 : public CallbackBaseFirst142b22c30, public CallbackBaseSecond142b22c30 {
public:
    void fl_vec_Vector_int_AS3reverse();
};
extern void (CallbackOwner142b22c30::*AS3_ThunkFunc0_Method_21)();

void init_Method_19()
{
    AS3_ThunkFunc0_Method_21 = &CallbackOwner142b22c30::fl_vec_Vector_int_AS3reverse;
}
}   // namespace f4m_142b22c30

// @f4 0x142b22c50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,17,long>::Method''   as3_obj_vec_vector_int.cpp:129
namespace f4m_142b22c60 {
struct CallbackBaseFirst142b22c60 { int firstBase; };
struct CallbackBaseSecond142b22c60 { int secondBase; };
class CallbackOwner142b22c60 : public CallbackBaseFirst142b22c60, public CallbackBaseSecond142b22c60 {
public:
    void fl_vec_Vector_int_AS3shift();
};
extern void (CallbackOwner142b22c60::*AS3_ThunkFunc0_Method_22)();

void init_Method_20()
{
    AS3_ThunkFunc0_Method_22 = &CallbackOwner142b22c60::fl_vec_Vector_int_AS3shift;
}
}   // namespace f4m_142b22c60

// @f4 0x142b22c80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,15,long>::Method''   as3_obj_vec_vector_int.cpp:127
namespace f4m_142b22c90 {
struct CallbackBaseFirst142b22c90 { int firstBase; };
struct CallbackBaseSecond142b22c90 { int secondBase; };
class CallbackOwner142b22c90 : public CallbackBaseFirst142b22c90, public CallbackBaseSecond142b22c90 {
public:
    void fl_vec_Vector_int_AS3pop();
};
extern void (CallbackOwner142b22c90::*AS3_ThunkFunc0_Method_23)();

void init_Method_21()
{
    AS3_ThunkFunc0_Method_23 = &CallbackOwner142b22c90::fl_vec_Vector_int_AS3pop;
}
}   // namespace f4m_142b22c90

// @f4 0x142b22cb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,3,bool>::Method''   as3_obj_vec_vector_object.cpp:116
namespace f4m_142b22cc0 {
struct CallbackBaseFirst142b22cc0 { int firstBase; };
struct CallbackBaseSecond142b22cc0 { int secondBase; };
class CallbackOwner142b22cc0 : public CallbackBaseFirst142b22cc0, public CallbackBaseSecond142b22cc0 {
public:
    void fl_vec_Vector_object_fixedGet();
};
extern void (CallbackOwner142b22cc0::*AS3_ThunkFunc0_Method_24)();

void init_Method_22()
{
    AS3_ThunkFunc0_Method_24 = &CallbackOwner142b22cc0::fl_vec_Vector_object_fixedGet;
}
}   // namespace f4m_142b22cc0

// @f4 0x142b22ce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,4,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_object.cpp:117
namespace f4m_142b22cf0 {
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
    void fl_vec_Vector_object_AS3toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_25)();

// stores a pointer to member
void init_Method_23()
{
    AS3_ThunkFunc0_Method_25 = &PmfOwner::fl_vec_Vector_object_AS3toString;
}
}   // namespace f4m_142b22cf0

// @f4 0x142b22d10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,5,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_object.cpp:118
namespace f4m_142b22d20 {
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
    void fl_vec_Vector_object_AS3toLocaleString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_26)();

// stores a pointer to member
void init_Method_24()
{
    AS3_ThunkFunc0_Method_26 = &PmfOwner::fl_vec_Vector_object_AS3toLocaleString;
}
}   // namespace f4m_142b22d20

// @f4 0x142b22d40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,0,unsigned long>::Method''   as3_obj_vec_vector_object.cpp:113
namespace f4m_142b22d50 {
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
    void fl_vec_Vector_object_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_27)();

// stores a pointer to member
void init_Method_25()
{
    AS3_ThunkFunc0_Method_27 = &PmfOwner::fl_vec_Vector_object_lengthGet;
}
}   // namespace f4m_142b22d50

// @f4 0x142b22d70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> >::M   as3_obj_vec_vector_object.cpp:129
namespace f4m_142b22d80 {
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
    void fl_vec_Vector_object_AS3reverse();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_28)();

// stores a pointer to member
void init_Method_26()
{
    AS3_ThunkFunc0_Method_28 = &PmfOwner::fl_vec_Vector_object_AS3reverse;
}
}   // namespace f4m_142b22d80

// @f4 0x142b22da0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,17,Scaleform::GFx::AS3::Value>::Method''   as3_obj_vec_vector_object.cpp:130
namespace f4m_142b22db0 {
struct CallbackBaseFirst142b22db0 { int firstBase; };
struct CallbackBaseSecond142b22db0 { int secondBase; };
class CallbackOwner142b22db0 : public CallbackBaseFirst142b22db0, public CallbackBaseSecond142b22db0 {
public:
    void fl_vec_Vector_object_AS3shift();
};
extern void (CallbackOwner142b22db0::*AS3_ThunkFunc0_Method)();

void init_Method_27()
{
    AS3_ThunkFunc0_Method = &CallbackOwner142b22db0::fl_vec_Vector_object_AS3shift;
}
}   // namespace f4m_142b22db0

// @f4 0x142b22dd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,15,Scaleform::GFx::AS3::Value>::Method''   as3_obj_vec_vector_object.cpp:128
namespace f4m_142b22de0 {
struct CallbackBaseFirst142b22de0 { int firstBase; };
struct CallbackBaseSecond142b22de0 { int secondBase; };
class CallbackOwner142b22de0 : public CallbackBaseFirst142b22de0, public CallbackBaseSecond142b22de0 {
public:
    void fl_vec_Vector_object_AS3pop();
};
extern void (CallbackOwner142b22de0::*AS3_ThunkFunc0_Method_2)();

void init_Method_28()
{
    AS3_ThunkFunc0_Method_2 = &CallbackOwner142b22de0::fl_vec_Vector_object_AS3pop;
}
}   // namespace f4m_142b22de0

// @f4 0x142b22e00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,3,bool>::Method''   as3_obj_vec_vector_uint.cpp:115
namespace f4m_142b22e10 {
struct CallbackBaseFirst142b22e10 { int firstBase; };
struct CallbackBaseSecond142b22e10 { int secondBase; };
class CallbackOwner142b22e10 : public CallbackBaseFirst142b22e10, public CallbackBaseSecond142b22e10 {
public:
    void fl_vec_Vector_uint_fixedGet();
};
extern void (CallbackOwner142b22e10::*AS3_ThunkFunc0_Method_29)();

void init_Method_29()
{
    AS3_ThunkFunc0_Method_29 = &CallbackOwner142b22e10::fl_vec_Vector_uint_fixedGet;
}
}   // namespace f4m_142b22e10

// @f4 0x142b22e30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,4,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_uint.cpp:116
namespace f4m_142b22e40 {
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
    void fl_vec_Vector_uint_AS3toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_30)();

// stores a pointer to member
void init_Method_30()
{
    AS3_ThunkFunc0_Method_30 = &PmfOwner::fl_vec_Vector_uint_AS3toString;
}
}   // namespace f4m_142b22e40

// @f4 0x142b22e60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,5,Scaleform::GFx::ASString>::Method''   as3_obj_vec_vector_uint.cpp:117
namespace f4m_142b22e70 {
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
    void fl_vec_Vector_uint_AS3toLocaleString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_31)();

// stores a pointer to member
void init_Method_31()
{
    AS3_ThunkFunc0_Method_31 = &PmfOwner::fl_vec_Vector_uint_AS3toLocaleString;
}
}   // namespace f4m_142b22e70

// @f4 0x142b22e90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,0,unsigned long>::Method''   as3_obj_vec_vector_uint.cpp:112
namespace f4m_142b22ea0 {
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
    void fl_vec_Vector_uint_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_32)();

// stores a pointer to member
void init_Method_32()
{
    AS3_ThunkFunc0_Method_32 = &PmfOwner::fl_vec_Vector_uint_lengthGet;
}
}   // namespace f4m_142b22ea0

// @f4 0x142b22ec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> >::Metho   as3_obj_vec_vector_uint.cpp:128
namespace f4m_142b22ed0 {
struct CallbackBaseFirst142b22ed0 { int firstBase; };
struct CallbackBaseSecond142b22ed0 { int secondBase; };
class CallbackOwner142b22ed0 : public CallbackBaseFirst142b22ed0, public CallbackBaseSecond142b22ed0 {
public:
    void fl_vec_Vector_uint_AS3reverse();
};
extern void (CallbackOwner142b22ed0::*AS3_ThunkFunc0_Method_33)();

void init_Method_33()
{
    AS3_ThunkFunc0_Method_33 = &CallbackOwner142b22ed0::fl_vec_Vector_uint_AS3reverse;
}
}   // namespace f4m_142b22ed0

// @f4 0x142b22ef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,17,unsigned long>::Method''   as3_obj_vec_vector_uint.cpp:129
namespace f4m_142b22f00 {
struct CallbackBaseFirst142b22f00 { int firstBase; };
struct CallbackBaseSecond142b22f00 { int secondBase; };
class CallbackOwner142b22f00 : public CallbackBaseFirst142b22f00, public CallbackBaseSecond142b22f00 {
public:
    void fl_vec_Vector_uint_AS3shift();
};
extern void (CallbackOwner142b22f00::*AS3_ThunkFunc0_Method_34)();

void init_Method_34()
{
    AS3_ThunkFunc0_Method_34 = &CallbackOwner142b22f00::fl_vec_Vector_uint_AS3shift;
}
}   // namespace f4m_142b22f00

// @f4 0x142b22f20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,15,unsigned long>::Method''   as3_obj_vec_vector_uint.cpp:127
namespace f4m_142b22f30 {
struct CallbackBaseFirst142b22f30 { int firstBase; };
struct CallbackBaseSecond142b22f30 { int secondBase; };
class CallbackOwner142b22f30 : public CallbackBaseFirst142b22f30, public CallbackBaseSecond142b22f30 {
public:
    void fl_vec_Vector_uint_AS3pop();
};
extern void (CallbackOwner142b22f30::*AS3_ThunkFunc0_Method_35)();

void init_Method_35()
{
    AS3_ThunkFunc0_Method_35 = &CallbackOwner142b22f30::fl_vec_Vector_uint_AS3pop;
}
}   // namespace f4m_142b22f30

// @f4 0x142b22f50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_vec_vector_string.cpp:113
namespace f4m_142b22f60 {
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
    void fl_vec_Vector_String_lengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_3)();

// stores a pointer to member
void init_Method_36()
{
    AS3_ThunkFunc1_Method_3 = &PmfOwner::fl_vec_Vector_String_lengthSet;
}
}   // namespace f4m_142b22f60

// @f4 0x142b22f80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_vec_vector_string.cpp:114
namespace f4m_142b22f90 {
struct CallbackBaseFirst142b22f90 { int firstBase; };
struct CallbackBaseSecond142b22f90 { int secondBase; };
class CallbackOwner142b22f90 : public CallbackBaseFirst142b22f90, public CallbackBaseSecond142b22f90 {
public:
    void fl_vec_Vector_String_fixedSet();
};
extern void (CallbackOwner142b22f90::*AS3_ThunkFunc1_Method_4)();

void init_Method_37()
{
    AS3_ThunkFunc1_Method_4 = &CallbackOwner142b22f90::fl_vec_Vector_String_fixedSet;
}
}   // namespace f4m_142b22f90

// @f4 0x142b22fb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_vec_vector_string.cpp:118
namespace f4m_142b22fc0 {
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
    void fl_vec_Vector_String_AS3join();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_11)();

// stores a pointer to member
void init_Method_38()
{
    AS3_ThunkFunc1_Method_11 = &PmfOwner::fl_vec_Vector_String_AS3join;
}
}   // namespace f4m_142b22fc0

// @f4 0x142b22fe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scal   as3_obj_vec_vector_string.cpp:131
namespace f4m_142b22ff0 {
struct CallbackBaseFirst142b22ff0 { int firstBase; };
struct CallbackBaseSecond142b22ff0 { int secondBase; };
class CallbackOwner142b22ff0 : public CallbackBaseFirst142b22ff0, public CallbackBaseSecond142b22ff0 {
public:
    void fl_vec_Vector_String_AS3sort();
};
extern void (CallbackOwner142b22ff0::*AS3_ThunkFunc1_Method_12)();

void init_Method_39()
{
    AS3_ThunkFunc1_Method_12 = &CallbackOwner142b22ff0::fl_vec_Vector_String_AS3sort;
}
}   // namespace f4m_142b22ff0

// @f4 0x142b23010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_vec_vector_double.cpp:113
namespace f4m_142b23020 {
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
    void fl_vec_Vector_double_lengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc1_Method = &PmfOwner::fl_vec_Vector_double_lengthSet;
}
}   // namespace f4m_142b23020

// @f4 0x142b23040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_vec_vector_double.cpp:114
namespace f4m_142b23050 {
struct CallbackBaseFirst142b23050 { int firstBase; };
struct CallbackBaseSecond142b23050 { int secondBase; };
class CallbackOwner142b23050 : public CallbackBaseFirst142b23050, public CallbackBaseSecond142b23050 {
public:
    void fl_vec_Vector_double_fixedSet();
};
extern void (CallbackOwner142b23050::*AS3_ThunkFunc1_Method_2)();

void init_Method_41()
{
    AS3_ThunkFunc1_Method_2 = &CallbackOwner142b23050::fl_vec_Vector_double_fixedSet;
}
}   // namespace f4m_142b23050

// @f4 0x142b23070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_vec_vector_double.cpp:118
namespace f4m_142b23080 {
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
    void fl_vec_Vector_double_AS3join();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_13)();

// stores a pointer to member
void init_Method_42()
{
    AS3_ThunkFunc1_Method_13 = &PmfOwner::fl_vec_Vector_double_AS3join;
}
}   // namespace f4m_142b23080

// @f4 0x142b230a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scal   as3_obj_vec_vector_double.cpp:131
namespace f4m_142b230b0 {
struct CallbackBaseFirst142b230b0 { int firstBase; };
struct CallbackBaseSecond142b230b0 { int secondBase; };
class CallbackOwner142b230b0 : public CallbackBaseFirst142b230b0, public CallbackBaseSecond142b230b0 {
public:
    void fl_vec_Vector_double_AS3sort();
};
extern void (CallbackOwner142b230b0::*AS3_ThunkFunc1_Method_14)();

void init_Method_43()
{
    AS3_ThunkFunc1_Method_14 = &CallbackOwner142b230b0::fl_vec_Vector_double_AS3sort;
}
}   // namespace f4m_142b230b0

// @f4 0x142b230d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_vec_vector_int.cpp:113
namespace f4m_142b230e0 {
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
    void fl_vec_Vector_int_lengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_7)();

// stores a pointer to member
void init_Method_44()
{
    AS3_ThunkFunc1_Method_7 = &PmfOwner::fl_vec_Vector_int_lengthSet;
}
}   // namespace f4m_142b230e0

// @f4 0x142b23100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_vec_vector_int.cpp:114
namespace f4m_142b23110 {
struct CallbackBaseFirst142b23110 { int firstBase; };
struct CallbackBaseSecond142b23110 { int secondBase; };
class CallbackOwner142b23110 : public CallbackBaseFirst142b23110, public CallbackBaseSecond142b23110 {
public:
    void fl_vec_Vector_int_fixedSet();
};
extern void (CallbackOwner142b23110::*AS3_ThunkFunc1_Method_8)();

void init_Method_45()
{
    AS3_ThunkFunc1_Method_8 = &CallbackOwner142b23110::fl_vec_Vector_int_fixedSet;
}
}   // namespace f4m_142b23110

// @f4 0x142b23130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_vec_vector_int.cpp:118
namespace f4m_142b23140 {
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
    void fl_vec_Vector_int_AS3join();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_15)();

// stores a pointer to member
void init_Method_46()
{
    AS3_ThunkFunc1_Method_15 = &PmfOwner::fl_vec_Vector_int_AS3join;
}
}   // namespace f4m_142b23140

// @f4 0x142b23160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform:   as3_obj_vec_vector_int.cpp:131
namespace f4m_142b23170 {
struct CallbackBaseFirst142b23170 { int firstBase; };
struct CallbackBaseSecond142b23170 { int secondBase; };
class CallbackOwner142b23170 : public CallbackBaseFirst142b23170, public CallbackBaseSecond142b23170 {
public:
    void fl_vec_Vector_int_AS3sort();
};
extern void (CallbackOwner142b23170::*AS3_ThunkFunc1_Method_16)();

void init_Method_47()
{
    AS3_ThunkFunc1_Method_16 = &CallbackOwner142b23170::fl_vec_Vector_int_AS3sort;
}
}   // namespace f4m_142b23170

// @f4 0x142b23190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_vec_vector_object.cpp:114
namespace f4m_142b231a0 {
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
    void fl_vec_Vector_object_lengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_5)();

// stores a pointer to member
void init_Method_48()
{
    AS3_ThunkFunc1_Method_5 = &PmfOwner::fl_vec_Vector_object_lengthSet;
}
}   // namespace f4m_142b231a0

// @f4 0x142b231c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_vec_vector_object.cpp:115
namespace f4m_142b231d0 {
struct CallbackBaseFirst142b231d0 { int firstBase; };
struct CallbackBaseSecond142b231d0 { int secondBase; };
class CallbackOwner142b231d0 : public CallbackBaseFirst142b231d0, public CallbackBaseSecond142b231d0 {
public:
    void fl_vec_Vector_object_fixedSet();
};
extern void (CallbackOwner142b231d0::*AS3_ThunkFunc1_Method_6)();

void init_Method_49()
{
    AS3_ThunkFunc1_Method_6 = &CallbackOwner142b231d0::fl_vec_Vector_object_fixedSet;
}
}   // namespace f4m_142b231d0

// @f4 0x142b231f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_vec_vector_object.cpp:119
namespace f4m_142b23200 {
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
    void fl_vec_Vector_object_AS3join();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_17)();

// stores a pointer to member
void init_Method_50()
{
    AS3_ThunkFunc1_Method_17 = &PmfOwner::fl_vec_Vector_object_AS3join;
}
}   // namespace f4m_142b23200

// @f4 0x142b23220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scal   as3_obj_vec_vector_object.cpp:132
namespace f4m_142b23230 {
struct CallbackBaseFirst142b23230 { int firstBase; };
struct CallbackBaseSecond142b23230 { int secondBase; };
class CallbackOwner142b23230 : public CallbackBaseFirst142b23230, public CallbackBaseSecond142b23230 {
public:
    void fl_vec_Vector_object_AS3sort();
};
extern void (CallbackOwner142b23230::*AS3_ThunkFunc1_Method_18)();

void init_Method_51()
{
    AS3_ThunkFunc1_Method_18 = &CallbackOwner142b23230::fl_vec_Vector_object_AS3sort;
}
}   // namespace f4m_142b23230

// @f4 0x142b23250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_vec_vector_uint.cpp:113
namespace f4m_142b23260 {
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
    void fl_vec_Vector_uint_lengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_9)();

// stores a pointer to member
void init_Method_52()
{
    AS3_ThunkFunc1_Method_9 = &PmfOwner::fl_vec_Vector_uint_lengthSet;
}
}   // namespace f4m_142b23260

// @f4 0x142b23280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_vec_vector_uint.cpp:114
namespace f4m_142b23290 {
struct CallbackBaseFirst142b23290 { int firstBase; };
struct CallbackBaseSecond142b23290 { int secondBase; };
class CallbackOwner142b23290 : public CallbackBaseFirst142b23290, public CallbackBaseSecond142b23290 {
public:
    void fl_vec_Vector_uint_fixedSet();
};
extern void (CallbackOwner142b23290::*AS3_ThunkFunc1_Method_10)();

void init_Method_53()
{
    AS3_ThunkFunc1_Method_10 = &CallbackOwner142b23290::fl_vec_Vector_uint_fixedSet;
}
}   // namespace f4m_142b23290

// @f4 0x142b232b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_vec_vector_uint.cpp:118
namespace f4m_142b232c0 {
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
    void fl_vec_Vector_uint_AS3join();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_19)();

// stores a pointer to member
void init_Method_54()
{
    AS3_ThunkFunc1_Method_19 = &PmfOwner::fl_vec_Vector_uint_AS3join;
}
}   // namespace f4m_142b232c0

// @f4 0x142b232e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scalefor   as3_obj_vec_vector_uint.cpp:131
namespace f4m_142b232f0 {
struct CallbackBaseFirst142b232f0 { int firstBase; };
struct CallbackBaseSecond142b232f0 { int secondBase; };
class CallbackOwner142b232f0 : public CallbackBaseFirst142b232f0, public CallbackBaseSecond142b232f0 {
public:
    void fl_vec_Vector_uint_AS3sort();
};
extern void (CallbackOwner142b232f0::*AS3_ThunkFunc1_Method_20)();

void init_Method_55()
{
    AS3_ThunkFunc1_Method_20 = &CallbackOwner142b232f0::fl_vec_Vector_uint_AS3sort;
}
}   // namespace f4m_142b232f0

// @f4 0x142b23310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_string.cpp:119
namespace f4m_142b23320 {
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
    void fl_vec_Vector_String_AS3every();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_30)();

// stores a pointer to member
void init_Method_56()
{
    AS3_ThunkFunc2_Method_30 = &PmfOwner::fl_vec_Vector_String_AS3every;
}
}   // namespace f4m_142b23320

// @f4 0x142b23340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::A   as3_obj_vec_vector_string.cpp:120
namespace f4m_142b23350 {
struct CallbackBaseFirst142b23350 { int firstBase; };
struct CallbackBaseSecond142b23350 { int secondBase; };
class CallbackOwner142b23350 : public CallbackBaseFirst142b23350, public CallbackBaseSecond142b23350 {
public:
    void fl_vec_Vector_String_AS3forEach();
};
extern void (CallbackOwner142b23350::*AS3_ThunkFunc2_Method)();

void init_Method_57()
{
    AS3_ThunkFunc2_Method = &CallbackOwner142b23350::fl_vec_Vector_String_AS3forEach;
}
}   // namespace f4m_142b23350

// @f4 0x142b23370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scale   as3_obj_vec_vector_string.cpp:121
namespace f4m_142b23380 {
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
    void fl_vec_Vector_String_AS3map();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_31)();

// stores a pointer to member
void init_Method_58()
{
    AS3_ThunkFunc2_Method_31 = &PmfOwner::fl_vec_Vector_String_AS3map;
}
}   // namespace f4m_142b23380

// @f4 0x142b233a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_string.cpp:122
namespace f4m_142b233b0 {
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
    void fl_vec_Vector_String_AS3push();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_2)();

// stores a pointer to member
void init_Method_59()
{
    AS3_ThunkFunc2_Method_2 = &PmfOwner::fl_vec_Vector_String_AS3push;
}
}   // namespace f4m_142b233b0

// @f4 0x142b233d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_string.cpp:130
namespace f4m_142b233e0 {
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
    void fl_vec_Vector_String_AS3slice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_3)();

// stores a pointer to member
void init_Method_60()
{
    AS3_ThunkFunc2_Method_3 = &PmfOwner::fl_vec_Vector_String_AS3slice;
}
}   // namespace f4m_142b233e0

// @f4 0x142b23400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_string.cpp:132
namespace f4m_142b23410 {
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
    void fl_vec_Vector_String_AS3splice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_4)();

// stores a pointer to member
void init_Method_61()
{
    AS3_ThunkFunc2_Method_4 = &PmfOwner::fl_vec_Vector_String_AS3splice;
}
}   // namespace f4m_142b23410

// @f4 0x142b23430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,21,long,Scaleform::GFx::ASString const &,long>::Method''   as3_obj_vec_vector_string.cpp:133
namespace f4m_142b23440 {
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
    void fl_vec_Vector_String_AS3indexOf();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_32)();

// stores a pointer to member
void init_Method_62()
{
    AS3_ThunkFunc2_Method_32 = &PmfOwner::fl_vec_Vector_String_AS3indexOf;
}
}   // namespace f4m_142b23440

// @f4 0x142b23460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,22,long,Scaleform::GFx::ASString const &,long>::Method''   as3_obj_vec_vector_string.cpp:134
namespace f4m_142b23470 {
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
    void fl_vec_Vector_String_AS3lastIndexOf();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_33)();

// stores a pointer to member
void init_Method_63()
{
    AS3_ThunkFunc2_Method_33 = &PmfOwner::fl_vec_Vector_String_AS3lastIndexOf;
}
}   // namespace f4m_142b23470

// @f4 0x142b23490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_string.cpp:123
namespace f4m_142b234a0 {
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
    void fl_vec_Vector_String_AS3some();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_34)();

// stores a pointer to member
void init_Method_64()
{
    AS3_ThunkFunc2_Method_34 = &PmfOwner::fl_vec_Vector_String_AS3some;
}
}   // namespace f4m_142b234a0

// @f4 0x142b234c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_string.cpp:124
namespace f4m_142b234d0 {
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
    void fl_vec_Vector_String_AS3unshift();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_5)();

// stores a pointer to member
void init_Method_65()
{
    AS3_ThunkFunc2_Method_5 = &PmfOwner::fl_vec_Vector_String_AS3unshift;
}
}   // namespace f4m_142b234d0

// @f4 0x142b234f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_string.cpp:125
namespace f4m_142b23500 {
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
    void fl_vec_Vector_String_AS3concat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_6)();

// stores a pointer to member
void init_Method_66()
{
    AS3_ThunkFunc2_Method_6 = &PmfOwner::fl_vec_Vector_String_AS3concat;
}
}   // namespace f4m_142b23500

// @f4 0x142b23520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scal   as3_obj_vec_vector_string.cpp:126
namespace f4m_142b23530 {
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
    void fl_vec_Vector_String_AS3filter();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_35)();

// stores a pointer to member
void init_Method_67()
{
    AS3_ThunkFunc2_Method_35 = &PmfOwner::fl_vec_Vector_String_AS3filter;
}
}   // namespace f4m_142b23530

// @f4 0x142b23550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_double.cpp:119
namespace f4m_142b23560 {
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
    void fl_vec_Vector_double_AS3every();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_36)();

// stores a pointer to member
void init_Method_68()
{
    AS3_ThunkFunc2_Method_36 = &PmfOwner::fl_vec_Vector_double_AS3every;
}
}   // namespace f4m_142b23560

// @f4 0x142b23580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::A   as3_obj_vec_vector_double.cpp:120
namespace f4m_142b23590 {
struct StaticDispatchReceiver_142b23590State {};
struct StaticDispatchReceiver_142b23590Target {};
class StaticDispatchReceiver_142b23590 : public StaticDispatchReceiver_142b23590State, public StaticDispatchReceiver_142b23590Target {
public:
    void fl_vec_Vector_double_AS3forEach(void* event);
};

extern void (StaticDispatchReceiver_142b23590::*AS3_ThunkFunc2_Method_37)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_69() {
    AS3_ThunkFunc2_Method_37 = &StaticDispatchReceiver_142b23590::fl_vec_Vector_double_AS3forEach;
}
}   // namespace f4m_142b23590

// @f4 0x142b235b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scale   as3_obj_vec_vector_double.cpp:121
namespace f4m_142b235c0 {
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
    void fl_vec_Vector_double_AS3map();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_38)();

// stores a pointer to member
void init_Method_70()
{
    AS3_ThunkFunc2_Method_38 = &PmfOwner::fl_vec_Vector_double_AS3map;
}
}   // namespace f4m_142b235c0

// @f4 0x142b235e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_double.cpp:122
namespace f4m_142b235f0 {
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
    void fl_vec_Vector_double_AS3push();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_7)();

// stores a pointer to member
void init_Method_71()
{
    AS3_ThunkFunc2_Method_7 = &PmfOwner::fl_vec_Vector_double_AS3push;
}
}   // namespace f4m_142b235f0

// @f4 0x142b23610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_double.cpp:130
namespace f4m_142b23620 {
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
    void fl_vec_Vector_double_AS3slice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_8)();

// stores a pointer to member
void init_Method_72()
{
    AS3_ThunkFunc2_Method_8 = &PmfOwner::fl_vec_Vector_double_AS3slice;
}
}   // namespace f4m_142b23620

// @f4 0x142b23640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_double.cpp:132
namespace f4m_142b23650 {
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
    void fl_vec_Vector_double_AS3splice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_9)();

// stores a pointer to member
void init_Method_73()
{
    AS3_ThunkFunc2_Method_9 = &PmfOwner::fl_vec_Vector_double_AS3splice;
}
}   // namespace f4m_142b23650

// @f4 0x142b23670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,21,long,double,long>::Method''   as3_obj_vec_vector_double.cpp:133
namespace f4m_142b23680 {
struct CallbackBaseFirst142b23680 { int firstBase; };
struct CallbackBaseSecond142b23680 { int secondBase; };
class CallbackOwner142b23680 : public CallbackBaseFirst142b23680, public CallbackBaseSecond142b23680 {
public:
    void fl_vec_Vector_double_AS3indexOf();
};
extern void (CallbackOwner142b23680::*AS3_ThunkFunc2_Method_39)();

void init_Method_74()
{
    AS3_ThunkFunc2_Method_39 = &CallbackOwner142b23680::fl_vec_Vector_double_AS3indexOf;
}
}   // namespace f4m_142b23680

// @f4 0x142b236a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,22,long,double,long>::Method''   as3_obj_vec_vector_double.cpp:134
namespace f4m_142b236b0 {
struct CallbackBaseFirst142b236b0 { int firstBase; };
struct CallbackBaseSecond142b236b0 { int secondBase; };
class CallbackOwner142b236b0 : public CallbackBaseFirst142b236b0, public CallbackBaseSecond142b236b0 {
public:
    void fl_vec_Vector_double_AS3lastIndexOf();
};
extern void (CallbackOwner142b236b0::*AS3_ThunkFunc2_Method_40)();

void init_Method_75()
{
    AS3_ThunkFunc2_Method_40 = &CallbackOwner142b236b0::fl_vec_Vector_double_AS3lastIndexOf;
}
}   // namespace f4m_142b236b0

// @f4 0x142b236d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_double.cpp:123
namespace f4m_142b236e0 {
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
    void fl_vec_Vector_double_AS3some();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_41)();

// stores a pointer to member
void init_Method_76()
{
    AS3_ThunkFunc2_Method_41 = &PmfOwner::fl_vec_Vector_double_AS3some;
}
}   // namespace f4m_142b236e0

// @f4 0x142b23700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_double.cpp:124
namespace f4m_142b23710 {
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
    void fl_vec_Vector_double_AS3unshift();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_10)();

// stores a pointer to member
void init_Method_77()
{
    AS3_ThunkFunc2_Method_10 = &PmfOwner::fl_vec_Vector_double_AS3unshift;
}
}   // namespace f4m_142b23710

// @f4 0x142b23730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_double.cpp:125
namespace f4m_142b23740 {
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
    void fl_vec_Vector_double_AS3concat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_11)();

// stores a pointer to member
void init_Method_78()
{
    AS3_ThunkFunc2_Method_11 = &PmfOwner::fl_vec_Vector_double_AS3concat;
}
}   // namespace f4m_142b23740

// @f4 0x142b23760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scal   as3_obj_vec_vector_double.cpp:126
namespace f4m_142b23770 {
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
    void fl_vec_Vector_double_AS3filter();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_42)();

// stores a pointer to member
void init_Method_79()
{
    AS3_ThunkFunc2_Method_42 = &PmfOwner::fl_vec_Vector_double_AS3filter;
}
}   // namespace f4m_142b23770

// @f4 0x142b23790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_int.cpp:119
namespace f4m_142b237a0 {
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
    void fl_vec_Vector_int_AS3every();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_43)();

// stores a pointer to member
void init_Method_80()
{
    AS3_ThunkFunc2_Method_43 = &PmfOwner::fl_vec_Vector_int_AS3every;
}
}   // namespace f4m_142b237a0

// @f4 0x142b237c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3:   as3_obj_vec_vector_int.cpp:120
namespace f4m_142b237d0 {
struct CallbackBaseFirst142b237d0 { int firstBase; };
struct CallbackBaseSecond142b237d0 { int secondBase; };
class CallbackOwner142b237d0 : public CallbackBaseFirst142b237d0, public CallbackBaseSecond142b237d0 {
public:
    void fl_vec_Vector_int_AS3forEach();
};
extern void (CallbackOwner142b237d0::*AS3_ThunkFunc2_Method_12)();

void init_Method_81()
{
    AS3_ThunkFunc2_Method_12 = &CallbackOwner142b237d0::fl_vec_Vector_int_AS3forEach;
}
}   // namespace f4m_142b237d0

// @f4 0x142b237f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::   as3_obj_vec_vector_int.cpp:121
namespace f4m_142b23800 {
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
    void fl_vec_Vector_int_AS3map();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_44)();

// stores a pointer to member
void init_Method_82()
{
    AS3_ThunkFunc2_Method_44 = &PmfOwner::fl_vec_Vector_int_AS3map;
}
}   // namespace f4m_142b23800

// @f4 0x142b23820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_int.cpp:122
namespace f4m_142b23830 {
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
    void fl_vec_Vector_int_AS3push();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_13)();

// stores a pointer to member
void init_Method_83()
{
    AS3_ThunkFunc2_Method_13 = &PmfOwner::fl_vec_Vector_int_AS3push;
}
}   // namespace f4m_142b23830

// @f4 0x142b23850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_int.cpp:130
namespace f4m_142b23860 {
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
    void fl_vec_Vector_int_AS3slice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_14)();

// stores a pointer to member
void init_Method_84()
{
    AS3_ThunkFunc2_Method_14 = &PmfOwner::fl_vec_Vector_int_AS3slice;
}
}   // namespace f4m_142b23860

// @f4 0x142b23880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_int.cpp:132
namespace f4m_142b23890 {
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
    void fl_vec_Vector_int_AS3splice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_15)();

// stores a pointer to member
void init_Method_85()
{
    AS3_ThunkFunc2_Method_15 = &PmfOwner::fl_vec_Vector_int_AS3splice;
}
}   // namespace f4m_142b23890

// @f4 0x142b238b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,21,long,long,long>::Method''   as3_obj_vec_vector_int.cpp:133
namespace f4m_142b238c0 {
struct CallbackBaseFirst142b238c0 { int firstBase; };
struct CallbackBaseSecond142b238c0 { int secondBase; };
class CallbackOwner142b238c0 : public CallbackBaseFirst142b238c0, public CallbackBaseSecond142b238c0 {
public:
    void fl_vec_Vector_int_AS3indexOf();
};
extern void (CallbackOwner142b238c0::*AS3_ThunkFunc2_Method_45)();

void init_Method_86()
{
    AS3_ThunkFunc2_Method_45 = &CallbackOwner142b238c0::fl_vec_Vector_int_AS3indexOf;
}
}   // namespace f4m_142b238c0

// @f4 0x142b238e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,22,long,long,long>::Method''   as3_obj_vec_vector_int.cpp:134
namespace f4m_142b238f0 {
struct CallbackBaseFirst142b238f0 { int firstBase; };
struct CallbackBaseSecond142b238f0 { int secondBase; };
class CallbackOwner142b238f0 : public CallbackBaseFirst142b238f0, public CallbackBaseSecond142b238f0 {
public:
    void fl_vec_Vector_int_AS3lastIndexOf();
};
extern void (CallbackOwner142b238f0::*AS3_ThunkFunc2_Method_46)();

void init_Method_87()
{
    AS3_ThunkFunc2_Method_46 = &CallbackOwner142b238f0::fl_vec_Vector_int_AS3lastIndexOf;
}
}   // namespace f4m_142b238f0

// @f4 0x142b23910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_int.cpp:123
namespace f4m_142b23920 {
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
    void fl_vec_Vector_int_AS3some();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_47)();

// stores a pointer to member
void init_Method_88()
{
    AS3_ThunkFunc2_Method_47 = &PmfOwner::fl_vec_Vector_int_AS3some;
}
}   // namespace f4m_142b23920

// @f4 0x142b23940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_int.cpp:124
namespace f4m_142b23950 {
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
    void fl_vec_Vector_int_AS3unshift();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_16)();

// stores a pointer to member
void init_Method_89()
{
    AS3_ThunkFunc2_Method_16 = &PmfOwner::fl_vec_Vector_int_AS3unshift;
}
}   // namespace f4m_142b23950

// @f4 0x142b23970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_int.cpp:125
namespace f4m_142b23980 {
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
    void fl_vec_Vector_int_AS3concat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_17)();

// stores a pointer to member
void init_Method_90()
{
    AS3_ThunkFunc2_Method_17 = &PmfOwner::fl_vec_Vector_int_AS3concat;
}
}   // namespace f4m_142b23980

// @f4 0x142b239a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform:   as3_obj_vec_vector_int.cpp:126
namespace f4m_142b239b0 {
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
    void fl_vec_Vector_int_AS3filter();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_48)();

// stores a pointer to member
void init_Method_91()
{
    AS3_ThunkFunc2_Method_48 = &PmfOwner::fl_vec_Vector_int_AS3filter;
}
}   // namespace f4m_142b239b0

// @f4 0x142b239d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_object.cpp:120
namespace f4m_142b239e0 {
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
    void fl_vec_Vector_object_AS3every();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_49)();

// stores a pointer to member
void init_Method_92()
{
    AS3_ThunkFunc2_Method_49 = &PmfOwner::fl_vec_Vector_object_AS3every;
}
}   // namespace f4m_142b239e0

// @f4 0x142b23a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::A   as3_obj_vec_vector_object.cpp:121
namespace f4m_142b23a10 {
struct CallbackBaseFirst142b23a10 { int firstBase; };
struct CallbackBaseSecond142b23a10 { int secondBase; };
class CallbackOwner142b23a10 : public CallbackBaseFirst142b23a10, public CallbackBaseSecond142b23a10 {
public:
    void fl_vec_Vector_object_AS3forEach();
};
extern void (CallbackOwner142b23a10::*AS3_ThunkFunc2_Method_18)();

void init_Method_93()
{
    AS3_ThunkFunc2_Method_18 = &CallbackOwner142b23a10::fl_vec_Vector_object_AS3forEach;
}
}   // namespace f4m_142b23a10

// @f4 0x142b23a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scale   as3_obj_vec_vector_object.cpp:122
namespace f4m_142b23a40 {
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
    void fl_vec_Vector_object_AS3map();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_50)();

// stores a pointer to member
void init_Method_94()
{
    AS3_ThunkFunc2_Method_50 = &PmfOwner::fl_vec_Vector_object_AS3map;
}
}   // namespace f4m_142b23a40

// @f4 0x142b23a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_object.cpp:123
namespace f4m_142b23a70 {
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
    void fl_vec_Vector_object_AS3push();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_19)();

// stores a pointer to member
void init_Method_95()
{
    AS3_ThunkFunc2_Method_19 = &PmfOwner::fl_vec_Vector_object_AS3push;
}
}   // namespace f4m_142b23a70

// @f4 0x142b23a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_object.cpp:131
namespace f4m_142b23aa0 {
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
    void fl_vec_Vector_object_AS3slice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_20)();

// stores a pointer to member
void init_Method_96()
{
    AS3_ThunkFunc2_Method_20 = &PmfOwner::fl_vec_Vector_object_AS3slice;
}
}   // namespace f4m_142b23aa0

// @f4 0x142b23ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_object.cpp:133
namespace f4m_142b23ad0 {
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
    void fl_vec_Vector_object_AS3splice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_21)();

// stores a pointer to member
void init_Method_97()
{
    AS3_ThunkFunc2_Method_21 = &PmfOwner::fl_vec_Vector_object_AS3splice;
}
}   // namespace f4m_142b23ad0

// @f4 0x142b23af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,21,long,Scaleform::GFx::AS3::Value const &,long>::Method''   as3_obj_vec_vector_object.cpp:134
namespace f4m_142b23b00 {
struct CallbackBaseFirst142b23b00 { int firstBase; };
struct CallbackBaseSecond142b23b00 { int secondBase; };
class CallbackOwner142b23b00 : public CallbackBaseFirst142b23b00, public CallbackBaseSecond142b23b00 {
public:
    void fl_vec_Vector_object_AS3indexOf();
};
extern void (CallbackOwner142b23b00::*AS3_ThunkFunc2_Method_51)();

void init_Method_98()
{
    AS3_ThunkFunc2_Method_51 = &CallbackOwner142b23b00::fl_vec_Vector_object_AS3indexOf;
}
}   // namespace f4m_142b23b00

// @f4 0x142b23b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,22,long,Scaleform::GFx::AS3::Value const &,long>::Method''   as3_obj_vec_vector_object.cpp:135
namespace f4m_142b23b30 {
struct CallbackBaseFirst142b23b30 { int firstBase; };
struct CallbackBaseSecond142b23b30 { int secondBase; };
class CallbackOwner142b23b30 : public CallbackBaseFirst142b23b30, public CallbackBaseSecond142b23b30 {
public:
    void fl_vec_Vector_object_AS3lastIndexOf();
};
extern void (CallbackOwner142b23b30::*AS3_ThunkFunc2_Method_52)();

void init_Method_99()
{
    AS3_ThunkFunc2_Method_52 = &CallbackOwner142b23b30::fl_vec_Vector_object_AS3lastIndexOf;
}
}   // namespace f4m_142b23b30

// @f4 0x142b23b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_object.cpp:124
namespace f4m_142b23b60 {
struct CallbackReceiver;
struct CallbackArguments;
struct CallbackContext;

void fl_vec_Vector_object_AS3some(CallbackReceiver* receiver, bool* result, CallbackArguments* arguments, CallbackContext* context);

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

extern CallbackBinding AS3_ThunkFunc2_Method_53;

void init_Method_100()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = fl_vec_Vector_object_AS3some;
    AS3_ThunkFunc2_Method_53 = binding;
}
}   // namespace f4m_142b23b60

// @f4 0x142b23b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_object.cpp:125
namespace f4m_142b23b90 {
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
    void fl_vec_Vector_object_AS3unshift();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_22)();

// stores a pointer to member
void init_Method_101()
{
    AS3_ThunkFunc2_Method_22 = &PmfOwner::fl_vec_Vector_object_AS3unshift;
}
}   // namespace f4m_142b23b90

// @f4 0x142b23bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_object.cpp:126
namespace f4m_142b23bc0 {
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
    void fl_vec_Vector_object_AS3concat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_23)();

// stores a pointer to member
void init_Method_102()
{
    AS3_ThunkFunc2_Method_23 = &PmfOwner::fl_vec_Vector_object_AS3concat;
}
}   // namespace f4m_142b23bc0

// @f4 0x142b23be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scal   as3_obj_vec_vector_object.cpp:127
namespace f4m_142b23bf0 {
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
    void fl_vec_Vector_object_AS3filter();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_54)();

// stores a pointer to member
void init_Method_103()
{
    AS3_ThunkFunc2_Method_54 = &PmfOwner::fl_vec_Vector_object_AS3filter;
}
}   // namespace f4m_142b23bf0

// @f4 0x142b23c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_uint.cpp:119
namespace f4m_142b23c20 {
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
    void fl_vec_Vector_uint_AS3every();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_55)();

// stores a pointer to member
void init_Method_104()
{
    AS3_ThunkFunc2_Method_55 = &PmfOwner::fl_vec_Vector_uint_AS3every;
}
}   // namespace f4m_142b23c20

// @f4 0x142b23c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3   as3_obj_vec_vector_uint.cpp:120
namespace f4m_142b23c50 {
struct CallbackBaseFirst142b23c50 { int firstBase; };
struct CallbackBaseSecond142b23c50 { int secondBase; };
class CallbackOwner142b23c50 : public CallbackBaseFirst142b23c50, public CallbackBaseSecond142b23c50 {
public:
    void fl_vec_Vector_uint_AS3forEach();
};
extern void (CallbackOwner142b23c50::*AS3_ThunkFunc2_Method_24)();

void init_Method_105()
{
    AS3_ThunkFunc2_Method_24 = &CallbackOwner142b23c50::fl_vec_Vector_uint_AS3forEach;
}
}   // namespace f4m_142b23c50

// @f4 0x142b23c70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform   as3_obj_vec_vector_uint.cpp:121
namespace f4m_142b23c80 {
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
    void fl_vec_Vector_uint_AS3map();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_56)();

// stores a pointer to member
void init_Method_106()
{
    AS3_ThunkFunc2_Method_56 = &PmfOwner::fl_vec_Vector_uint_AS3map;
}
}   // namespace f4m_142b23c80

// @f4 0x142b23ca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,10,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_uint.cpp:122
namespace f4m_142b23cb0 {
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
    void fl_vec_Vector_uint_AS3push();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_25)();

// stores a pointer to member
void init_Method_107()
{
    AS3_ThunkFunc2_Method_25 = &PmfOwner::fl_vec_Vector_uint_AS3push;
}
}   // namespace f4m_142b23cb0

// @f4 0x142b23cd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,18,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_uint.cpp:130
namespace f4m_142b23ce0 {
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
    void fl_vec_Vector_uint_AS3slice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_26)();

// stores a pointer to member
void init_Method_108()
{
    AS3_ThunkFunc2_Method_26 = &PmfOwner::fl_vec_Vector_uint_AS3slice;
}
}   // namespace f4m_142b23ce0

// @f4 0x142b23d00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,20,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_uint.cpp:132
namespace f4m_142b23d10 {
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
    void fl_vec_Vector_uint_AS3splice();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_27)();

// stores a pointer to member
void init_Method_109()
{
    AS3_ThunkFunc2_Method_27 = &PmfOwner::fl_vec_Vector_uint_AS3splice;
}
}   // namespace f4m_142b23d10

// @f4 0x142b23d30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,21,long,unsigned long,long>::Method''   as3_obj_vec_vector_uint.cpp:133
namespace f4m_142b23d40 {
struct CallbackBaseFirst142b23d40 { int firstBase; };
struct CallbackBaseSecond142b23d40 { int secondBase; };
class CallbackOwner142b23d40 : public CallbackBaseFirst142b23d40, public CallbackBaseSecond142b23d40 {
public:
    void fl_vec_Vector_uint_AS3indexOf();
};
extern void (CallbackOwner142b23d40::*AS3_ThunkFunc2_Method_57)();

void init_Method_110()
{
    AS3_ThunkFunc2_Method_57 = &CallbackOwner142b23d40::fl_vec_Vector_uint_AS3indexOf;
}
}   // namespace f4m_142b23d40

// @f4 0x142b23d60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,22,long,unsigned long,long>::Method''   as3_obj_vec_vector_uint.cpp:134
namespace f4m_142b23d70 {
struct CallbackBaseFirst142b23d70 { int firstBase; };
struct CallbackBaseSecond142b23d70 { int secondBase; };
class CallbackOwner142b23d70 : public CallbackBaseFirst142b23d70, public CallbackBaseSecond142b23d70 {
public:
    void fl_vec_Vector_uint_AS3lastIndexOf();
};
extern void (CallbackOwner142b23d70::*AS3_ThunkFunc2_Method_58)();

void init_Method_111()
{
    AS3_ThunkFunc2_Method_58 = &CallbackOwner142b23d70::fl_vec_Vector_uint_AS3lastIndexOf;
}
}   // namespace f4m_142b23d70

// @f4 0x142b23d90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_vec_vector_uint.cpp:123
namespace f4m_142b23da0 {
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
    void fl_vec_Vector_uint_AS3some();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_59)();

// stores a pointer to member
void init_Method_112()
{
    AS3_ThunkFunc2_Method_59 = &PmfOwner::fl_vec_Vector_uint_AS3some;
}
}   // namespace f4m_142b23da0

// @f4 0x142b23dc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_uint.cpp:124
namespace f4m_142b23dd0 {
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
    void fl_vec_Vector_uint_AS3unshift();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_28)();

// stores a pointer to member
void init_Method_113()
{
    AS3_ThunkFunc2_Method_28 = &PmfOwner::fl_vec_Vector_uint_AS3unshift;
}
}   // namespace f4m_142b23dd0

// @f4 0x142b23df0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_vec_vector_uint.cpp:125
namespace f4m_142b23e00 {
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
    void fl_vec_Vector_uint_AS3concat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_29)();

// stores a pointer to member
void init_Method_114()
{
    AS3_ThunkFunc2_Method_29 = &PmfOwner::fl_vec_Vector_uint_AS3concat;
}
}   // namespace f4m_142b23e00

// @f4 0x142b23e20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scalefor   as3_obj_vec_vector_uint.cpp:126
namespace f4m_142b23e30 {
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
    void fl_vec_Vector_uint_AS3filter();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_60)();

// stores a pointer to member
void init_Method_115()
{
    AS3_ThunkFunc2_Method_60 = &PmfOwner::fl_vec_Vector_uint_AS3filter;
}
}   // namespace f4m_142b23e30

// @f4 0x142b23e50
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_String::ti''   as3_obj_vec_vector_string.cpp:432
namespace f4m_142b23e60 {
extern void* GFx_AS3_NS_AS3;
extern void* DAT_1438710a8;
extern void* DAT_1438710d8;
extern void* DAT_143871108;
extern void* DAT_143871138;
extern void* DAT_143871168;
extern void* DAT_143871198;
extern void* DAT_1438711c8;
extern void* DAT_1438711f8;
extern void* DAT_143871228;
extern void* DAT_143871258;
extern void* DAT_143871288;
extern void* DAT_1438712b8;
extern void* DAT_1438712e8;
extern void* DAT_143871318;
extern void* DAT_143871348;
extern void* DAT_143871378;
extern void* DAT_1438713a8;
extern void* DAT_1438713d8;
extern void* DAT_143871408;

void* init_ti()
{
    DAT_1438710a8 = GFx_AS3_NS_AS3;
    DAT_1438710d8 = GFx_AS3_NS_AS3;
    DAT_143871108 = GFx_AS3_NS_AS3;
    DAT_143871138 = GFx_AS3_NS_AS3;
    DAT_143871168 = GFx_AS3_NS_AS3;
    DAT_143871198 = GFx_AS3_NS_AS3;
    DAT_1438711c8 = GFx_AS3_NS_AS3;
    DAT_1438711f8 = GFx_AS3_NS_AS3;
    DAT_143871228 = GFx_AS3_NS_AS3;
    DAT_143871258 = GFx_AS3_NS_AS3;
    DAT_143871288 = GFx_AS3_NS_AS3;
    DAT_1438712b8 = GFx_AS3_NS_AS3;
    DAT_1438712e8 = GFx_AS3_NS_AS3;
    DAT_143871318 = GFx_AS3_NS_AS3;
    DAT_143871348 = GFx_AS3_NS_AS3;
    DAT_143871378 = GFx_AS3_NS_AS3;
    DAT_1438713a8 = GFx_AS3_NS_AS3;
    DAT_1438713d8 = GFx_AS3_NS_AS3;
    DAT_143871408 = GFx_AS3_NS_AS3;
    return GFx_AS3_NS_AS3;
}
}   // namespace f4m_142b23e60

// @f4 0x142b23ee0
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_double::ti''   as3_obj_vec_vector_double.cpp:432
namespace f4m_142b23ef0 {
extern void* GFx_AS3_NS_AS3;
extern void* DAT_143870c58;
extern void* DAT_143870c88;
extern void* DAT_143870cb8;
extern void* DAT_143870ce8;
extern void* DAT_143870d18;
extern void* DAT_143870d48;
extern void* DAT_143870d78;
extern void* DAT_143870da8;
extern void* DAT_143870dd8;
extern void* DAT_143870e08;
extern void* DAT_143870e38;
extern void* DAT_143870e68;
extern void* DAT_143870e98;
extern void* DAT_143870ec8;
extern void* DAT_143870ef8;
extern void* DAT_143870f28;
extern void* DAT_143870f58;
extern void* DAT_143870f88;
extern void* DAT_143870fb8;

void* init_ti_2()
{
    DAT_143870c58 = GFx_AS3_NS_AS3;
    DAT_143870c88 = GFx_AS3_NS_AS3;
    DAT_143870cb8 = GFx_AS3_NS_AS3;
    DAT_143870ce8 = GFx_AS3_NS_AS3;
    DAT_143870d18 = GFx_AS3_NS_AS3;
    DAT_143870d48 = GFx_AS3_NS_AS3;
    DAT_143870d78 = GFx_AS3_NS_AS3;
    DAT_143870da8 = GFx_AS3_NS_AS3;
    DAT_143870dd8 = GFx_AS3_NS_AS3;
    DAT_143870e08 = GFx_AS3_NS_AS3;
    DAT_143870e38 = GFx_AS3_NS_AS3;
    DAT_143870e68 = GFx_AS3_NS_AS3;
    DAT_143870e98 = GFx_AS3_NS_AS3;
    DAT_143870ec8 = GFx_AS3_NS_AS3;
    DAT_143870ef8 = GFx_AS3_NS_AS3;
    DAT_143870f28 = GFx_AS3_NS_AS3;
    DAT_143870f58 = GFx_AS3_NS_AS3;
    DAT_143870f88 = GFx_AS3_NS_AS3;
    DAT_143870fb8 = GFx_AS3_NS_AS3;
    return GFx_AS3_NS_AS3;
}
}   // namespace f4m_142b23ef0

// @f4 0x142b23f70
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_int::ti''   as3_obj_vec_vector_int.cpp:432
namespace f4m_142b23f80 {
extern void* GFx_AS3_NS_AS3;
extern void* DAT_1438703b8;
extern void* DAT_1438703e8;
extern void* DAT_143870418;
extern void* DAT_143870448;
extern void* DAT_143870478;
extern void* DAT_1438704a8;
extern void* DAT_1438704d8;
extern void* DAT_143870508;
extern void* DAT_143870538;
extern void* DAT_143870568;
extern void* DAT_143870598;
extern void* DAT_1438705c8;
extern void* DAT_1438705f8;
extern void* DAT_143870628;
extern void* DAT_143870658;
extern void* DAT_143870688;
extern void* DAT_1438706b8;
extern void* DAT_1438706e8;
extern void* DAT_143870718;

void* init_ti_3()
{
    DAT_1438703b8 = GFx_AS3_NS_AS3;
    DAT_1438703e8 = GFx_AS3_NS_AS3;
    DAT_143870418 = GFx_AS3_NS_AS3;
    DAT_143870448 = GFx_AS3_NS_AS3;
    DAT_143870478 = GFx_AS3_NS_AS3;
    DAT_1438704a8 = GFx_AS3_NS_AS3;
    DAT_1438704d8 = GFx_AS3_NS_AS3;
    DAT_143870508 = GFx_AS3_NS_AS3;
    DAT_143870538 = GFx_AS3_NS_AS3;
    DAT_143870568 = GFx_AS3_NS_AS3;
    DAT_143870598 = GFx_AS3_NS_AS3;
    DAT_1438705c8 = GFx_AS3_NS_AS3;
    DAT_1438705f8 = GFx_AS3_NS_AS3;
    DAT_143870628 = GFx_AS3_NS_AS3;
    DAT_143870658 = GFx_AS3_NS_AS3;
    DAT_143870688 = GFx_AS3_NS_AS3;
    DAT_1438706b8 = GFx_AS3_NS_AS3;
    DAT_1438706e8 = GFx_AS3_NS_AS3;
    DAT_143870718 = GFx_AS3_NS_AS3;
    return GFx_AS3_NS_AS3;
}
}   // namespace f4m_142b23f80

// @f4 0x142b24000
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::ti''   as3_obj_vec_vector_object.cpp:449
namespace f4m_142b24010 {
extern void* GFx_AS3_NS_AS3;
extern void* DAT_1438714f8;
extern void* DAT_143871528;
extern void* DAT_143871558;
extern void* DAT_143871588;
extern void* DAT_1438715b8;
extern void* DAT_1438715e8;
extern void* DAT_143871618;
extern void* DAT_143871648;
extern void* DAT_143871678;
extern void* DAT_1438716a8;
extern void* DAT_1438716d8;
extern void* DAT_143871708;
extern void* DAT_143871738;
extern void* DAT_143871768;
extern void* DAT_143871798;
extern void* DAT_1438717c8;
extern void* DAT_1438717f8;
extern void* DAT_143871828;
extern void* DAT_143871858;

void* init_ti_4()
{
    DAT_1438714f8 = GFx_AS3_NS_AS3;
    DAT_143871528 = GFx_AS3_NS_AS3;
    DAT_143871558 = GFx_AS3_NS_AS3;
    DAT_143871588 = GFx_AS3_NS_AS3;
    DAT_1438715b8 = GFx_AS3_NS_AS3;
    DAT_1438715e8 = GFx_AS3_NS_AS3;
    DAT_143871618 = GFx_AS3_NS_AS3;
    DAT_143871648 = GFx_AS3_NS_AS3;
    DAT_143871678 = GFx_AS3_NS_AS3;
    DAT_1438716a8 = GFx_AS3_NS_AS3;
    DAT_1438716d8 = GFx_AS3_NS_AS3;
    DAT_143871708 = GFx_AS3_NS_AS3;
    DAT_143871738 = GFx_AS3_NS_AS3;
    DAT_143871768 = GFx_AS3_NS_AS3;
    DAT_143871798 = GFx_AS3_NS_AS3;
    DAT_1438717c8 = GFx_AS3_NS_AS3;
    DAT_1438717f8 = GFx_AS3_NS_AS3;
    DAT_143871828 = GFx_AS3_NS_AS3;
    DAT_143871858 = GFx_AS3_NS_AS3;
    return GFx_AS3_NS_AS3;
}
}   // namespace f4m_142b24010

// @f4 0x142b24090
// `dynamic initializer for 'Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_uint::ti''   as3_obj_vec_vector_uint.cpp:432
namespace f4m_142b240a0 {
extern void* GFx_AS3_NS_AS3;
extern void* DAT_143870808;
extern void* DAT_143870838;
extern void* DAT_143870868;
extern void* DAT_143870898;
extern void* DAT_1438708c8;
extern void* DAT_1438708f8;
extern void* DAT_143870928;
extern void* DAT_143870958;
extern void* DAT_143870988;
extern void* DAT_1438709b8;
extern void* DAT_1438709e8;
extern void* DAT_143870a18;
extern void* DAT_143870a48;
extern void* DAT_143870a78;
extern void* DAT_143870aa8;
extern void* DAT_143870ad8;
extern void* DAT_143870b08;
extern void* DAT_143870b38;
extern void* DAT_143870b68;

void* init_ti_5()
{
    DAT_143870808 = GFx_AS3_NS_AS3;
    DAT_143870838 = GFx_AS3_NS_AS3;
    DAT_143870868 = GFx_AS3_NS_AS3;
    DAT_143870898 = GFx_AS3_NS_AS3;
    DAT_1438708c8 = GFx_AS3_NS_AS3;
    DAT_1438708f8 = GFx_AS3_NS_AS3;
    DAT_143870928 = GFx_AS3_NS_AS3;
    DAT_143870958 = GFx_AS3_NS_AS3;
    DAT_143870988 = GFx_AS3_NS_AS3;
    DAT_1438709b8 = GFx_AS3_NS_AS3;
    DAT_1438709e8 = GFx_AS3_NS_AS3;
    DAT_143870a18 = GFx_AS3_NS_AS3;
    DAT_143870a48 = GFx_AS3_NS_AS3;
    DAT_143870a78 = GFx_AS3_NS_AS3;
    DAT_143870aa8 = GFx_AS3_NS_AS3;
    DAT_143870ad8 = GFx_AS3_NS_AS3;
    DAT_143870b08 = GFx_AS3_NS_AS3;
    DAT_143870b38 = GFx_AS3_NS_AS3;
    DAT_143870b68 = GFx_AS3_NS_AS3;
    return GFx_AS3_NS_AS3;
}
}   // namespace f4m_142b240a0
