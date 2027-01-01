#include "f4_common.h"
#include <new>
#include <string.h>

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
