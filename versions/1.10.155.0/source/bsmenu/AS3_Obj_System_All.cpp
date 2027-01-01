#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422a7240
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,2,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422a7250 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,2,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x1422a7250

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x1422a7250
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x1422a7250
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x1422a7250
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x1422a7250
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x1422a7250
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x1422a7250
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Classes
{
namespace fl_system
{
class IME;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*AS3_ThunkFunc0_Method)(char* instance, bool* result);
extern int DAT_1465811c8;

template <>
void ThunkFunc0<Classes::fl_system::IME, 2, bool>::Func(const ThunkInfo& __formal, VM& vm, const Value& obj,
                                                       Value& result, unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = (char*)obj.value.VS._1.VStr + DAT_1465811c8;
    callArgs.Result = &result;
    callArgs.r = false;
    AS3_ThunkFunc0_Method(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace f4m_1422a7250

// @f4 0x1422a72b0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::MakeClassTraits   as3_obj_system_capabilities.cpp:431
namespace f4m_1422a72c0 {
extern uint8_t AS3_fl_system_CapabilitiesCI[];
extern void* DAT_142ee3fa0[];
extern void* DAT_142ee4000[];

namespace Scaleform {

template <class T>
class Pickable {
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

class MemoryHeap {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void* Alloc(size_t size, const void* info = 0);
};

namespace GFx {
namespace AS3 {

class VM {
public:
    uint8_t pad00[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits {
class Traits {};
}

namespace ClassTraits {
class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};

namespace fl_system {
class Capabilities : public Traits {
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);
};
}
}

}
}
}

extern void fl_Object_ctor(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void* fl_Object_ctor_2(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void AS3_Class_ctor(void* obj, Scaleform::GFx::AS3::ClassTraits::Traits& t);

// src: PC_PDB_2019 0x1422a72c0
Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits>
Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;

    Traits* ct = static_cast<Traits*>(mh->Alloc(0xd0, 0));
    if (ct) {
        fl_Object_ctor(ct, vm, AS3_fl_system_CapabilitiesCI);
        *reinterpret_cast<void**>(ct) = DAT_142ee3fa0;
    } else {
        ct = 0;
    }
    Pickable<Traits> ctr(ct);

    void* itMem = mh->Alloc(0xf0, 0);
    InstanceTraits::Traits* it = itMem ? static_cast<InstanceTraits::Traits*>(fl_Object_ctor_2(itMem, vm, AS3_fl_system_CapabilitiesCI)) : 0;
    ctr.pV->SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));

    void* clsMem = mh->Alloc(0x50, 0);
    if (clsMem) {
        AS3_Class_ctor(clsMem, *ctr.pV);
        *reinterpret_cast<void**>(clsMem) = DAT_142ee4000;
    }

    return ctr;
}
}   // namespace f4m_1422a72c0

// @f4 0x1422a73a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::IME,3,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422a73b0 {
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
extern int32_t DAT_1465811d8;
extern void (*AS3_ThunkFunc1_Method)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method(target + DAT_1465811d8, context, flag);
}
}   // namespace f4m_1422a73b0

// @f4 0x1422a7470
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,4,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422a7480 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465811e8;
extern void (*AS3_ThunkFunc0_Method_2)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_2(DAT_1465811e8 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a7480

// @f4 0x1422a7600
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::MakeClassTraits   as3_obj_system_applicationdomain.cpp:187
namespace f4m_1422a7610 {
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
extern const ClassInfo AS3_fl_system_ApplicationDomainCI;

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
extern const void* const DAT_142ee3e70[];
extern const void* const DAT_142ee3df0[];
extern const void* const DAT_142ee3ed0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class ApplicationDomain : public Traits
{
public:
    ApplicationDomain(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ee3df0;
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

namespace fl_system
{
class ApplicationDomain;
}
}

namespace ClassTraits
{
namespace fl_system
{
class ApplicationDomain : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ApplicationDomain(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee3e70;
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
class ApplicationDomainClass : public Class
{
public:
    __declspec(nothrow) explicit ApplicationDomainClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee3ed0;
    }
};
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7610
Pickable<Traits> ApplicationDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ApplicationDomain), 0)) ApplicationDomain(vm, AS3_fl_system_ApplicationDomainCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::ApplicationDomain), 0))
            InstanceTraits::fl_system::ApplicationDomain(vm, AS3_fl_system_ApplicationDomainCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ApplicationDomainClass), 0)) ApplicationDomainClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a7610

// @f4 0x1422a77d0
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::MakeClassTraits   as3_obj_system_system.cpp:208
namespace f4m_1422a77e0 {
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
extern const ClassInfo AS3_fl_system_SystemCI;
extern const void* const DAT_142ee5000[];
extern const void* const DAT_142ee5060[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142ee5000;
    }
    static Pickable<System> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_system {
class System;
}}

namespace Classes { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char pad08[0x48];
    bool value;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(ClassTraits::fl_system::System& traits)
    {
        AS3_Class_ctor(this, &traits);
        value = false;
        vtable = DAT_142ee5060;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422a77e0
Pickable<ClassTraits::fl_system::System> ClassTraits::fl_system::System::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<System> ctr(new (mh) System(vm, AS3_fl_system_SystemCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_system::System> itr(static_cast<InstanceTraits::fl_system::System*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_system_SystemCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_system::System> cl(new (mh) Classes::fl_system::System(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1422a77e0

// @f4 0x1422a7d90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,0,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1422a7da0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581218;
extern void (*AS3_ThunkFunc0_Method_3)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_2(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_3(DAT_146581218 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a7da0

// @f4 0x1422a7f00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::System,2,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1422a7f10 {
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

namespace Classes { namespace fl_system { 
class System : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::System::*AS3_ThunkFunc1_Method_2)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422a7f10
template <>
void ThunkFunc1<Classes::fl_system::System, 2, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_system::System* obj = static_cast<Classes::fl_system::System*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_2)(args.Result, args.a0);
}
}   // namespace f4m_1422a7f10

// @f4 0x1422a7fe0
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::MakeClassTraits   as3_obj_system_securitydomain.cpp:114
namespace f4m_1422a7ff0 {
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
extern const ClassInfo AS3_fl_system_SecurityDomainCI;
extern const void* const DAT_142ee4a10[];
extern const void* const DAT_142ee4990[];
extern const void* const DAT_142ee4a70[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142ee4a10;
    }
    static Pickable<SecurityDomain> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142ee4990;
    }
};
}}
}}}

// src: PC_PDB_2019 0x1422a7ff0
Pickable<ClassTraits::fl_system::SecurityDomain> ClassTraits::fl_system::SecurityDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SecurityDomain> ctr(new (mh) SecurityDomain(vm, AS3_fl_system_SecurityDomainCI));
    Pickable<InstanceTraits::fl_system::SecurityDomain> itr(new (mh) InstanceTraits::fl_system::SecurityDomain(vm, AS3_fl_system_SecurityDomainCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
    {
        AS3_Class_ctor(cl, ctr.pV);
        *reinterpret_cast<const void**>(cl) = DAT_142ee4a70;
    }
    return ctr;
}
}   // namespace f4m_1422a7ff0

// @f4 0x1422a80d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,3,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422a80e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581248;
extern void (*AS3_ThunkFunc0_Method_4)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_3(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_4(DAT_146581248 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a80e0

// @f4 0x1422a8160
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,4,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422a8170 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581258;
extern void (*AS3_ThunkFunc0_Method_5)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_4(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_5(DAT_146581258 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a8170

// @f4 0x1422a81f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,5,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422a8200 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581268;
extern void (*AS3_ThunkFunc0_Method_6)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_5(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_6(DAT_146581268 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a8200

// @f4 0x1422a8620
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::MakeClassTraits   as3_obj_system_loadercontext.cpp:107
namespace f4m_1422a8630 {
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
extern const ClassInfo AS3_fl_system_LoaderContextCI;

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
extern const void* const DAT_142ee4c60[];
extern const void* const DAT_142ee4be0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class LoaderContext : public Traits
{
public:
    LoaderContext(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor_2(this, vm, info);
        VirtualTable = DAT_142ee4be0;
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

namespace fl_system
{
class LoaderContext;
}
}

namespace ClassTraits
{
namespace fl_system
{
class LoaderContext : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    LoaderContext(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee4c60;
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
namespace fl_system
{
// src: PC_PDB_2019 0x1422a8630
Pickable<Traits> LoaderContext::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(LoaderContext), 0)) LoaderContext(vm, AS3_fl_system_LoaderContextCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::LoaderContext), 0))
            InstanceTraits::fl_system::LoaderContext(vm, AS3_fl_system_LoaderContextCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a8630

// @f4 0x1422a8ae0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::MakeClassTraits   as3_obj_system_security.cpp:102
namespace f4m_1422a8af0 {
struct MemoryHeap_1422a8af0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1422a8af0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_1422a8af0 {
    uint8_t unk00[0x30];
    MemoryHeap_1422a8af0* heap;
};

struct ClassTraitsObj_1422a8af0 {
    void* vtbl;
};

struct InstanceTraitsObj_1422a8af0 {
    void* vtbl;
};

struct ClassObj_1422a8af0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
    const char* f4;
};

struct PickableClassTraits_1422a8af0 {
    ClassTraitsObj_1422a8af0* pV;
    PickableClassTraits_1422a8af0(ClassTraitsObj_1422a8af0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_system_SecurityCI;
extern uint8_t DAT_142ee4cc0;
extern uint8_t DAT_142ee4d20;
void fl_Object_ctor(ClassTraitsObj_1422a8af0* self, VM_1422a8af0& vm, const void* ci);
InstanceTraitsObj_1422a8af0* fl_Object_ctor_2(void* mem, VM_1422a8af0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_1422a8af0* ct, InstanceTraitsObj_1422a8af0* it);
void AS3_Class_ctor(ClassObj_1422a8af0* self, ClassTraitsObj_1422a8af0& ct);
}

// src: PC_PDB_2019 0x1422a8af0
PickableClassTraits_1422a8af0 MakeClassTraits_1422a8af0(VM_1422a8af0& vm) {
    MemoryHeap_1422a8af0* heap = vm.heap;
    ClassTraitsObj_1422a8af0* ct = (ClassTraitsObj_1422a8af0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_system_SecurityCI);
        ct->vtbl = &DAT_142ee4cc0;
    } else {
        ct = 0;
    }
    PickableClassTraits_1422a8af0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_1422a8af0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_system_SecurityCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_1422a8af0* cls = (ClassObj_1422a8af0*)heap->Alloc(0x78, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142ee4d20;
        cls->f0 = "application";
        cls->f1 = "localTrusted";
        cls->f2 = "localWithFile";
        cls->f3 = "localWithNetwork";
        cls->f4 = "remote";
    }
    return result;
}
}   // namespace f4m_1422a8af0

// @f4 0x1422a8cf0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>   as3_value.h:712
namespace f4m_1422a8d00 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d00

// @f4 0x1422a8d10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>   as3_value.h:712
namespace f4m_1422a8d20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d20

// @f4 0x1422a8d30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>   as3_value.h:712
namespace f4m_1422a8d40 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_3(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1422a8d40

// @f4 0x1422a8d60
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> >   as3_marshalling.h:1201
namespace f4m_1422a8d70 {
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
}   // namespace f4m_1422a8d70

// @f4 0x1422a8ea0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>   as3_value.h:675
namespace f4m_1422a8eb0 {
// src: PC_PDB_2019 0x1422a8eb0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>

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

namespace Instances { namespace fl_system {

class SecurityDomain : public Object
{
};

} } // namespace Instances::fl_system

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_system::SecurityDomain>(
    Pickable<GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_1422a8eb0

// @f4 0x1422a8eb0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>   as3_value.h:675
namespace f4m_1422a8ec0 {
// src: PC_PDB_2019 0x1422a8ec0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>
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
namespace fl_system
{

class LoaderContext : public Object
{
};

}   // namespace fl_system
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>);
}   // namespace f4m_1422a8ec0

// @f4 0x1422a8ec0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>   as3_value.h:675
namespace f4m_1422a8ed0 {
namespace Scaleform
{
namespace GFx { namespace AS3 {
class Object;
namespace Instances { namespace fl_system { class SecurityDomain; } }
}}
template <class T> struct Pickable { T* pV; };
namespace GFx { namespace AS3 {
class Value
{
public:
    template <class T> void Pick(Pickable<T> v);
    void Pick(Object* p);
};
}}
}

// src: PC_PDB_2019 0x1422a8ed0
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick((Scaleform::GFx::AS3::Object*)v.pV);
}
}   // namespace f4m_1422a8ed0

// @f4 0x1422a8fd0
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:180
namespace f4m_1422a8fe0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ee3e70;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_system_ApplicationDomain_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ee3e70;
    return object;
}
}   // namespace f4m_1422a8fe0

// @f4 0x1422a9000
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:145
namespace f4m_1422a9010 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3ed0[];
void AS3_Class_ctor(void*);

void* fl_system_ApplicationDomain_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee3ed0;
    return apArg1;
}
}   // namespace f4m_1422a9010

// @f4 0x1422a9030
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:125
namespace f4m_1422a9040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3df0[];
void fl_Object_ctor_2(void*);

void* fl_system_ApplicationDomain_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee3df0;
    return apArg1;
}
}   // namespace f4m_1422a9040

// @f4 0x1422a9060
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::ApplicationDomain   as3_obj_system_applicationdomain.cpp:45
namespace f4m_1422a9070 {
struct Object_1422a9070
{
    const void* vtable;          
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Inner_1422a9070
{
    char unk00[0x80];
    void* unk80;
};

struct Result_1422a9070
{
    char unk00[0x20];
    uint32_t flags;
};

extern const char DAT_142ee3d50;

void fl_Object_ctor_3(Object_1422a9070* self);
void* AS3_VM_GetFrameAppDomain(void* arg);

Object_1422a9070* fl_system_ApplicationDomain_ctor_4(Object_1422a9070* self)
{
    fl_Object_ctor_3(self);

    const void* vtableValue = &DAT_142ee3d50;
    self->vtable = vtableValue;

    void* childSource = ((Inner_1422a9070*)self->unk28)->unk80;
    Result_1422a9070* result = (Result_1422a9070*)AS3_VM_GetFrameAppDomain(childSource);
    void* storedResult = result;
    self->unk40 = storedResult;

    if (result)
    {
        uint32_t* flagPtr = &result->flags;
        uint32_t newFlags = *flagPtr + 1;
        newFlags = newFlags & 0x8fbfffff;
        *flagPtr = newFlags;
    }

    return self;
}
}   // namespace f4m_1422a9070

// @f4 0x1422a90b0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::Capabilities   as3_obj_system_capabilities.cpp:424
namespace f4m_1422a90c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3fa0[];
void fl_Object_ctor(void*);

void* fl_system_Capabilities_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee3fa0;
    return apArg1;
}
}   // namespace f4m_1422a90c0

// @f4 0x1422a90e0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::Capabilities   as3_obj_system_capabilities.cpp:37
namespace f4m_1422a90f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4000[];
void AS3_Class_ctor(void*);

void* fl_system_Capabilities_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4000;
    return apArg1;
}
}   // namespace f4m_1422a90f0

// @f4 0x1422a9110
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::IME   as3_obj_system_ime.cpp:189
namespace f4m_1422a9120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4600[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_system_IME_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ee4600;
    return apArg1;
}
}   // namespace f4m_1422a9120

// @f4 0x1422a9140
// Scaleform::GFx::AS3::Classes::fl_system::IME::IME   as3_obj_system_ime.cpp:37
namespace f4m_1422a9150 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4660[];
void AS3_Class_ctor(void*);

void* fl_system_IME_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4660;
    return apArg1;
}
}   // namespace f4m_1422a9150

// @f4 0x1422a9170
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::IMEConversionMode   as3_obj_system_imeconversionmode.cpp:69
namespace f4m_1422a9180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee47c0[];
void fl_Object_ctor(void*);

void* fl_system_IMEConversionMode_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee47c0;
    return apArg1;
}
}   // namespace f4m_1422a9180

// @f4 0x1422a91a0
// Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode::IMEConversionMode   as3_obj_system_imeconversionmode.cpp:43
namespace f4m_1422a91b0 {
extern uint8_t DAT_142ee4820[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_IMEConversionMode_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4820);
  argument1[10] = (uint64_t)"ALPHANUMERIC_FULL";
  argument1[0xb] = (uint64_t)"ALPHANUMERIC_HALF";
  argument1[0xc] = (uint64_t)"CHINESE";
  argument1[0xd] = (uint64_t)"JAPANESE_HIRAGANA";
  argument1[0xe] = (uint64_t)"JAPANESE_KATAKANA_FULL";
  argument1[0xf] = (uint64_t)"JAPANESE_KATAKANA_HALF";
  argument1[0x10] = (uint64_t)"KOREAN";
  argument1[0x11] = (uint64_t)"UNKNOWN";
  return argument1;
}
}   // namespace f4m_1422a91b0

// @f4 0x1422a9220
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:100
namespace f4m_1422a9230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4c60[];
void fl_Object_ctor(void*);

void* fl_system_LoaderContext_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4c60;
    return apArg1;
}
}   // namespace f4m_1422a9230

// @f4 0x1422a9250
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:78
namespace f4m_1422a9260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4be0[];
void fl_Object_ctor_2(void*);

void* fl_system_LoaderContext_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee4be0;
    return apArg1;
}
}   // namespace f4m_1422a9260

// @f4 0x1422a9280
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::LoaderContext   as3_obj_system_loadercontext.cpp:41
namespace f4m_1422a9290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char DAT_142ee4b40[];
void fl_Object_ctor_3(void*);

void* fl_system_LoaderContext_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee4b40;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9290

// @f4 0x1422a92c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::Security   as3_obj_system_security.cpp:95
namespace f4m_1422a92d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4cc0[];
void fl_Object_ctor(void*);

void* fl_system_Security_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4cc0;
    return apArg1;
}
}   // namespace f4m_1422a92d0

// @f4 0x1422a92f0
// Scaleform::GFx::AS3::Classes::fl_system::Security::Security   as3_obj_system_security.cpp:54
namespace f4m_1422a9300 {
extern uint8_t DAT_142ee4d20[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_Security_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4d20);
  argument1[10] = (uint64_t)"application";
  argument1[0xb] = (uint64_t)"localTrusted";
  argument1[0xc] = (uint64_t)"localWithFile";
  argument1[0xd] = (uint64_t)"localWithNetwork";
  argument1[0xe] = (uint64_t)"remote";
  return argument1;
}
}   // namespace f4m_1422a9300

// @f4 0x1422a9350
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:107
namespace f4m_1422a9360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a10[];
void fl_Object_ctor(void*);

void* fl_system_SecurityDomain_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4a10;
    return apArg1;
}
}   // namespace f4m_1422a9360

// @f4 0x1422a9380
// Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:73
namespace f4m_1422a9390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a70[];
void AS3_Class_ctor(void*);

void* fl_system_SecurityDomain_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee4a70;
    return apArg1;
}
}   // namespace f4m_1422a9390

// @f4 0x1422a93b0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:53
namespace f4m_1422a93c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4990[];
void fl_Object_ctor_2(void*);

void* fl_system_SecurityDomain_ctor_3(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ee4990;
    return apArg1;
}
}   // namespace f4m_1422a93c0

// @f4 0x1422a93e0
// Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain::SecurityDomain   as3_obj_system_securitydomain.cpp:37
namespace f4m_1422a93f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee48f0[];
void fl_Object_ctor_3(void*);

void* fl_system_SecurityDomain_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ee48f0;
    return apArg1;
}
}   // namespace f4m_1422a93f0

// @f4 0x1422a9410
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::SecurityPanel   as3_obj_system_securitypanel.cpp:67
namespace f4m_1422a9420 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4e90[];
void fl_Object_ctor(void*);

void* fl_system_SecurityPanel_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee4e90;
    return apArg1;
}
}   // namespace f4m_1422a9420

// @f4 0x1422a9440
// Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel::SecurityPanel   as3_obj_system_securitypanel.cpp:42
namespace f4m_1422a9450 {
extern uint8_t DAT_142ee4ef0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_system_SecurityPanel_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4ef0);
  argument1[10] = (uint64_t)"camera";
  argument1[0xb] = (uint64_t)"default";
  argument1[0xc] = (uint64_t)"display";
  argument1[0xd] = (uint64_t)"localStorage";
  argument1[0xe] = (uint64_t)"microphone";
  argument1[0xf] = (uint64_t)"privacy";
  argument1[0x10] = (uint64_t)"settingsManager";
  return argument1;
}
}   // namespace f4m_1422a9450

// @f4 0x1422a94c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::System   as3_obj_system_system.cpp:201
namespace f4m_1422a94d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5000[];
void fl_Object_ctor(void*);

void* fl_system_System_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ee5000;
    return apArg1;
}
}   // namespace f4m_1422a94d0

// @f4 0x1422a94f0
// Scaleform::GFx::AS3::Classes::fl_system::System::System   as3_obj_system_system.cpp:98
namespace f4m_1422a9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142ee5060[];
void AS3_Class_ctor(void*);

void* fl_system_System_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ee5060;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9500

// @f4 0x1422a9550
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system:   as3_marshalling.h:2156
namespace f4m_1422a9560 {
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

void target_1422a9560(UnboxArgV0* self) {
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
}   // namespace f4m_1422a9560

// @f4 0x1422a95f0
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::~ApplicationDomain
namespace f4m_1422a9600 {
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

struct __declspec(novtable) TraitsSub_1422a9600 : public Traits {
    virtual ~TraitsSub_1422a9600();
};

TraitsSub_1422a9600::~TraitsSub_1422a9600() {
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
}   // namespace f4m_1422a9600

// @f4 0x1422a9670
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::~ApplicationDomain
namespace f4m_1422a9680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void AS3_Instance_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_system_ApplicationDomain_dtor(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422a9680

// @f4 0x1422a96c0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::~Capabilities
namespace f4m_1422a96d0 {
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

struct __declspec(novtable) TraitsSub_1422a96d0 : public Traits {
    virtual ~TraitsSub_1422a96d0();
};

TraitsSub_1422a96d0::~TraitsSub_1422a96d0() {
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
}   // namespace f4m_1422a96d0

// @f4 0x1422a9730
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::~IME
namespace f4m_1422a9740 {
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

struct __declspec(novtable) TraitsSub_1422a9740 : public Traits {
    virtual ~TraitsSub_1422a9740();
};

TraitsSub_1422a9740::~TraitsSub_1422a9740() {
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
}   // namespace f4m_1422a9740

// @f4 0x1422a97a0
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::~IMEConversionMode
namespace f4m_1422a97b0 {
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

struct __declspec(novtable) TraitsSub_1422a97b0 : public Traits {
    virtual ~TraitsSub_1422a97b0();
};

TraitsSub_1422a97b0::~TraitsSub_1422a97b0() {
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
}   // namespace f4m_1422a97b0

// @f4 0x1422a9810
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::~LoaderContext
namespace f4m_1422a9820 {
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

struct __declspec(novtable) TraitsSub_1422a9820 : public Traits {
    virtual ~TraitsSub_1422a9820();
};

TraitsSub_1422a9820::~TraitsSub_1422a9820() {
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
}   // namespace f4m_1422a9820

// @f4 0x1422a9880
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::~LoaderContext
namespace f4m_1422a9890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x8];
    Object2* m58; // +0x58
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

void AS3_Instance_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_system_LoaderContext_dtor(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object2*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m48->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->m48;
            apArg1->m48->m20 = apArg1->m48->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value4);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1422a9890

// @f4 0x1422a9900
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::~Security
namespace f4m_1422a9910 {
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

struct __declspec(novtable) TraitsSub_1422a9910 : public Traits {
    virtual ~TraitsSub_1422a9910();
};

TraitsSub_1422a9910::~TraitsSub_1422a9910() {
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
}   // namespace f4m_1422a9910

// @f4 0x1422a9970
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::~SecurityDomain
namespace f4m_1422a9980 {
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

struct __declspec(novtable) TraitsSub_1422a9980 : public Traits {
    virtual ~TraitsSub_1422a9980();
};

TraitsSub_1422a9980::~TraitsSub_1422a9980() {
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
}   // namespace f4m_1422a9980

// @f4 0x1422a9a00
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::~SecurityPanel
namespace f4m_1422a9a10 {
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

struct __declspec(novtable) TraitsSub_1422a9a10 : public Traits {
    virtual ~TraitsSub_1422a9a10();
};

TraitsSub_1422a9a10::~TraitsSub_1422a9a10() {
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
}   // namespace f4m_1422a9a10

// @f4 0x1422a9a70
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::~System
namespace f4m_1422a9a80 {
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

struct __declspec(novtable) TraitsSub_1422a9a80 : public Traits {
    virtual ~TraitsSub_1422a9a80();
};

TraitsSub_1422a9a80::~TraitsSub_1422a9a80() {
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
}   // namespace f4m_1422a9a80

// @f4 0x1422a9ae0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::operator=   as3_abc_type.h:193
namespace f4m_1422a9af0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1422a9af0(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1422a9af0

// @f4 0x1422a9b60
// Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9b70 {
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

Traits* target_1422a9b70(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a9b70

// @f4 0x1422a9bd0
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9be0 {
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

void* fl_system_ApplicationDomain_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9be0

// @f4 0x1422a9c10
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9c20 {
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

void* fl_system_ApplicationDomain_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c20

// @f4 0x1422a9c50
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::`scalar deleting destructor'
namespace f4m_1422a9c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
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
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_system_ApplicationDomain_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c60

// @f4 0x1422a9cc0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::`scalar deleting destructor'
namespace f4m_1422a9cd0 {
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

Traits* target_1422a9cd0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a9cd0

// @f4 0x1422a9d30
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::`scalar deleting destructor'
namespace f4m_1422a9d40 {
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

void* fl_system_Capabilities_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9d40

// @f4 0x1422a9d70
// Scaleform::GFx::AS3::ClassTraits::fl_system::IME::`scalar deleting destructor'
namespace f4m_1422a9d80 {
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
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_Traits_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_system_IME_scalar_deleting_destructor(Object* apArg1, int apArg2)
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
}   // namespace f4m_1422a9d80

// @f4 0x1422a9de0
// Scaleform::GFx::AS3::Classes::fl_system::IME::`scalar deleting destructor'
namespace f4m_1422a9df0 {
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

void* fl_system_IME_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9df0

// @f4 0x1422a9e20
// Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode::`scalar deleting destructor'
namespace f4m_1422a9e30 {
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

Traits* target_1422a9e30(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a9e30

// @f4 0x1422a9e90
// Scaleform::GFx::AS3::Classes::fl_system::IMEConversionMode::`scalar deleting destructor'
namespace f4m_1422a9ea0 {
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

void* fl_system_IMEConversionMode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9ea0

// @f4 0x1422a9ed0
// Scaleform::GFx::AS3::ClassTraits::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9ee0 {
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

Traits* target_1422a9ee0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a9ee0

// @f4 0x1422a9f40
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9f50 {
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

void* fl_system_LoaderContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f50

// @f4 0x1422a9f80
// Scaleform::GFx::AS3::Instances::fl_system::LoaderContext::`scalar deleting destructor'
namespace f4m_1422a9f90 {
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
void fl_system_LoaderContext_dtor(void*, int);

void* fl_system_LoaderContext_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_system_LoaderContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f90

// @f4 0x1422a9fc0
// Scaleform::GFx::AS3::ClassTraits::fl_system::Security::`scalar deleting destructor'
namespace f4m_1422a9fd0 {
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

Traits* target_1422a9fd0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422a9fd0

// @f4 0x1422aa030
// Scaleform::GFx::AS3::Classes::fl_system::Security::`scalar deleting destructor'
namespace f4m_1422aa040 {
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

void* fl_system_Security_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa040

// @f4 0x1422aa070
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa080 {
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

Traits* target_1422aa080(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422aa080

// @f4 0x1422aa0e0
// Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa0f0 {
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

void* fl_system_SecurityDomain_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa0f0

// @f4 0x1422aa120
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa130 {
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

void* fl_system_SecurityDomain_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa130

// @f4 0x1422aa160
// Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain::`scalar deleting destructor'
namespace f4m_1422aa170 {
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

void* fl_system_SecurityDomain_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa170

// @f4 0x1422aa1a0
// Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel::`scalar deleting destructor'
namespace f4m_1422aa1b0 {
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

Traits* target_1422aa1b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422aa1b0

// @f4 0x1422aa210
// Scaleform::GFx::AS3::Classes::fl_system::SecurityPanel::`scalar deleting destructor'
namespace f4m_1422aa220 {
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

void* fl_system_SecurityPanel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa220

// @f4 0x1422aa250
// Scaleform::GFx::AS3::ClassTraits::fl_system::System::`scalar deleting destructor'
namespace f4m_1422aa260 {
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

Traits* target_1422aa260(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422aa260

// @f4 0x1422aa2c0
// Scaleform::GFx::AS3::Classes::fl_system::System::`scalar deleting destructor'
namespace f4m_1422aa2d0 {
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

void* fl_system_System_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa2d0

// @f4 0x1422aa5d0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::MakeInstance   as3_obj_system_loadercontext.h:121
namespace f4m_1422aa5e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4b40[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object*, void*);

void* fl_system_LoaderContext_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        result->m40 = 0;
        result->m0 = DAT_142ee4b40;
        apArg1->m0 = result;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace f4m_1422aa5e0

// @f4 0x1422aa650
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::MakeInstance   as3_obj_system_securitydomain.h:106
namespace f4m_1422aa660 {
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

extern unsigned char DAT_142ee48f0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*);

void* fl_system_SecurityDomain_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ee48f0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422aa660

// @f4 0x1422aa6c0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::MakeInstanceS   as3_obj_system_applicationdomain.h:164
namespace f4m_1422aa6d0 {
// src: PC_PDB_2019 0x1422aa6d0 (declaration types; members are read and written at byte offsets)

struct VM1422aa6d0;
struct Domain1422aa6d0 { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits1422aa6d0 {
    uint8_t pad00[0x80];
    VM1422aa6d0* pVM;
    VM1422aa6d0& GetVM() const { return *pVM; }
};
extern const void* const DAT_142ee3d50[];
Domain1422aa6d0* AS3_VM_GetFrameAppDomain(VM1422aa6d0&) throw();
uint8_t* AS3_Traits_Alloc(uint8_t*);
void fl_Object_ctor_3(void*, uint8_t*) throw();

struct Base1422aa6d0 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits1422aa6d0* pTraits;
    uint8_t pad30[0x10];
    Base1422aa6d0(uint8_t* t) { fl_Object_ctor_3(this, t); }
    Traits1422aa6d0& GetTraits() const { return *pTraits; }
    VM1422aa6d0& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj1422aa6d0 : Base1422aa6d0 {
    Domain1422aa6d0* VMDomain;
    Obj1422aa6d0(uint8_t* t) : Base1422aa6d0(t) {
        vt = DAT_142ee3d50;
        VMDomain = AS3_VM_GetFrameAppDomain(GetVM());
        if (VMDomain) VMDomain->AddRef();
    }
};

uint8_t* fl_system_ApplicationDomain_MakeInstanceS(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    Obj1422aa6d0* r0 = new (AS3_Traits_Alloc(a2)) Obj1422aa6d0(a2);
    *(Obj1422aa6d0**)(a1) = r0;
    return a1;
}
}   // namespace f4m_1422aa6d0

// @f4 0x1422aa760
// Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain::MakeObject   as3_obj_system_applicationdomain.cpp:132
namespace f4m_1422aa770 {
// src: PC_PDB_2019 0x1422aa770 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_system_ApplicationDomain_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_Object_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ee3d50;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = AS3_VM_GetFrameAppDomain((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        v1 = r0;
        v2 = v0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_1422aa770

// @f4 0x1422aa7e0
// Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext::MakeObject   as3_obj_system_loadercontext.cpp:85
namespace f4m_1422aa7f0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    bool pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char DAT_142ee4b40[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void* fl_Object_ctor_3(Object*, void*) throw();
void fl_system_LoaderContext_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142ee4b40;
        (&result->m48)[0] = 0;
        (&result->m50)[0] = 0;
        result->m58 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_1422aa7f0

// @f4 0x1422aa850
// Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain::MakeObject   as3_obj_system_securitydomain.cpp:60
namespace f4m_1422aa860 {
extern unsigned char DAT_142ee48f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_system_SecurityDomain_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, source);
        created->unknown000 = DAT_142ee48f0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1422aa860

// @f4 0x1422aa8f0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::Set   as3_abc_type.h:265
namespace f4m_1422aa900 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1422aa900(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1422aa900

// @f4 0x1422aa960
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::SetAppDomain   as3_obj_system_applicationdomain.cpp:100
namespace f4m_1422aa970 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_SPtr_SetPtr(void*);

void fl_system_ApplicationDomain_SetAppDomain(Object* apArg1)
{
    AS3_SPtr_SetPtr(&apArg1->m40);
}
}   // namespace f4m_1422aa970

// @f4 0x1422aa970
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::SetPtr   as3_abc_type.h:250
namespace f4m_1422aa980 {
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
}   // namespace f4m_1422aa980

// @f4 0x1422aa9f0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::avHardwareDisableGet   as3_obj_system_capabilities.cpp:42
namespace f4m_1422aaa00 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void avHardwareDisableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::avHardwareDisableGet() is not implemented"
void Capabilities::avHardwareDisableGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::avHardwareDisableGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aaa00

// @f4 0x1422aab90
// Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain::currentDomainGet   as3_obj_system_applicationdomain.cpp:150
namespace f4m_1422aaba0 {
// src: PC_PDB_2019 0x1422aaba0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* AS3_SPtr_SetPtr(uint8_t*, uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_system_ApplicationDomain_currentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    r2 = AS3_Traits_Alloc((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        fl_Object_ctor_3(r2, (uint8_t*)t1);
        *(uint64_t*)(r2) = (uint64_t)DAT_142ee3d50;
        t3 = *(uint64_t*)(r2 + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        r5 = AS3_VM_GetFrameAppDomain((uint8_t*)t4);
        *(uint64_t*)(r2 + 0x40) = (uint64_t)r5;
        if (((uint64_t)r5 != (uint64_t)0)) {
            *(uint32_t*)(r5 + 0x20) = ((*(uint32_t*)(r5 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r5;
        } else {
            v0 = 0;
        }
        v1 = v0;
        v2 = r2;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(a1);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(a1);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    AS3_SPtr_SetPtr((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace f4m_1422aaba0

// @f4 0x1422aac70
// Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain::currentDomainGet   as3_obj_system_securitydomain.cpp:78
namespace f4m_1422aac80 {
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

template <class T> class SPtr;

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
namespace fl_system { class SecurityDomain; }
}

namespace Classes {
namespace fl_system {

class SecurityDomain
{
public:
    void currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SecurityDomain::currentDomainGet() is not implemented"
void SecurityDomain::currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SecurityDomain::currentDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aac80

// @f4 0x1422aaca0
// Scaleform::GFx::AS3::Classes::fl_system::IME::doConversion   as3_obj_system_ime.cpp:133
namespace f4m_1422aacb0 {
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

namespace Classes {
namespace fl_system {

class IME
{
public:
    void doConversion(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::IME::doConversion() is not implemented"
void IME::doConversion(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::IME::doConversion() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aacb0

// @f4 0x1422aaf00
// Scaleform::GFx::AS3::Classes::fl_system::System::exit   as3_obj_system_system.cpp:116
namespace f4m_1422aaf10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf10;
struct Object2_1422aaf10;
struct Object3_1422aaf10;
struct Object4_1422aaf10;
struct Object5_1422aaf10;

struct Object_1422aaf10
{
    uint8_t pad0[0x28];
    Object2_1422aaf10* m28; // +0x28
};

struct Object2_1422aaf10
{
    uint8_t pad0[0x80];
    Object3_1422aaf10* m80; // +0x80
};

struct Object3_1422aaf10
{
    uint8_t pad0[0x2d0];
    Object4_1422aaf10* m2d0; // +0x2d0
};

struct Object4_1422aaf10
{
    uint8_t pad0[0x10];
    Object5_1422aaf10* m10; // +0x10
};

struct Object5_1422aaf10
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void* fl_system_System_exit(Object_1422aaf10* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m10->m2f80 |= 0x200000;
    return value;
}
}   // namespace f4m_1422aaf10

// @f4 0x1422aaf30
// Scaleform::GFx::AS3::Classes::fl_system::System::gc   as3_obj_system_system.cpp:123
namespace f4m_1422aaf40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf40;
struct Object2_1422aaf40;
struct Object3_1422aaf40;
struct Object4_1422aaf40;

struct Object_1422aaf40
{
    uint8_t pad0[0x28];
    Object2_1422aaf40* m28; // +0x28
};

struct Object2_1422aaf40
{
    uint8_t pad0[0x80];
    Object3_1422aaf40* m80; // +0x80
};

struct Object3_1422aaf40
{
    uint8_t pad0[0x18];
    Object4_1422aaf40* m18; // +0x18
};

struct Object4_1422aaf40
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


void* fl_system_System_gc(Object_1422aaf40* apArg1)
{
    void* value = apArg1->m28->m80->m18;
    apArg1->m28->m80->m18->me0 = 0x28;
    return value;
}
}   // namespace f4m_1422aaf40

// @f4 0x1422ab080
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasAccessibilityGet   as3_obj_system_capabilities.cpp:49
namespace f4m_1422ab090 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422ab090;

struct Object_1422ab090
{
    unsigned char m0; // +0x0
};


void fl_system_Capabilities_hasAccessibilityGet(void* apArg1, Object_1422ab090* apArg2)
{
    apArg2->m0 = 0;
}
}   // namespace f4m_1422ab090

// @f4 0x1422ab090
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasAudioEncoderGet   as3_obj_system_capabilities.cpp:62
namespace f4m_1422ab0a0 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasAudioEncoderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasAudioEncoderGet() is not implemented"
void Capabilities::hasAudioEncoderGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasAudioEncoderGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422ab0a0

// @f4 0x1422ab0c0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasAudioGet   as3_obj_system_capabilities.cpp:55
namespace f4m_1422ab0d0 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasAudioGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasAudioGet() is not implemented"
void Capabilities::hasAudioGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasAudioGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422ab0d0

// @f4 0x1422ab0f0
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::hasDefinition   as3_obj_system_applicationdomain.cpp:78
namespace f4m_1422ab100 {
struct TextEntry_1422ab100 {
    const char* text;                          
};

struct StringHolder_1422ab100 {
    TextEntry_1422ab100* entry;                
};

struct StringView_1422ab100 {
    const char* text;                          
    uint64_t length;                           
};

struct Helper_1422ab100 {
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
    void* arg;                                 
};

struct Context_1422ab100 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    Helper_1422ab100* helper;                  
    uint64_t unk30;                            
    uint64_t unk38;                            
    void* lookup;                              
};

struct RefObject_1422ab100 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint32_t refCount;                         
    uint32_t unk24;                            
};

struct Variant_1422ab100 {
    int32_t bits;                              
    uint64_t value;                            
    uint64_t extra;                            
};

struct Result_1422ab100 {
    uint64_t unk00;                            
    uintptr_t handle;                          
    Variant_1422ab100 variant;                 
};

void* AS3_Multiname_ctor(Result_1422ab100* out, void* arg, const StringView_1422ab100* view);
void* AS3_VMAppDomain_GetClassTrait(void* lookup, void* intermediate);
void AS3_Value_ReleaseWeakRef(Variant_1422ab100* variant);
void AS3_Value_ReleaseInternal(Variant_1422ab100* variant);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject_1422ab100* object);

void fl_system_ApplicationDomain_hasDefinition(Context_1422ab100* context, bool* result, StringHolder_1422ab100* stringHolder)
{
    const char* text = stringHolder->entry->text;
    StringView_1422ab100 view;
    view.text = text;
    if (text)
        view.length = strlen(text);
    else
        view.length = 0;

    Result_1422ab100 value;
    Helper_1422ab100* helper = context->helper;
    void* lookup = context->lookup;
    void* helperArgument = helper->arg;
    void* intermediate = AS3_Multiname_ctor(&value, helperArgument, &view);
    void* found = AS3_VMAppDomain_GetClassTrait(lookup, intermediate);
    int bits = value.variant.bits;
    *result = found != 0;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            AS3_Value_ReleaseWeakRef(&value.variant);
        else
            AS3_Value_ReleaseInternal(&value.variant);
    }

    uintptr_t handle = value.handle;
    if (handle != 0 && !(handle & 1)) {
        RefObject_1422ab100* object = reinterpret_cast<RefObject_1422ab100*>(handle);
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0) {
            object->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}
}   // namespace f4m_1422ab100

// @f4 0x1422ab1b0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasEmbeddedVideoGet   as3_obj_system_capabilities.cpp:69
namespace f4m_1422ab1c0 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasEmbeddedVideoGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasEmbeddedVideoGet() is not implemented"
void Capabilities::hasEmbeddedVideoGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasEmbeddedVideoGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422ab1c0

// @f4 0x1422ab1e0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasIMEGet   as3_obj_system_capabilities.cpp:76
namespace f4m_1422ab1f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

void fl_system_Capabilities_hasIMEGet(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x2d0) + 0x10);
  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x18)))((uint64_t)(value1 + 0x10), (uint64_t)(0x1b));
  if (value1 != 0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value1));
  }
  *(bool *)argument2 = value1 != 0;
  return;
}
}   // namespace f4m_1422ab1f0

// @f4 0x1422ab240
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasMP3Get   as3_obj_system_capabilities.cpp:90
namespace f4m_1422ab250 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasMP3Get(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasMP3Get() is not implemented"
void Capabilities::hasMP3Get(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasMP3Get() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422ab250

// @f4 0x1422ab270
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasPrintingGet   as3_obj_system_capabilities.cpp:97
namespace f4m_1422ab280 {
void fl_system_Capabilities_hasPrintingGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab280

// @f4 0x1422ab280
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasScreenBroadcastGet   as3_obj_system_capabilities.cpp:103
namespace f4m_1422ab290 {
void fl_system_Capabilities_hasScreenBroadcastGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab290

// @f4 0x1422ab290
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasScreenPlaybackGet   as3_obj_system_capabilities.cpp:109
namespace f4m_1422ab2a0 {
void fl_system_Capabilities_hasScreenPlaybackGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab2a0

// @f4 0x1422ab2a0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasStreamingAudioGet   as3_obj_system_capabilities.cpp:115
namespace f4m_1422ab2b0 {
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

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasStreamingAudioGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasStreamingAudioGet() is not implemented"
void Capabilities::hasStreamingAudioGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasStreamingAudioGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422ab2b0

// @f4 0x1422ab2d0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasStreamingVideoGet   as3_obj_system_capabilities.cpp:122
namespace f4m_1422ab2e0 {
struct Log_1422ab2e0
{
    virtual ~Log_1422ab2e0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab2e0 { unsigned char unknown[0x20]; Log_1422ab2e0* log; };
struct Runtime_1422ab2e0 { unsigned char unknown[0x80]; Services_1422ab2e0* services; };
struct Binding_1422ab2e0 { unsigned char unknown[0x28]; Runtime_1422ab2e0* runtime; };
extern const char DAT_142ee42b0[];

void fl_system_Capabilities_hasStreamingVideoGet(const Binding_1422ab2e0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee42b0);
}
}   // namespace f4m_1422ab2e0

// @f4 0x1422ab300
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasTLSGet   as3_obj_system_capabilities.cpp:129
namespace f4m_1422ab310 {
struct Log_1422ab310
{
    virtual ~Log_1422ab310();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab310 { unsigned char unknown[0x20]; Log_1422ab310* log; };
struct Runtime_1422ab310 { unsigned char unknown[0x80]; Services_1422ab310* services; };
struct Binding_1422ab310 { unsigned char unknown[0x28]; Runtime_1422ab310* runtime; };
extern const char DAT_142ee4300[];

void fl_system_Capabilities_hasTLSGet(const Binding_1422ab310* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4300);
}
}   // namespace f4m_1422ab310

// @f4 0x1422ab330
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::hasVideoEncoderGet   as3_obj_system_capabilities.cpp:136
namespace f4m_1422ab340 {
struct Log_1422ab340
{
    virtual ~Log_1422ab340();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab340 { unsigned char unknown[0x20]; Log_1422ab340* log; };
struct Runtime_1422ab340 { unsigned char unknown[0x80]; Services_1422ab340* services; };
struct Binding_1422ab340 { unsigned char unknown[0x28]; Runtime_1422ab340* runtime; };
extern const char DAT_142ee4350[];

void fl_system_Capabilities_hasVideoEncoderGet(const Binding_1422ab340* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4350);
}
}   // namespace f4m_1422ab340

// @f4 0x1422ab360
// Scaleform::GFx::AS3::Classes::fl_system::System::imeGet   as3_obj_system_system.cpp:103
namespace f4m_1422ab370 {
struct Log_1422ab370
{
    virtual ~Log_1422ab370();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab370 { unsigned char unknown[0x20]; Log_1422ab370* log; };
struct Runtime_1422ab370 { unsigned char unknown[0x80]; Services_1422ab370* services; };
struct Binding_1422ab370 { unsigned char unknown[0x28]; Runtime_1422ab370* runtime; };
extern const char DAT_142ee5140[];

void fl_system_System_imeGet(const Binding_1422ab370* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee5140);
}
}   // namespace f4m_1422ab370

// @f4 0x1422ab390
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::isDebuggerGet   as3_obj_system_capabilities.cpp:143
namespace f4m_1422ab3a0 {
void fl_system_Capabilities_isDebuggerGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab3a0

// @f4 0x1422ab3a0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::languageGet   as3_obj_system_capabilities.cpp:149
namespace f4m_1422ab3b0 {
struct Log_1422ab3b0
{
    virtual ~Log_1422ab3b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab3b0 { unsigned char unknown[0x20]; Log_1422ab3b0* log; };
struct Runtime_1422ab3b0 { unsigned char unknown[0x80]; Services_1422ab3b0* services; };
struct Binding_1422ab3b0 { unsigned char unknown[0x28]; Runtime_1422ab3b0* runtime; };
extern const char DAT_142ee43a0[];

void fl_system_Capabilities_languageGet(const Binding_1422ab3b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee43a0);
}
}   // namespace f4m_1422ab3b0

// @f4 0x1422ab3d0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::localFileReadDisableGet   as3_obj_system_capabilities.cpp:156
namespace f4m_1422ab3e0 {
void fl_system_Capabilities_localFileReadDisableGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_1422ab3e0

// @f4 0x1422ab460
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::osGet   as3_obj_system_capabilities.cpp:171
#pragma push_macro("F4_ASSTRING_DECL")
namespace f4m_1422ab470 {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char DAT_142ee45f8[];

void fl_system_Capabilities_osGet(void*, Scaleform::GFx::ASString& result)
{
    result = DAT_142ee45f8;
}
}   // namespace f4m_1422ab470
#pragma pop_macro("F4_ASSTRING_DECL")

// @f4 0x1422ab470
// Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain::parentDomainGet   as3_obj_system_applicationdomain.cpp:51
namespace f4m_1422ab480 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422ab480 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint64_t AS3_VMAppDomain_GetParent(uint64_t);
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* fl_Object_ctor_3(uint8_t*, uint8_t*);
uint8_t* AS3_SPtr_SetPtr(uint8_t*, uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);

struct Vol1422ab480_0_uint64_t
{
    uint64_t volatile f;
};

void fl_system_ApplicationDomain_parentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint64_t t8;
    t0 = *(uint64_t*)(self + 0x40);
    r1 = AS3_VMAppDomain_GetParent(t0);
    if ((r1 == (uint64_t)0)) {
        t2 = *(uint64_t*)(a1);
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((Vol1422ab480_0_uint64_t*)(a1))->f = (t2 + 0xffffffffffffffffull);
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t2);
                }
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            }
        } else {
            return;
        }
    } else {
        t3 = *(uint64_t*)(self + 0x28);
        r4 = AS3_Traits_Alloc((uint8_t*)t3);
        if (((uint64_t)r4 != (uint64_t)0)) {
            fl_Object_ctor_3(r4, (uint8_t*)t3);
            t5 = *(uint64_t*)(r4 + 0x28);
            *(uint64_t*)(r4) = (uint64_t)DAT_142ee3d50;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x80);
            r7 = AS3_VM_GetFrameAppDomain((uint8_t*)t6);
            *(uint64_t*)(r4 + 0x40) = (uint64_t)r7;
            if (((uint64_t)r7 != (uint64_t)0)) {
                *(uint32_t*)(r7 + 0x20) = ((*(uint32_t*)(r7 + 0x20) + 1) & 0x8fbfffffu);
                v0 = r7;
            } else {
                v0 = 0;
            }
            v1 = r4;
            v2 = v0;
        } else {
            v1 = 0;
            v2 = 0;
        }
        t8 = *(uint64_t*)(a1);
        if (((uint64_t)v1 != t8)) {
            if ((t8 != (uint64_t)0)) {
                if (((uint8_t)((uint8_t)t8 & (uint8_t)0x1) != (uint8_t)0x0)) {
                    *(uint64_t*)(a1) = (t8 + 0xffffffffffffffffull);
                } else {
                    if (((*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) & 0x3fffff) != 0)) {
                        *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) - 1);
                        AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t8);
                    }
                }
            }
            *(uint64_t*)(a1) = (uint64_t)v1;
        }
        AS3_SPtr_SetPtr((uint8_t*)(*(uint64_t*)(a1) + (uint64_t)0x40), (uint8_t*)r1);
        return;
    }
}
}   // namespace f4m_1422ab480

// @f4 0x1422ab5a0
// Scaleform::GFx::AS3::Classes::fl_system::System::pause   as3_obj_system_system.cpp:130
namespace f4m_1422ab5b0 {
struct Log_1422ab5b0
{
    virtual ~Log_1422ab5b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab5b0 { unsigned char unknown[0x20]; Log_1422ab5b0* log; };
struct Runtime_1422ab5b0 { unsigned char unknown[0x80]; Services_1422ab5b0* services; };
struct Binding_1422ab5b0 { unsigned char unknown[0x28]; Runtime_1422ab5b0* runtime; };
extern const char DAT_142ee5178[];

void fl_system_System_pause(const Binding_1422ab5b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee5178);
}
}   // namespace f4m_1422ab5b0

// @f4 0x1422ab5d0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::pixelAspectRatioGet   as3_obj_system_capabilities.cpp:177
namespace f4m_1422ab5e0 {
struct Log_1422ab5e0
{
    virtual ~Log_1422ab5e0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab5e0 { unsigned char unknown[0x20]; Log_1422ab5e0* log; };
struct Runtime_1422ab5e0 { unsigned char unknown[0x80]; Services_1422ab5e0* services; };
struct Binding_1422ab5e0 { unsigned char unknown[0x28]; Runtime_1422ab5e0* runtime; };
extern const char DAT_142ee4400[];

void fl_system_Capabilities_pixelAspectRatioGet(const Binding_1422ab5e0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4400);
}
}   // namespace f4m_1422ab5e0

// @f4 0x1422ab600
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::playerTypeGet   as3_obj_system_capabilities.cpp:184
namespace f4m_1422ab610 {
struct RefObject_1422a5590;

struct RefCounted_1422ab610 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Inner_1422ab610 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Middle_1422ab610 {
    uint8_t unk00[0x80];
    Inner_1422ab610* unk80;
};

struct Outer_1422ab610 {
    uint8_t unk00[0x28];
    Middle_1422ab610* unk28;
};

RefCounted_1422ab610* GFx_ASStringManager_CreateConstStringNode(void* manager, const char* name, int a3, int a4);
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);

void fl_system_Capabilities_playerTypeGet(Outer_1422ab610* outer, RefCounted_1422ab610** slot)
{
    Middle_1422ab610* middle = outer->unk28;
    Inner_1422ab610* inner = middle->unk80;
    void* manager = *(void**)(inner->unk10 + 0x208);

    RefCounted_1422ab610* result = GFx_ASStringManager_CreateConstStringNode(manager, "StandAlone", 10, 0);
    result->refCount += 2;

    RefCounted_1422ab610* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)previous);

    *slot = result;

    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)result);
}
}   // namespace f4m_1422ab610

// @f4 0x1422ab670
// Scaleform::GFx::AS3::Classes::fl_system::System::resume   as3_obj_system_system.cpp:137
namespace f4m_1422ab680 {
struct Log_1422ab680
{
    virtual ~Log_1422ab680();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab680 { unsigned char unknown[0x20]; Log_1422ab680* log; };
struct Runtime_1422ab680 { unsigned char unknown[0x80]; Services_1422ab680* services; };
struct Binding_1422ab680 { unsigned char unknown[0x28]; Runtime_1422ab680* runtime; };
extern const char DAT_142ee51b0[];

void fl_system_System_resume(const Binding_1422ab680* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee51b0);
}
}   // namespace f4m_1422ab680

// @f4 0x1422ab6a0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::screenColorGet   as3_obj_system_capabilities.cpp:197
namespace f4m_1422ab6b0 {
struct Log_1422ab6b0
{
    virtual ~Log_1422ab6b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab6b0 { unsigned char unknown[0x20]; Log_1422ab6b0* log; };
struct Runtime_1422ab6b0 { unsigned char unknown[0x80]; Services_1422ab6b0* services; };
struct Binding_1422ab6b0 { unsigned char unknown[0x28]; Runtime_1422ab6b0* runtime; };
extern const char DAT_142ee4460[];

void fl_system_Capabilities_screenColorGet(const Binding_1422ab6b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4460);
}
}   // namespace f4m_1422ab6b0

// @f4 0x1422ab6d0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::screenDPIGet   as3_obj_system_capabilities.cpp:204
namespace f4m_1422ab6e0 {
struct Log_1422ab6e0
{
    virtual ~Log_1422ab6e0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab6e0 { unsigned char unknown[0x20]; Log_1422ab6e0* log; };
struct Runtime_1422ab6e0 { unsigned char unknown[0x80]; Services_1422ab6e0* services; };
struct Binding_1422ab6e0 { unsigned char unknown[0x28]; Runtime_1422ab6e0* runtime; };
extern const char DAT_142ee44b0[];

void fl_system_Capabilities_screenDPIGet(const Binding_1422ab6e0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee44b0);
}
}   // namespace f4m_1422ab6e0

// @f4 0x1422ab700
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::screenResolutionXGet   as3_obj_system_capabilities.cpp:211
namespace f4m_1422ab710 {
struct Log_1422ab710
{
    virtual ~Log_1422ab710();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab710 { unsigned char unknown[0x20]; Log_1422ab710* log; };
struct Runtime_1422ab710 { unsigned char unknown[0x80]; Services_1422ab710* services; };
struct Binding_1422ab710 { unsigned char unknown[0x28]; Runtime_1422ab710* runtime; };
extern const char DAT_142ee4500[];

void fl_system_Capabilities_screenResolutionXGet(const Binding_1422ab710* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4500);
}
}   // namespace f4m_1422ab710

// @f4 0x1422ab730
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::screenResolutionYGet   as3_obj_system_capabilities.cpp:218
namespace f4m_1422ab740 {
struct Log_1422ab740
{
    virtual ~Log_1422ab740();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab740 { unsigned char unknown[0x20]; Log_1422ab740* log; };
struct Runtime_1422ab740 { unsigned char unknown[0x80]; Services_1422ab740* services; };
struct Binding_1422ab740 { unsigned char unknown[0x28]; Runtime_1422ab740* runtime; };
extern const char DAT_142ee4550[];

void fl_system_Capabilities_screenResolutionYGet(const Binding_1422ab740* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4550);
}
}   // namespace f4m_1422ab740

// @f4 0x1422ab760
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::serverStringGet   as3_obj_system_capabilities.cpp:225
namespace f4m_1422ab770 {
struct Log_1422ab770
{
    virtual ~Log_1422ab770();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab770 { unsigned char unknown[0x20]; Log_1422ab770* log; };
struct Runtime_1422ab770 { unsigned char unknown[0x80]; Services_1422ab770* services; };
struct Binding_1422ab770 { unsigned char unknown[0x28]; Runtime_1422ab770* runtime; };
extern const char DAT_142ee45a0[];

void fl_system_Capabilities_serverStringGet(const Binding_1422ab770* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee45a0);
}
}   // namespace f4m_1422ab770

// @f4 0x1422ab790
// Scaleform::GFx::AS3::Classes::fl_system::System::setClipboard   as3_obj_system_system.cpp:144
namespace f4m_1422ab7a0 {
struct Log_1422ab7a0
{
    virtual ~Log_1422ab7a0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab7a0 { unsigned char unknown[0x20]; Log_1422ab7a0* log; };
struct Runtime_1422ab7a0 { unsigned char unknown[0x80]; Services_1422ab7a0* services; };
struct Binding_1422ab7a0 { unsigned char unknown[0x28]; Runtime_1422ab7a0* runtime; };
extern const char DAT_142ee51e8[];

void fl_system_System_setClipboard(const Binding_1422ab7a0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee51e8);
}
}   // namespace f4m_1422ab7a0

// @f4 0x1422ab7c0
// Scaleform::GFx::AS3::Classes::fl_system::IME::setCompositionString   as3_obj_system_ime.cpp:140
namespace f4m_1422ab7d0 {
struct Log_1422ab7d0
{
    virtual ~Log_1422ab7d0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1422ab7d0 { unsigned char unknown[0x20]; Log_1422ab7d0* log; };
struct Runtime_1422ab7d0 { unsigned char unknown[0x80]; Services_1422ab7d0* services; };
struct Binding_1422ab7d0 { unsigned char unknown[0x28]; Runtime_1422ab7d0* runtime; };
extern const char DAT_142ee4770[];

void fl_system_IME_setCompositionString(const Binding_1422ab7d0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142ee4770);
}
}   // namespace f4m_1422ab7d0

// @f4 0x1422ab7f0
// Scaleform::GFx::AS3::Classes::fl_system::System::totalMemoryGet   as3_obj_system_system.cpp:110
namespace f4m_1422ab800 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual int vf21(void*);
};

struct Object2
{
    int m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;

void fl_system_System_totalMemoryGet(void* apArg1, Object2* apArg2)
{
    apArg2->m0 = Scaleform_Memory_pGlobalHeap->vf21(apArg2);
}
}   // namespace f4m_1422ab800

// @f4 0x1422ab9a0
// Scaleform::GFx::AS3::Classes::fl_system::Capabilities::versionGet   as3_obj_system_capabilities.cpp:232
#pragma push_macro("F4_ASSTRING_DECL")
namespace f4m_1422ab9b0 {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char DAT_142ee45e8[];

void fl_system_Capabilities_versionGet(void*, Scaleform::GFx::ASString& result)
{
    result = DAT_142ee45e8;
}
}   // namespace f4m_1422ab9b0
#pragma pop_macro("F4_ASSTRING_DECL")

// @f4 0x142b22010
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b22020 {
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
}   // namespace f4m_142b22020

// @f4 0x142b22050
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationD   as3_obj_system_applicationdomain.cpp:164
namespace f4m_142b22060 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_ApplicationDomain_currentDomainGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_7)();

// stores a pointer to member
void init_Method()
{
    AS3_ThunkFunc0_Method_7 = &PmfOwner::fl_system_ApplicationDomain_currentDomainGet;
}
}   // namespace f4m_142b22060

// @f4 0x142b22080
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::Applicatio   as3_obj_system_applicationdomain.cpp:34
namespace f4m_142b22090 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_ApplicationDomain_parentDomainGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_8)();

// stores a pointer to member
void init_Method_2()
{
    AS3_ThunkFunc0_Method_8 = &PmfOwner::fl_system_ApplicationDomain_parentDomainGet;
}
}   // namespace f4m_142b22090

// @f4 0x142b220b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,1,bool>::Method''   as3_obj_system_capabilities.cpp:331
namespace f4m_142b220c0 {
struct CallbackBaseFirst142b220c0 { int firstBase; };
struct CallbackBaseSecond142b220c0 { int secondBase; };
class CallbackOwner142b220c0 : public CallbackBaseFirst142b220c0, public CallbackBaseSecond142b220c0 {
public:
    void fl_system_Capabilities_hasAccessibilityGet();
};
extern void (CallbackOwner142b220c0::*AS3_ThunkFunc0_Method_9)();

void init_Method_3()
{
    AS3_ThunkFunc0_Method_9 = &CallbackOwner142b220c0::fl_system_Capabilities_hasAccessibilityGet;
}
}   // namespace f4m_142b220c0

// @f4 0x142b220e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,2,bool>::Method''   as3_obj_system_capabilities.cpp:332
namespace f4m_142b220f0 {
struct CallbackBaseFirst142b220f0 { int firstBase; };
struct CallbackBaseSecond142b220f0 { int secondBase; };
class CallbackOwner142b220f0 : public CallbackBaseFirst142b220f0, public CallbackBaseSecond142b220f0 {
public:
    void fl_system_Capabilities_hasAudioGet();
};
extern void (CallbackOwner142b220f0::*AS3_ThunkFunc0_Method_10)();

void init_Method_4()
{
    AS3_ThunkFunc0_Method_10 = &CallbackOwner142b220f0::fl_system_Capabilities_hasAudioGet;
}
}   // namespace f4m_142b220f0

// @f4 0x142b22110
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,3,bool>::Method''   as3_obj_system_capabilities.cpp:333
namespace f4m_142b22120 {
struct CallbackBaseFirst142b22120 { int firstBase; };
struct CallbackBaseSecond142b22120 { int secondBase; };
class CallbackOwner142b22120 : public CallbackBaseFirst142b22120, public CallbackBaseSecond142b22120 {
public:
    void fl_system_Capabilities_hasAudioEncoderGet();
};
extern void (CallbackOwner142b22120::*AS3_ThunkFunc0_Method_11)();

void init_Method_5()
{
    AS3_ThunkFunc0_Method_11 = &CallbackOwner142b22120::fl_system_Capabilities_hasAudioEncoderGet;
}
}   // namespace f4m_142b22120

// @f4 0x142b22140
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,4,bool>::Method''   as3_obj_system_capabilities.cpp:334
namespace f4m_142b22150 {
void fl_system_Capabilities_hasEmbeddedVideoGet();

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    void (*invoke)();
    CallbackState state;
};

extern CallbackBinding AS3_ThunkFunc0_Method_12;

void init_Method_6()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = fl_system_Capabilities_hasEmbeddedVideoGet;
    AS3_ThunkFunc0_Method_12 = binding;
}
}   // namespace f4m_142b22150

// @f4 0x142b22170
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,5,bool>::Method''   as3_obj_system_capabilities.cpp:335
namespace f4m_142b22180 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_Capabilities_hasIMEGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_13)();

// stores a pointer to member
void init_Method_7()
{
    AS3_ThunkFunc0_Method_13 = &PmfOwner::fl_system_Capabilities_hasIMEGet;
}
}   // namespace f4m_142b22180

// @f4 0x142b221a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,6,bool>::Method''   as3_obj_system_capabilities.cpp:336
namespace f4m_142b221b0 {
struct CallbackBaseFirst142b221b0 { int firstBase; };
struct CallbackBaseSecond142b221b0 { int secondBase; };
class CallbackOwner142b221b0 : public CallbackBaseFirst142b221b0, public CallbackBaseSecond142b221b0 {
public:
    void fl_system_Capabilities_hasMP3Get();
};
extern void (CallbackOwner142b221b0::*AS3_ThunkFunc0_Method_14)();

void init_Method_8()
{
    AS3_ThunkFunc0_Method_14 = &CallbackOwner142b221b0::fl_system_Capabilities_hasMP3Get;
}
}   // namespace f4m_142b221b0

// @f4 0x142b221d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,7,bool>::Method''   as3_obj_system_capabilities.cpp:337
namespace f4m_142b221e0 {
struct StaticDispatchReceiver_142b221e0State {};
struct StaticDispatchReceiver_142b221e0Target {};
class StaticDispatchReceiver_142b221e0 : public StaticDispatchReceiver_142b221e0State, public StaticDispatchReceiver_142b221e0Target {
public:
    void fl_system_Capabilities_hasPrintingGet(void* event);
};

extern void (StaticDispatchReceiver_142b221e0::*AS3_ThunkFunc0_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_9() {
    AS3_ThunkFunc0_Method_15 = &StaticDispatchReceiver_142b221e0::fl_system_Capabilities_hasPrintingGet;
}
}   // namespace f4m_142b221e0

// @f4 0x142b22200
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,8,bool>::Method''   as3_obj_system_capabilities.cpp:338
namespace f4m_142b22210 {
struct CallbackBaseFirst142b22210 { int firstBase; };
struct CallbackBaseSecond142b22210 { int secondBase; };
class CallbackOwner142b22210 : public CallbackBaseFirst142b22210, public CallbackBaseSecond142b22210 {
public:
    void fl_system_Capabilities_hasScreenBroadcastGet();
};
extern void (CallbackOwner142b22210::*AS3_ThunkFunc0_Method_16)();

void init_Method_10()
{
    AS3_ThunkFunc0_Method_16 = &CallbackOwner142b22210::fl_system_Capabilities_hasScreenBroadcastGet;
}
}   // namespace f4m_142b22210

// @f4 0x142b22230
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,9,bool>::Method''   as3_obj_system_capabilities.cpp:339
namespace f4m_142b22240 {
struct CallbackBaseFirst142b22240 { int firstBase; };
struct CallbackBaseSecond142b22240 { int secondBase; };
class CallbackOwner142b22240 : public CallbackBaseFirst142b22240, public CallbackBaseSecond142b22240 {
public:
    void fl_system_Capabilities_hasScreenPlaybackGet();
};
extern void (CallbackOwner142b22240::*AS3_ThunkFunc0_Method_17)();

void init_Method_11()
{
    AS3_ThunkFunc0_Method_17 = &CallbackOwner142b22240::fl_system_Capabilities_hasScreenPlaybackGet;
}
}   // namespace f4m_142b22240

// @f4 0x142b22260
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,10,bool>::Method''   as3_obj_system_capabilities.cpp:340
namespace f4m_142b22270 {
struct CallbackBaseFirst142b22270 { int firstBase; };
struct CallbackBaseSecond142b22270 { int secondBase; };
class CallbackOwner142b22270 : public CallbackBaseFirst142b22270, public CallbackBaseSecond142b22270 {
public:
    void fl_system_Capabilities_hasStreamingAudioGet();
};
extern void (CallbackOwner142b22270::*AS3_ThunkFunc0_Method_18)();

void init_Method_12()
{
    AS3_ThunkFunc0_Method_18 = &CallbackOwner142b22270::fl_system_Capabilities_hasStreamingAudioGet;
}
}   // namespace f4m_142b22270

// @f4 0x142b22290
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,0,bool>::Method''   as3_obj_system_capabilities.cpp:330
namespace f4m_142b222a0 {
struct CallbackBaseFirst142b222a0 { int firstBase; };
struct CallbackBaseSecond142b222a0 { int secondBase; };
class CallbackOwner142b222a0 : public CallbackBaseFirst142b222a0, public CallbackBaseSecond142b222a0 {
public:
    void fl_system_Capabilities_avHardwareDisableGet();
};
extern void (CallbackOwner142b222a0::*AS3_ThunkFunc0_Method_19)();

void init_Method_13()
{
    AS3_ThunkFunc0_Method_19 = &CallbackOwner142b222a0::fl_system_Capabilities_avHardwareDisableGet;
}
}   // namespace f4m_142b222a0

// @f4 0x142b222c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,16,bool>::Method''   as3_obj_system_capabilities.cpp:346
namespace f4m_142b222d0 {
struct CallbackBaseFirst142b222d0 { int firstBase; };
struct CallbackBaseSecond142b222d0 { int secondBase; };
class CallbackOwner142b222d0 : public CallbackBaseFirst142b222d0, public CallbackBaseSecond142b222d0 {
public:
    void fl_system_Capabilities_localFileReadDisableGet();
};
extern void (CallbackOwner142b222d0::*AS3_ThunkFunc0_Method_20)();

void init_Method_14()
{
    AS3_ThunkFunc0_Method_20 = &CallbackOwner142b222d0::fl_system_Capabilities_localFileReadDisableGet;
}
}   // namespace f4m_142b222d0

// @f4 0x142b222f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,17,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:347
namespace f4m_142b22300 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* fl_system_Capabilities_manufacturerGet();

extern HavokCreateEntry AS3_ThunkFunc0_Method_21;

// src: reasoned name (static initializer storing a create function and cleared flags)
void init_Method_15()
{
    HavokCreateEntry entry = {fl_system_Capabilities_manufacturerGet, HavokCreateFlags()};
    AS3_ThunkFunc0_Method_21 = entry;
}
}   // namespace f4m_142b22300

// @f4 0x142b22320
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,18,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:348
namespace f4m_142b22330 {
struct CallbackBaseFirst142b22330 { int firstBase; };
struct CallbackBaseSecond142b22330 { int secondBase; };
class CallbackOwner142b22330 : public CallbackBaseFirst142b22330, public CallbackBaseSecond142b22330 {
public:
    void fl_system_Capabilities_osGet();
};
extern void (CallbackOwner142b22330::*AS3_ThunkFunc0_Method_22)();

void init_Method_16()
{
    AS3_ThunkFunc0_Method_22 = &CallbackOwner142b22330::fl_system_Capabilities_osGet;
}
}   // namespace f4m_142b22330

// @f4 0x142b22350
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,19,double>::Method''   as3_obj_system_capabilities.cpp:349
namespace f4m_142b22360 {
struct CallbackBaseFirst142b22360 { int firstBase; };
struct CallbackBaseSecond142b22360 { int secondBase; };
class CallbackOwner142b22360 : public CallbackBaseFirst142b22360, public CallbackBaseSecond142b22360 {
public:
    void fl_system_Capabilities_pixelAspectRatioGet();
};
extern void (CallbackOwner142b22360::*AS3_ThunkFunc0_Method_23)();

void init_Method_17()
{
    AS3_ThunkFunc0_Method_23 = &CallbackOwner142b22360::fl_system_Capabilities_pixelAspectRatioGet;
}
}   // namespace f4m_142b22360

// @f4 0x142b22380
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,20,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:350
namespace f4m_142b22390 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_Capabilities_playerTypeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_24)();

// stores a pointer to member
void init_Method_18()
{
    AS3_ThunkFunc0_Method_24 = &PmfOwner::fl_system_Capabilities_playerTypeGet;
}
}   // namespace f4m_142b22390

// @f4 0x142b223b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,21,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:351
namespace f4m_142b223c0 {
struct CallbackBaseFirst142b223c0 { int firstBase; };
struct CallbackBaseSecond142b223c0 { int secondBase; };
class CallbackOwner142b223c0 : public CallbackBaseFirst142b223c0, public CallbackBaseSecond142b223c0 {
public:
    void fl_system_Capabilities_screenColorGet();
};
extern void (CallbackOwner142b223c0::*AS3_ThunkFunc0_Method_25)();

void init_Method_19()
{
    AS3_ThunkFunc0_Method_25 = &CallbackOwner142b223c0::fl_system_Capabilities_screenColorGet;
}
}   // namespace f4m_142b223c0

// @f4 0x142b223e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,22,double>::Method''   as3_obj_system_capabilities.cpp:352
namespace f4m_142b223f0 {
struct CallbackBaseFirst142b223f0 { int firstBase; };
struct CallbackBaseSecond142b223f0 { int secondBase; };
class CallbackOwner142b223f0 : public CallbackBaseFirst142b223f0, public CallbackBaseSecond142b223f0 {
public:
    void fl_system_Capabilities_screenDPIGet();
};
extern void (CallbackOwner142b223f0::*AS3_ThunkFunc0_Method_26)();

void init_Method_20()
{
    AS3_ThunkFunc0_Method_26 = &CallbackOwner142b223f0::fl_system_Capabilities_screenDPIGet;
}
}   // namespace f4m_142b223f0

// @f4 0x142b22410
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,23,double>::Method''   as3_obj_system_capabilities.cpp:353
namespace f4m_142b22420 {
struct CallbackBaseFirst142b22420 { int firstBase; };
struct CallbackBaseSecond142b22420 { int secondBase; };
class CallbackOwner142b22420 : public CallbackBaseFirst142b22420, public CallbackBaseSecond142b22420 {
public:
    void fl_system_Capabilities_screenResolutionXGet();
};
extern void (CallbackOwner142b22420::*AS3_ThunkFunc0_Method_27)();

void init_Method_21()
{
    AS3_ThunkFunc0_Method_27 = &CallbackOwner142b22420::fl_system_Capabilities_screenResolutionXGet;
}
}   // namespace f4m_142b22420

// @f4 0x142b22440
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,24,double>::Method''   as3_obj_system_capabilities.cpp:354
namespace f4m_142b22450 {
struct CallbackBaseFirst142b22450 { int firstBase; };
struct CallbackBaseSecond142b22450 { int secondBase; };
class CallbackOwner142b22450 : public CallbackBaseFirst142b22450, public CallbackBaseSecond142b22450 {
public:
    void fl_system_Capabilities_screenResolutionYGet();
};
extern void (CallbackOwner142b22450::*AS3_ThunkFunc0_Method_28)();

void init_Method_22()
{
    AS3_ThunkFunc0_Method_28 = &CallbackOwner142b22450::fl_system_Capabilities_screenResolutionYGet;
}
}   // namespace f4m_142b22450

// @f4 0x142b22470
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,25,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:355
namespace f4m_142b22480 {
struct CallbackBaseFirst142b22480 { int firstBase; };
struct CallbackBaseSecond142b22480 { int secondBase; };
class CallbackOwner142b22480 : public CallbackBaseFirst142b22480, public CallbackBaseSecond142b22480 {
public:
    void fl_system_Capabilities_serverStringGet();
};
extern void (CallbackOwner142b22480::*AS3_ThunkFunc0_Method_29)();

void init_Method_23()
{
    AS3_ThunkFunc0_Method_29 = &CallbackOwner142b22480::fl_system_Capabilities_serverStringGet;
}
}   // namespace f4m_142b22480

// @f4 0x142b224a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,26,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:356
namespace f4m_142b224b0 {
struct CallbackBaseFirst142b224b0 { int firstBase; };
struct CallbackBaseSecond142b224b0 { int secondBase; };
class CallbackOwner142b224b0 : public CallbackBaseFirst142b224b0, public CallbackBaseSecond142b224b0 {
public:
    void fl_system_Capabilities_versionGet();
};
extern void (CallbackOwner142b224b0::*AS3_ThunkFunc0_Method_30)();

void init_Method_24()
{
    AS3_ThunkFunc0_Method_30 = &CallbackOwner142b224b0::fl_system_Capabilities_versionGet;
}
}   // namespace f4m_142b224b0

// @f4 0x142b224d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,11,bool>::Method''   as3_obj_system_capabilities.cpp:341
namespace f4m_142b224e0 {
struct CallbackBaseFirst142b224e0 { int firstBase; };
struct CallbackBaseSecond142b224e0 { int secondBase; };
class CallbackOwner142b224e0 : public CallbackBaseFirst142b224e0, public CallbackBaseSecond142b224e0 {
public:
    void fl_system_Capabilities_hasStreamingVideoGet();
};
extern void (CallbackOwner142b224e0::*AS3_ThunkFunc0_Method_31)();

void init_Method_25()
{
    AS3_ThunkFunc0_Method_31 = &CallbackOwner142b224e0::fl_system_Capabilities_hasStreamingVideoGet;
}
}   // namespace f4m_142b224e0

// @f4 0x142b22500
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,12,bool>::Method''   as3_obj_system_capabilities.cpp:342
namespace f4m_142b22510 {
struct CallbackBaseFirst142b22510 { int firstBase; };
struct CallbackBaseSecond142b22510 { int secondBase; };
class CallbackOwner142b22510 : public CallbackBaseFirst142b22510, public CallbackBaseSecond142b22510 {
public:
    void fl_system_Capabilities_hasTLSGet();
};
extern void (CallbackOwner142b22510::*AS3_ThunkFunc0_Method_32)();

void init_Method_26()
{
    AS3_ThunkFunc0_Method_32 = &CallbackOwner142b22510::fl_system_Capabilities_hasTLSGet;
}
}   // namespace f4m_142b22510

// @f4 0x142b22530
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,13,bool>::Method''   as3_obj_system_capabilities.cpp:343
namespace f4m_142b22540 {
struct CallbackBaseFirst142b22540 { int firstBase; };
struct CallbackBaseSecond142b22540 { int secondBase; };
class CallbackOwner142b22540 : public CallbackBaseFirst142b22540, public CallbackBaseSecond142b22540 {
public:
    void fl_system_Capabilities_hasVideoEncoderGet();
};
extern void (CallbackOwner142b22540::*AS3_ThunkFunc0_Method_33)();

void init_Method_27()
{
    AS3_ThunkFunc0_Method_33 = &CallbackOwner142b22540::fl_system_Capabilities_hasVideoEncoderGet;
}
}   // namespace f4m_142b22540

// @f4 0x142b22560
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,14,bool>::Method''   as3_obj_system_capabilities.cpp:344
namespace f4m_142b22570 {
struct CallbackBaseFirst142b22570 { int firstBase; };
struct CallbackBaseSecond142b22570 { int secondBase; };
class CallbackOwner142b22570 : public CallbackBaseFirst142b22570, public CallbackBaseSecond142b22570 {
public:
    void fl_system_Capabilities_isDebuggerGet();
};
extern void (CallbackOwner142b22570::*AS3_ThunkFunc0_Method_34)();

void init_Method_28()
{
    AS3_ThunkFunc0_Method_34 = &CallbackOwner142b22570::fl_system_Capabilities_isDebuggerGet;
}
}   // namespace f4m_142b22570

// @f4 0x142b22590
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::Capabilities,15,Scaleform::GFx::ASString>::Method''   as3_obj_system_capabilities.cpp:345
namespace f4m_142b225a0 {
struct CallbackBaseFirst142b225a0 { int firstBase; };
struct CallbackBaseSecond142b225a0 { int secondBase; };
class CallbackOwner142b225a0 : public CallbackBaseFirst142b225a0, public CallbackBaseSecond142b225a0 {
public:
    void fl_system_Capabilities_languageGet();
};
extern void (CallbackOwner142b225a0::*AS3_ThunkFunc0_Method_35)();

void init_Method_29()
{
    AS3_ThunkFunc0_Method_35 = &CallbackOwner142b225a0::fl_system_Capabilities_languageGet;
}
}   // namespace f4m_142b225a0

// @f4 0x142b225c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,1,Scaleform::GFx::ASString>::Method''   as3_obj_system_ime.cpp:159
namespace f4m_142b225d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_IME_conversionModeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_36)();

// stores a pointer to member
void init_Method_30()
{
    AS3_ThunkFunc0_Method_36 = &PmfOwner::fl_system_IME_conversionModeGet;
}
}   // namespace f4m_142b225d0

// @f4 0x142b225f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,2,bool>::Method''   as3_obj_system_ime.cpp:160
namespace f4m_142b22600 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_IME_enabledGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method)();

// stores a pointer to member
void init_Method_31()
{
    AS3_ThunkFunc0_Method = &PmfOwner::fl_system_IME_enabledGet;
}
}   // namespace f4m_142b22600

// @f4 0x142b22620
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,4,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_system_ime.cpp:162
namespace f4m_142b22630 {
struct CallbackBaseFirst142b22630 { int firstBase; };
struct CallbackBaseSecond142b22630 { int secondBase; };
class CallbackOwner142b22630 : public CallbackBaseFirst142b22630, public CallbackBaseSecond142b22630 {
public:
    void fl_system_IME_doConversion();
};
extern void (CallbackOwner142b22630::*AS3_ThunkFunc0_Method_2)();

void init_Method_32()
{
    AS3_ThunkFunc0_Method_2 = &CallbackOwner142b22630::fl_system_IME_doConversion;
}
}   // namespace f4m_142b22630

// @f4 0x142b22650
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>   as3_obj_system_securitydomain.cpp:91
namespace f4m_142b22660 {
struct CallbackBaseFirst142b22660 { int firstBase; };
struct CallbackBaseSecond142b22660 { int secondBase; };
class CallbackOwner142b22660 : public CallbackBaseFirst142b22660, public CallbackBaseSecond142b22660 {
public:
    void fl_system_SecurityDomain_currentDomainGet();
};
extern void (CallbackOwner142b22660::*AS3_ThunkFunc0_Method_37)();

void init_Method_33()
{
    AS3_ThunkFunc0_Method_37 = &CallbackOwner142b22660::fl_system_SecurityDomain_currentDomainGet;
}
}   // namespace f4m_142b22660

// @f4 0x142b22680
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,1,unsigned long>::Method''   as3_obj_system_system.cpp:164
namespace f4m_142b22690 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_System_totalMemoryGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_38)();

// stores a pointer to member
void init_Method_34()
{
    AS3_ThunkFunc0_Method_38 = &PmfOwner::fl_system_System_totalMemoryGet;
}
}   // namespace f4m_142b22690

// @f4 0x142b226b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,3,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_system_system.cpp:166
namespace f4m_142b226c0 {
struct CallbackBaseFirst142b226c0 { int firstBase; };
struct CallbackBaseSecond142b226c0 { int secondBase; };
class CallbackOwner142b226c0 : public CallbackBaseFirst142b226c0, public CallbackBaseSecond142b226c0 {
public:
    void fl_system_System_gc();
};
extern void (CallbackOwner142b226c0::*AS3_ThunkFunc0_Method_4)();

void init_Method_35()
{
    AS3_ThunkFunc0_Method_4 = &CallbackOwner142b226c0::fl_system_System_gc;
}
}   // namespace f4m_142b226c0

// @f4 0x142b226e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,4,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_system_system.cpp:167
namespace f4m_142b226f0 {
struct CallbackBaseFirst142b226f0 { int firstBase; };
struct CallbackBaseSecond142b226f0 { int secondBase; };
class CallbackOwner142b226f0 : public CallbackBaseFirst142b226f0, public CallbackBaseSecond142b226f0 {
public:
    void fl_system_System_pause();
};
extern void (CallbackOwner142b226f0::*AS3_ThunkFunc0_Method_5)();

void init_Method_36()
{
    AS3_ThunkFunc0_Method_5 = &CallbackOwner142b226f0::fl_system_System_pause;
}
}   // namespace f4m_142b226f0

// @f4 0x142b22710
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,5,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_system_system.cpp:168
namespace f4m_142b22720 {
struct CallbackBaseFirst142b22720 { int firstBase; };
struct CallbackBaseSecond142b22720 { int secondBase; };
class CallbackOwner142b22720 : public CallbackBaseFirst142b22720, public CallbackBaseSecond142b22720 {
public:
    void fl_system_System_resume();
};
extern void (CallbackOwner142b22720::*AS3_ThunkFunc0_Method_6)();

void init_Method_37()
{
    AS3_ThunkFunc0_Method_6 = &CallbackOwner142b22720::fl_system_System_resume;
}
}   // namespace f4m_142b22720

// @f4 0x142b22740
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::System,0,Scaleform::GFx::AS3::Value>::Method''   as3_obj_system_system.cpp:163
namespace f4m_142b22750 {
struct CallbackBaseFirst142b22750 { int firstBase; };
struct CallbackBaseSecond142b22750 { int secondBase; };
class CallbackOwner142b22750 : public CallbackBaseFirst142b22750, public CallbackBaseSecond142b22750 {
public:
    void fl_system_System_imeGet();
};
extern void (CallbackOwner142b22750::*AS3_ThunkFunc0_Method_3)();

void init_Method_38()
{
    AS3_ThunkFunc0_Method_3 = &CallbackOwner142b22750::fl_system_System_imeGet;
}
}   // namespace f4m_142b22750

// @f4 0x142b22770
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain,1,Scaleform::GFx::AS3::Value,Scaleform::GFx::ASString const &>::Method''   as3_obj_system_applicationdomain.cpp:35
namespace f4m_142b22780 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_ApplicationDomain_getDefinition();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_3)();

// stores a pointer to member
void init_Method_39()
{
    AS3_ThunkFunc1_Method_3 = &PmfOwner::fl_system_ApplicationDomain_getDefinition;
}
}   // namespace f4m_142b22780

// @f4 0x142b227a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain,2,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_system_applicationdomain.cpp:36
namespace f4m_142b227b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_ApplicationDomain_hasDefinition();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_4)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc1_Method_4 = &PmfOwner::fl_system_ApplicationDomain_hasDefinition;
}
}   // namespace f4m_142b227b0

// @f4 0x142b227d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::IME,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_system_ime.cpp:161
namespace f4m_142b227e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_IME_enabledSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method)();

// stores a pointer to member
void init_Method_41()
{
    AS3_ThunkFunc1_Method = &PmfOwner::fl_system_IME_enabledSet;
}
}   // namespace f4m_142b227e0

// @f4 0x142b22800
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::IME,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_system_ime.cpp:163
namespace f4m_142b22810 {
struct CallbackBaseFirst142b22810 { int firstBase; };
struct CallbackBaseSecond142b22810 { int secondBase; };
class CallbackOwner142b22810 : public CallbackBaseFirst142b22810, public CallbackBaseSecond142b22810 {
public:
    void fl_system_IME_setCompositionString();
};
extern void (CallbackOwner142b22810::*AS3_ThunkFunc1_Method_5)();

void init_Method_42()
{
    AS3_ThunkFunc1_Method_5 = &CallbackOwner142b22810::fl_system_IME_setCompositionString;
}
}   // namespace f4m_142b22810

// @f4 0x142b22830
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::IME,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_system_ime.cpp:158
namespace f4m_142b22840 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_system_IME_conversionModeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_6)();

// stores a pointer to member
void init_Method_43()
{
    AS3_ThunkFunc1_Method_6 = &PmfOwner::fl_system_IME_conversionModeSet;
}
}   // namespace f4m_142b22840

// @f4 0x142b22860
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::System,2,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_system_system.cpp:165
namespace f4m_142b22870 {
struct CallbackBaseFirst142b22870 { int firstBase; };
struct CallbackBaseSecond142b22870 { int secondBase; };
class CallbackOwner142b22870 : public CallbackBaseFirst142b22870, public CallbackBaseSecond142b22870 {
public:
    void fl_system_System_exit();
};
extern void (CallbackOwner142b22870::*AS3_ThunkFunc1_Method_2)();

void init_Method_44()
{
    AS3_ThunkFunc1_Method_2 = &CallbackOwner142b22870::fl_system_System_exit;
}
}   // namespace f4m_142b22870

// @f4 0x142b22890
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_system::System,6,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_system_system.cpp:169
namespace f4m_142b228a0 {
struct CallbackBaseFirst142b228a0 { int firstBase; };
struct CallbackBaseSecond142b228a0 { int secondBase; };
class CallbackOwner142b228a0 : public CallbackBaseFirst142b228a0, public CallbackBaseSecond142b228a0 {
public:
    void fl_system_System_setClipboard();
};
extern void (CallbackOwner142b228a0::*AS3_ThunkFunc1_Method_7)();

void init_Method_45()
{
    AS3_ThunkFunc1_Method_7 = &CallbackOwner142b228a0::fl_system_System_setClipboard;
}
}   // namespace f4m_142b228a0
