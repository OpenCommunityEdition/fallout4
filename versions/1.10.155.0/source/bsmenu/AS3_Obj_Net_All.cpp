#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1421ba940
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,30,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421ba950 {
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
extern int32_t DAT_14657e850;
extern void (*AS3_ThunkFunc1_Method)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method(target + DAT_14657e850, context, flag);
}
}   // namespace f4m_1421ba950

// @f4 0x1421bab50
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,31,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1421bab60 {
// src: PC_PDB_2019 0x1421bab60
// Scaleform AS3 thunk for Socket method 31 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bab60)(Value& result, long a0);
extern SocketMethod1421bab60 AS3_ThunkFunc1_Method_2;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 31, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_2)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bab60

// @f4 0x1421baca0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::MakeClassTraits   as3_obj_net_responder.cpp:44
namespace f4m_1421bacb0 {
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
extern const ClassInfo AS3_fl_net_ResponderCI;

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
extern const void* const DAT_142ec7df0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class Responder : public Traits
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

namespace fl_net
{
class Responder;
}
}

namespace ClassTraits
{
namespace fl_net
{
class Responder : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Responder(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec7df0;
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
namespace fl_net
{
// src: PC_PDB_2019 0x1421bacb0
Pickable<Traits> Responder::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Responder), 0)) Responder(vm, AS3_fl_net_ResponderCI));
    InstanceTraits::fl_net::Responder* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::Responder), 0)) InstanceTraits::fl_net::Responder;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_net_ResponderCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bacb0

// @f4 0x1421baf30
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::Socket,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsigned long,unsigned long>::   as3_marshalling.h:2671
namespace f4m_1421baf40 {
struct CheckResult
{
    uint8_t ok;
    CheckResult(bool v) : ok(v ? 1 : 0) {}
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult AS3_Value_Convert2UInt32(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char AS3_fl_utils_ByteArrayTI[];
extern int DAT_14657e870;
extern void (*AS3_ThunkFunc3_Method)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
void AS3_Impl_CoerceInternal(VM*, void*, Value*, const Value*);

void AS3_ThunkFunc3_Func(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        AS3_Impl_CoerceInternal(vm, AS3_fl_utils_ByteArrayTI, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                AS3_Value_ReleaseWeakRef(&v);
            }
            else
            {
                AS3_Value_ReleaseInternal(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].AS3_Value_Convert2UInt32(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].AS3_Value_Convert2UInt32(args.arg2);
    }
    if (vm->exception == 0)
    {
        AS3_ThunkFunc3_Method((uint8_t*)target + (int64_t)DAT_14657e870, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace f4m_1421baf40

// @f4 0x1421bb140
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,33,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1421bb150 {
// src: PC_PDB_2019 0x1421bb150
// Scaleform AS3 thunk for Socket method 33 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb150)(Value& result, double a0);
extern SocketMethod1421bb150 AS3_ThunkFunc1_Method_3;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 33, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_3)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb150

// @f4 0x1421bb570
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,34,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1421bb580 {
// src: PC_PDB_2019 0x1421bb580
// Scaleform AS3 thunk for Socket method 34 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb580)(Value& result, double a0);
extern SocketMethod1421bb580 AS3_ThunkFunc1_Method_4;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 34, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_4)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb580

// @f4 0x1421bb600
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,1,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421bb610 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e920;
extern void (*AS3_ThunkFunc0_Method)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method(DAT_14657e920 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bb610

// @f4 0x1421bb690
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,35,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1421bb6a0 {
// src: PC_PDB_2019 0x1421bb6a0
// Scaleform AS3 thunk for Socket method 35 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb6a0)(Value& result, long a0);
extern SocketMethod1421bb6a0 AS3_ThunkFunc1_Method_5;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 35, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_5)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb6a0

// @f4 0x1421bb7b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,21,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421bb7c0 {
// Scaleform GFx AS3 thunk types (only the fields this function touches). // src: PDB 1.10.155

union VU1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

struct VSUnion {
    VU1 _1;
    void* _2;
};

union VU {
    VSUnion VS;
};

struct Value {
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

struct VM {
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Value::Convert2Boolean -- returns bool in al (8-bit return) // src: PDB 1.10.155
unsigned char AS3_Value_Convert2Boolean(const Value* value);

extern "C" void (*AS3_ThunkFunc1_Method_6)(void* self, Value* result, unsigned char flag);
extern "C" int DAT_14657ea90;

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,21,Scaleform::GFx::AS3::Value const ,bool>::Func  // src: PC_PDB_2019 0x1421bb7c0
void AS3_ThunkFunc1_Func_2(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* instancePtr = obj->value.VS._1.VStr;
    unsigned char converted = 0;

    if (argc > 0) {
        converted = AS3_Value_Convert2Boolean(argv);
    }

    if (!vm->HandleException) {
        void* method = (char*)instancePtr + DAT_14657ea90;
        AS3_ThunkFunc1_Method_6(method, result, converted);
    }
}
}   // namespace f4m_1421bb7c0

// @f4 0x1421bb810
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,36,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_1421bb820 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 for the type and ReleaseNode, reasoned names for the node fields.
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
};

// src: PC_PDB_2019 for the type, reasoned name for the node pointer.
class ASString
{
public:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 for the type, reasoned names for the string manager layout.
class ASStringManager
{
public:
    virtual ~ASStringManager();

    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    void* pFreeTextBuffers;
    void* pStringNodePages;
    void* pTextBufferPages;
    void* pStringTable;
    size_t StringCount;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
struct ThunkInfo;
class FlashUI;
class XMLSupport;
class Value;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

// src: PC_PDB_2019 for the type, reasoned names for its built-in string cache.
class StringManager
{
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};

// src: PC_PDB_2019 for the types, reasoned names for the storage fields.
class ValueStack
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
};

class ValueRegisterFile
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
    size_t Size;
};

// src: PC_PDB_2019 for the VM fields.
class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    struct
    {
        Value* Data;
        size_t Size;
        size_t Capacity;
        MemoryHeap* Heap;
    } ScopeStack;
    bool HandleException;
};

// src: PC_PDB_2019 for Value layout, reasoned names for the object payload.
class Value
{
public:
    unsigned long Flags;
    union Extra
    {
        void* pTraits;
        size_t Index;
    } Bonus;
    union VU
    {
        Instances::fl_net::Socket* pObject;
        struct
        {
            void* pFunction;
            void* pReceiver;
        } Closure;
    } value;
};

// src: PC_PDB_2019 for the templates, reasoned names for the stored arguments.
template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 first, A2 second)
    {
        Arg2 = second;
        const bool releaseFirst = --first.pNode->RefCount == 0;
        Arg1 = first;
        if (releaseFirst)
            first.pNode->ReleaseNode();
        second.pNode->Release();
    }

    ASString Arg1;
    ASString Arg2;
};

template <class R, class A1, class A2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
              const DefArgs2<A1, A2>& defaults);

    VM& Vm;
    Value& Result;
    ASString Arg1;
    ASString Arg2;
};

template <class C, int Method, class R, class A1, class A2>
class ThunkFunc2
{
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv);
};

typedef void (Instances::fl_net::Socket::*SocketMethod)(const Value&, const ASString&, const ASString&);
extern "C" SocketMethod AS3_ThunkFunc2_Method;

// src: PC_PDB_2019 0x1421bb820
template <>
void ThunkFunc2<Instances::fl_net::Socket, 36, const Value, const ASString&, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* socket = obj.value.pObject;
    const StringManager& strings = vm.GetStringManager();

    // Q14: Track the default references separately through argument conversion.
    ASString first;
    const ASString second = {&strings.pStringManager->EmptyStringNode};
    second.pNode->AddRef();
    first.pNode = &strings.pStringManager->EmptyStringNode;
    first.pNode->RefCount += 2;
    second.pNode->AddRef();

    UnboxArgV2<const Value, const ASString&, const ASString&> args(
        vm, result, argc, argv, DefArgs2<const ASString&, const ASString&>(first, second));
    if (!vm.IsException())
        (socket->*AS3_ThunkFunc2_Method)(args.Result, args.Arg1, args.Arg2);

    args.Arg2.pNode->Release();
    args.Arg1.pNode->Release();
    second.pNode->Release();
    first.pNode->Release();
}
}
}
}
}   // namespace f4m_1421bb820

// @f4 0x1421bbdd0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,38,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1421bbde0 {
// src: PC_PDB_2019 0x1421bbde0
// Scaleform AS3 thunk for Socket method 38 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bbde0)(Value& result, long a0);
extern SocketMethod1421bbde0 AS3_ThunkFunc1_Method_7;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 38, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_7)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbde0

// @f4 0x1421bbef0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,39,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bbf00 {
// src: PC_PDB_2019 0x1421bbf00
// Scaleform AS3 thunk for Socket method 39 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bbf00)(Value& result, unsigned long a0);
extern SocketMethod1421bbf00 AS3_ThunkFunc1_Method_8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 39, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbf00

// @f4 0x1421bbf60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bbf70 {
// src: PC_PDB_2019 0x1421bbf70
// Scaleform AS3 thunk for SharedObject method 3 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bbf70)(Value& result, unsigned long a0);
extern SharedObjectMethod1421bbf70 AS3_ThunkFunc1_Method_9;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_9)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbf70

// @f4 0x1421bc290
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,4,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1421bc2a0 {
// src: PC_PDB_2019 0x1421bc2a0
// Scaleform AS3 thunk for SharedObject method 4 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bc2a0)(Value& result, double a0);
extern SharedObjectMethod1421bc2a0 AS3_ThunkFunc1_Method_10;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 4, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_10)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc2a0

// @f4 0x1421bc320
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bc330 {
// src: PC_PDB_2019 0x1421bc330 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e670;
extern void (*AS3_ThunkFunc0_Method_2)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_2(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_2(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_2(static_cast<char *>(self.value.Object) + DAT_14657e670, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc330

// @f4 0x1421bc490
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,5,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bc4a0 {
// src: PC_PDB_2019 0x1421bc4a0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e5b0;
extern void (*AS3_ThunkFunc0_Method_3)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_3(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_3(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_3(static_cast<char *>(self.value.Object) + DAT_14657e5b0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc4a0

// @f4 0x1421bc500
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,1,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bc510 {
// src: PC_PDB_2019 0x1421bc510 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e680;
extern void (*AS3_ThunkFunc0_Method_4)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_4(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_4(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_4(static_cast<char *>(self.value.Object) + DAT_14657e680, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc510

// @f4 0x1421bc5e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bc5f0 {
// src: PC_PDB_2019 0x1421bc5f0
// Scaleform AS3 thunk for SharedObject method 6 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bc5f0)(Value& result, unsigned long a0);
extern SharedObjectMethod1421bc5f0 AS3_ThunkFunc1_Method_11;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_11)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc5f0

// @f4 0x1421bc6c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,7,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bc6d0 {
// src: PC_PDB_2019 0x1421bc6d0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e5d0;
extern void (*AS3_ThunkFunc0_Method_5)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_5(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_5(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_5(static_cast<char *>(self.value.Object) + DAT_14657e5d0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc6d0

// @f4 0x1421bc7e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,8,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421bc7f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e5e0;
extern void (*AS3_ThunkFunc0_Method_6)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_6(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_6(DAT_14657e5e0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bc7f0

// @f4 0x1421bc900
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,9,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421bc910 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e5f0;
extern void (*AS3_ThunkFunc0_Method_7)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_7(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_7(DAT_14657e5f0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bc910

// @f4 0x1421bcad0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,6,long>::Func   as3_marshalling.h:2626
namespace f4m_1421bcae0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*AS3_ThunkFunc0_Method_8)(long&);

// src: PC_PDB_2019 0x1421bcae0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 6, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*AS3_ThunkFunc0_Method_8)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bcae0

// @f4 0x1421bcc30
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::MakeClassTraits   as3_obj_net_urlloaderdataformat.cpp:66
namespace f4m_1421bcc40 {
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
extern const ClassInfo AS3_fl_net_URLLoaderDataFormatCI;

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
extern const void* const DAT_142ec8ce0[];
extern const void* const DAT_142ec8d40[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLLoaderDataFormat : public Traits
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

namespace fl_net
{
class URLLoaderDataFormat;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLLoaderDataFormat : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLLoaderDataFormat(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec8ce0;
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
class URLLoaderDataFormatClass : public Class
{
public:
    __declspec(nothrow) explicit URLLoaderDataFormatClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec8d40;
        binary = "binary";
        text = "text";
        variables = "variables";
    }

private:
    const char* binary;
    const char* text;
    const char* variables;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bcc40
Pickable<Traits> URLLoaderDataFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLLoaderDataFormat), 0)) URLLoaderDataFormat(vm, AS3_fl_net_URLLoaderDataFormatCI));
    InstanceTraits::fl_net::URLLoaderDataFormat* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLLoaderDataFormat), 0))
            InstanceTraits::fl_net::URLLoaderDataFormat;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_net_URLLoaderDataFormatCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLLoaderDataFormatClass), 0)) URLLoaderDataFormatClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bcc40

// @f4 0x1421bce90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,7,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bcea0 {
// src: PC_PDB_2019 0x1421bcea0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e6e0;
extern void (*AS3_ThunkFunc0_Method_9)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_8(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_8(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_9(static_cast<char *>(self.value.Object) + DAT_14657e6e0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bcea0

// @f4 0x1421bd020
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,8,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bd030 {
// src: PC_PDB_2019 0x1421bd030
// Scaleform AS3 thunk for Socket method 8 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bd030)(Value& result, unsigned long a0);
extern SocketMethod1421bd030 AS3_ThunkFunc1_Method_12;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_12)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd030

// @f4 0x1421bd090
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1421bd0a0 {
extern "C" int32_t DAT_14657e620;
extern "C" void (*AS3_ThunkFunc2_Method_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_2(DAT_14657e620 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421bd0a0

// @f4 0x1421bd190
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,4,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bd1a0 {
// src: PC_PDB_2019 0x1421bd1a0
// Scaleform AS3 thunk for NetConnection method 4 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bd1a0)(Value& result, unsigned long a0);
extern NetConnectionMethod1421bd1a0 AS3_ThunkFunc1_Method_13;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_13)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd1a0

// @f4 0x1421bd370
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::MakeClassTraits   as3_obj_net_sharedobjectflushstatus.cpp:64
namespace f4m_1421bd380 {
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
extern const ClassInfo AS3_fl_net_SharedObjectFlushStatusCI;
extern const void* const DAT_142ec80f0[];
extern const void* const DAT_142ec8150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142ec80f0;
    }
    static Pickable<SharedObjectFlushStatus> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_net {
class SharedObjectFlushStatus;
}}

namespace Classes { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* FLUSHED;
    const char* PENDING;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(ClassTraits::fl_net::SharedObjectFlushStatus& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142ec8150;
        FLUSHED = "flushed";
        PENDING = "pending";
    }
};
}}

}}}

// src: PC_PDB_2019 0x1421bd380
Pickable<ClassTraits::fl_net::SharedObjectFlushStatus> ClassTraits::fl_net::SharedObjectFlushStatus::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SharedObjectFlushStatus> ctr(new (mh) SharedObjectFlushStatus(vm, AS3_fl_net_SharedObjectFlushStatusCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_net::SharedObjectFlushStatus> itr(static_cast<InstanceTraits::fl_net::SharedObjectFlushStatus*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_net_SharedObjectFlushStatusCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_net::SharedObjectFlushStatus> cl(new (mh) Classes::fl_net::SharedObjectFlushStatus(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1421bd380

// @f4 0x1421bd470
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,5,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bd480 {
// src: PC_PDB_2019 0x1421bd480 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e4c0;
extern void (*AS3_ThunkFunc0_Method_10)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_9(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_9(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_10(static_cast<char *>(self.value.Object) + DAT_14657e4c0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bd480

// @f4 0x1421bd4e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,10,long>::Func   as3_marshalling.h:2626
namespace f4m_1421bd4f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*AS3_ThunkFunc0_Method_11)(long&);

// src: PC_PDB_2019 0x1421bd4f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 10, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*AS3_ThunkFunc0_Method_11)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bd4f0

// @f4 0x1421bd740
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bd750 {
// src: PC_PDB_2019 0x1421bd750
// Scaleform AS3 thunk for NetConnection method 6 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bd750)(Value& result, unsigned long a0);
extern NetConnectionMethod1421bd750 AS3_ThunkFunc1_Method_14;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_14)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd750

// @f4 0x1421bd7b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,11,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bd7c0 {
// src: PC_PDB_2019 0x1421bd7c0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e720;
extern void (*AS3_ThunkFunc0_Method_12)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_10(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_10(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_12(static_cast<char *>(self.value.Object) + DAT_14657e720, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bd7c0

// @f4 0x1421bd890
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,12,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1421bd8a0 {
// src: PC_PDB_2019 0x1421bd8a0
// Scaleform AS3 thunk for Socket method 12 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bd8a0)(Value& result, unsigned long a0);
extern SocketMethod1421bd8a0 AS3_ThunkFunc1_Method_15;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 12, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_15)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd8a0

// @f4 0x1421bda00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,13,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421bda10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e740;
extern void (*AS3_ThunkFunc0_Method_13)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_11(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_13(DAT_14657e740 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bda10

// @f4 0x1421bda20
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::MakeClassTraits   as3_obj_net_sharedobject.cpp:855
namespace f4m_1421bda30 {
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
extern const ClassInfo AS3_fl_net_SharedObjectCI;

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
extern "C" void fl_events_EventDispatcher_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void fl_events_EventDispatcher_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ec7fc0[];
extern const void* const DAT_142ec7f40[];
extern const void* const DAT_142ec8020[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class SharedObject : public Traits
{
public:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        fl_events_EventDispatcher_ctor_2(this, vm, info);
        VirtualTable = DAT_142ec7f40;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_net
{
class SharedObject : public Traits
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        fl_events_EventDispatcher_ctor(this, vm, info);
        VirtualTable = DAT_142ec7fc0;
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
class SharedObjectClass : public Class
{
public:
    __declspec(nothrow) explicit SharedObjectClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec8020;
        field50 = 0;
    }

private:
    volatile unsigned __int64 field50;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bda30
Pickable<Traits> SharedObject::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SharedObject), 0)) SharedObject(vm, AS3_fl_net_SharedObjectCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::SharedObject), 0))
            InstanceTraits::fl_net::SharedObject(vm, AS3_fl_net_SharedObjectCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(SharedObjectClass), 0)) SharedObjectClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bda30

// @f4 0x1421bddb0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,15,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421bddc0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e760;
extern void (*AS3_ThunkFunc0_Method_14)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_12(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_14(DAT_14657e760 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bddc0

// @f4 0x1421bde40
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,1,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421bde50 {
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
extern int32_t DAT_14657e950;
extern void (*AS3_ThunkFunc1_Method_16)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_3(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_16(target + DAT_14657e950, context, flag);
}
}   // namespace f4m_1421bde50

// @f4 0x1421be0c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,17,long>::Func   as3_marshalling.h:2626
namespace f4m_1421be0d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*AS3_ThunkFunc0_Method_15)(long&);

// src: PC_PDB_2019 0x1421be0d0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 17, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*AS3_ThunkFunc0_Method_15)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421be0d0

// @f4 0x1421be1a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1421be1b0 {
extern "C" int32_t DAT_14657e530;
extern "C" void (*AS3_ThunkFunc2_Method_3)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_2(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_3(DAT_14657e530 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421be1b0

// @f4 0x1421be1c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,13,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1421be1d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e540;
extern void (*AS3_ThunkFunc0_Method_16)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_13(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_16(DAT_14657e540 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421be1d0

// @f4 0x1421be1e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,3,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421be1f0 {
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
extern int32_t DAT_14657e970;
extern void (*AS3_ThunkFunc1_Method_17)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_4(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_17(target + DAT_14657e970, context, flag);
}
}   // namespace f4m_1421be1f0

// @f4 0x1421be240
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::Socket,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsigned long,unsigned long>::   as3_marshalling.h:2671
namespace f4m_1421be250 {
struct CheckResult
{
    uint8_t ok;
    CheckResult(bool v) : ok(v ? 1 : 0) {}
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult AS3_Value_Convert2UInt32(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char AS3_fl_utils_ByteArrayTI[];
extern int DAT_14657e790;
extern void (*AS3_ThunkFunc3_Method_2)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
void AS3_Impl_CoerceInternal(VM*, void*, Value*, const Value*);

void AS3_ThunkFunc3_Func_2(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        AS3_Impl_CoerceInternal(vm, AS3_fl_utils_ByteArrayTI, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                AS3_Value_ReleaseWeakRef(&v);
            }
            else
            {
                AS3_Value_ReleaseInternal(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].AS3_Value_Convert2UInt32(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].AS3_Value_Convert2UInt32(args.arg2);
    }
    if (vm->exception == 0)
    {
        AS3_ThunkFunc3_Method_2((uint8_t*)target + (int64_t)DAT_14657e790, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace f4m_1421be250

// @f4 0x1421be5a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1421be5b0 {
extern "C" int32_t DAT_14657e550;
extern "C" void (*AS3_ThunkFunc2_Method_4)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_4(DAT_14657e550 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421be5b0

// @f4 0x1421be900
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::MakeClassTraits   as3_obj_net_filefilter.cpp:68
namespace f4m_1421be910 {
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
extern const ClassInfo AS3_fl_net_FileFilterCI;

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
extern const void* const DAT_142ec72e0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class FileFilter : public Traits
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

namespace fl_net
{
class FileFilter;
}
}

namespace ClassTraits
{
namespace fl_net
{
class FileFilter : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    FileFilter(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec72e0;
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
namespace fl_net
{
// src: PC_PDB_2019 0x1421be910
Pickable<Traits> FileFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(FileFilter), 0)) FileFilter(vm, AS3_fl_net_FileFilterCI));
    InstanceTraits::fl_net::FileFilter* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::FileFilter), 0)) InstanceTraits::fl_net::FileFilter;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_net_FileFilterCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421be910

// @f4 0x1421bebe0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,6,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1421bebf0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e9a0;
extern void (*AS3_ThunkFunc0_Method_17)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_14(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_17(DAT_14657e9a0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bebf0

// @f4 0x1421bec00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,21,long>::Func   as3_marshalling.h:2626
namespace f4m_1421bec10 {
extern void (*AS3_ThunkFunc0_Method_18)(void* self, long* out);
extern int DAT_14657e7c0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };

class Value
{
public:
    void AssignUnsafe(long i) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe2) | 2;
        v.IValue = i;
        value = v;
    }

    union VU
    {
        long IValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Instances { namespace fl_net { class Socket; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

struct UnboxArgV0_long
{
    UnboxArgV0_long(VM& v, Value& res) throw() : vm(&v), result(&res), r(0) {}
    VM* vm;
    Value* result;
    long r;
};

// src: PC_PDB_2019 0x1421bec10
template <>
void ThunkFunc0<Instances::fl_net::Socket, 21, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.value.VObj[0];
    UnboxArgV0_long a(vm, result);
    AS3_ThunkFunc0_Method_18((char*)self + DAT_14657e7c0, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}

}}}
}   // namespace f4m_1421bec10

// @f4 0x1421bf090
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,23,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1421bf0a0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e7e0;
extern void (*AS3_ThunkFunc0_Method_19)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_15(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_19(DAT_14657e7e0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bf0a0

// @f4 0x1421bf0b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::MakeClassTraits   as3_obj_net_urlrequestmethod.cpp:72
namespace f4m_1421bf0c0 {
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
extern const ClassInfo AS3_fl_net_URLRequestMethodCI;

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
extern const void* const DAT_142ec9320[];
extern const void* const DAT_142ec9380[];
extern const char DAT_142ec6b8c[];
extern const char DAT_142ec7250[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLRequestMethod : public Traits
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

namespace fl_net
{
class URLRequestMethod;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLRequestMethod : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLRequestMethod(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec9320;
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
class URLRequestMethodClass : public Class
{
public:
    __declspec(nothrow) explicit URLRequestMethodClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec9380;
        methodDelete = "DELETE";
        methodGet = DAT_142ec6b8c;
        methodHead = "HEAD";
        methodOptions = "OPTIONS";
        methodPost = "POST";
        methodPut = DAT_142ec7250;
    }

private:
    const char* methodDelete;
    const char* methodGet;
    const char* methodHead;
    const char* methodOptions;
    const char* methodPost;
    const char* methodPut;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf0c0
Pickable<Traits> URLRequestMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLRequestMethod), 0)) URLRequestMethod(vm, AS3_fl_net_URLRequestMethodCI));
    InstanceTraits::fl_net::URLRequestMethod* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLRequestMethod), 0))
            InstanceTraits::fl_net::URLRequestMethod;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_net_URLRequestMethodCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLRequestMethodClass), 0)) URLRequestMethodClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bf0c0

// @f4 0x1421bf2e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,24,long>::Func   as3_marshalling.h:2626
namespace f4m_1421bf2f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*AS3_ThunkFunc0_Method_20)(long&);

// src: PC_PDB_2019 0x1421bf2f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 24, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*AS3_ThunkFunc0_Method_20)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bf2f0

// @f4 0x1421bf580
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,25,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bf590 {
// src: PC_PDB_2019 0x1421bf590 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e800;
extern void (*AS3_ThunkFunc0_Method_21)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void AS3_ThunkFunc0_Func_16(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::AS3_ThunkFunc0_Func_16(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    AS3_ThunkFunc0_Method_21(static_cast<char *>(self.value.Object) + DAT_14657e800, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bf590

// @f4 0x1421bf740
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421bf750 {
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
extern int32_t DAT_14657e9f0;
extern void (*AS3_ThunkFunc1_Method_18)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_5(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_18(target + DAT_14657e9f0, context, flag);
}
}   // namespace f4m_1421bf750

// @f4 0x1421bf7a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,27,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1421bf7b0 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,27,unsigned long>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned integer into the result value. // src: PDB 1.10.155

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

extern void (*AS3_ThunkFunc0_Method_22)(char* instance, unsigned long* result);
extern int DAT_14657e820;

void AS3_ThunkFunc0_Func_17(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<unsigned long> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_14657e820;
    args.Result = result;
    args.r = 0;
    AS3_ThunkFunc0_Method_22(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        unsigned long nValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 3;
        returned.VS._1.VInt = nValue;
        pResult->value = returned;
    }
}
}   // namespace f4m_1421bf7b0

// @f4 0x1421bf880
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::MakeClassTraits   as3_obj_net_objectencoding.cpp:81
namespace f4m_1421bf890 {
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
extern const ClassInfo AS3_fl_net_ObjectEncodingCI;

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
extern const void* const DAT_142ec7cc0[];
extern const void* const DAT_142ec7d20[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class ObjectEncoding : public Traits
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

namespace fl_net
{
class ObjectEncoding;
}
}

namespace ClassTraits
{
namespace fl_net
{
class ObjectEncoding : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ObjectEncoding(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec7cc0;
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
class ObjectEncodingClass : public Class
{
public:
    __declspec(nothrow) explicit ObjectEncodingClass(ClassTraits::Traits& traits) : Class(traits)
    {
        f0 = 0;
        VirtualTable = DAT_142ec7d20;
        f1 = 3;
        f2 = 3;
    }

private:
    int f0;
    int f1;
    int f2;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf890
Pickable<Traits> ObjectEncoding::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ObjectEncoding), 0)) ObjectEncoding(vm, AS3_fl_net_ObjectEncodingCI));
    InstanceTraits::fl_net::ObjectEncoding* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::ObjectEncoding), 0)) InstanceTraits::fl_net::ObjectEncoding;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_net_ObjectEncodingCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ObjectEncodingClass), 0)) ObjectEncodingClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bf890

// @f4 0x1421bfac0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,13,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1421bfad0 {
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
extern int32_t DAT_14657ea10;
extern void (*AS3_ThunkFunc1_Method_19)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_6(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_19(target + DAT_14657ea10, context, flag);
}
}   // namespace f4m_1421bfad0

// @f4 0x1421bfb20
// Scaleform::GFx::AS3::Value::Value<Scaleform::GFx::AS3::Instances::fl::Array>   as3_value.h:396
namespace f4m_1421bfb30 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void AS3_Value_AssignUnsafe(Object*, void*);

void* AS3_Value_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    AS3_Value_AssignUnsafe(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1421bfb30

// @f4 0x1421bfb50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::NetConnection>   as3_value.h:712
namespace f4m_1421bfb60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfb60

// @f4 0x1421bfb70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>   as3_value.h:712
namespace f4m_1421bfb80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfb80

// @f4 0x1421bfb90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::Socket>   as3_value.h:712
namespace f4m_1421bfba0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_3(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfba0

// @f4 0x1421bfbb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::URLLoader>   as3_value.h:712
namespace f4m_1421bfbc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfbc0

// @f4 0x1421bfbd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::URLRequest>   as3_value.h:712
namespace f4m_1421bfbe0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_5(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfbe0

// @f4 0x1421bfbf0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader>   as3_value.h:712
namespace f4m_1421bfc00 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_6(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfc00

// @f4 0x1421bfc10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_net::URLVariables>   as3_value.h:712
namespace f4m_1421bfc20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_7(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfc20

// @f4 0x1421bfe40
// Scaleform::GFx::AS3::Convert<bool,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1421bfe50 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char AS3_Value_Convert2Boolean(void*, void*, void*);

void GFx_AS3_Convert(void* apArg1, Object* apArg2, void* apArg3)
{
    apArg2->m0 = AS3_Value_Convert2Boolean(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1421bfe50

// @f4 0x1421bfe60
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> >   as3_marshalling.h:1201
namespace f4m_1421bfe70 {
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
}   // namespace f4m_1421bfe70

// @f4 0x1421bff90
// Scaleform::MsgFormat::FormatD1<unsigned int>   sf_msgformat.h:1041
namespace f4m_1421bffa0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
extern "C" void Scaleform_MsgFormat_Bind(void* self, void* formatter, bool bind);  // Scaleform::MsgFormat::Bind  // src: PDB 1.10.155

struct MemoryHeapVTable
{
    char reserved[0x48];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 alignment, const void* info);
};

struct MemoryHeap_1421bffa0
{
    MemoryHeapVTable* vtable;
};

struct StackMemPool
{
    MemoryHeap_1421bffa0* pHeap;
    char Buff[0x200];
    char* BuffPtr;
    unsigned __int64 BuffSize;
};

struct MsgFormat
{
    void* vtable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned char pad0A[0x1D6];
    StackMemPool MemPool;
};

// Scaleform::MsgFormat::FormatD1<unsigned int> in the 2019 PC symbols; placeholder name kept (template: Scaleform::MsgFormat::FormatD1<unsigned int>)
extern "C" void Scaleform_MsgFormat_FormatD1(MsgFormat* self, int* value)
{
    if (Scaleform_MsgFormat_NextFormatter(self))
    {
        StackMemPool* pool = &self->MemPool;
        while (true)
        {
            char* buffer;
            if (pool->BuffSize >= 0x60)
            {
                buffer = pool->BuffPtr;
                pool->BuffPtr = (char*)((((unsigned __int64)buffer + 0x5F) & ~7ull) + 8);
                unsigned __int64 used = (unsigned __int64)pool->BuffPtr - (unsigned __int64)pool - 8;
                pool->BuffSize = (used < 0x200) ? (0x200 - used) : 0;
            }
            else
            {
                if (pool->pHeap != nullptr)
                    buffer = (char*)((MemoryHeapVTable*)pool->pHeap->vtable)->Alloc(pool->pHeap, 0x60, 8, nullptr);
                else
                    buffer = (char*)((MemoryHeapVTable*)((MemoryHeap_1421bffa0*)Scaleform_Memory_pGlobalHeap)->vtable)->Alloc((MemoryHeap_1421bffa0*)Scaleform_Memory_pGlobalHeap, 0x60, 8, nullptr);
            }

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor(buffer, self, *value) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace f4m_1421bffa0

// @f4 0x1421c0080
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:383
namespace f4m_1421c0090 {
struct Object;

struct Node
{
	Object* m_key;
	Object* m_value;
	unsigned long long m_hash;
};

// The node storage: the mask at +8, then the 24-byte nodes from +0x18.
struct SetStorage
{
	void* unk00;
	unsigned long long m_mask;  // 08
	void* unk10;
	Node m_nodes[1];            // 18
};

struct Set
{
	SetStorage* m_storage;
	unsigned long long m_count;

	long long Scaleform_HashSetBase_findIndexCore(Object* const& key, unsigned long long alt);

	template <class K>
	Node* Scaleform_HashSetBase_GetAlt(K const& key);
};

// src: PC_PDB_2019 0x1421c0090
template <class K>
Node* Set::Scaleform_HashSetBase_GetAlt(K const& key)
{
	SetStorage* storage = m_storage;
	if (storage)
	{
		unsigned long long alt = storage->m_mask & *(unsigned long long const*)&key;
		long long index = Scaleform_HashSetBase_findIndexCore(key, alt);
		if (index >= 0)
		{
			return &storage->m_nodes[index];
		}
	}
	return 0;
}

template Node* Set::Scaleform_HashSetBase_GetAlt<Object*>(Object* const& key);
}   // namespace f4m_1421c0090

// @f4 0x1421c00c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:383
namespace f4m_1421c00d0 {
namespace Scaleform {

template <class T, int SID>
struct AllocatorLH {};

namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x1c];
    uint32_t HashFlags;
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {};

struct ASStringHashFunctor {};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_net {

class SharedObject;

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    T Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

private:
    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

typedef HashNode<
    GFx::ASString,
    GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>,
    GFx::ASStringHashFunctor>
    SharedObjectHashNode;

// src: PC_PDB_2019 0x1421c00d0
template <>
template <>
SharedObjectHashNode* HashSetBase<
    SharedObjectHashNode,
    SharedObjectHashNode::NodeHashF,
    SharedObjectHashNode::NodeAltHashF,
    AllocatorLH<GFx::ASString, 324>,
    HashsetNodeEntry<SharedObjectHashNode, SharedObjectHashNode::NodeHashF> >::GetAlt<GFx::ASString>(
    const GFx::ASString& key) {
    TableType* t = pTable;
    if (!t) {
        return nullptr;
    }
    ptrdiff_t idx = findIndexCore(key, static_cast<size_t>(key.pNode->HashFlags) & t->SizeMask);
    if (idx >= 0) {
        typedef HashsetNodeEntry<SharedObjectHashNode, SharedObjectHashNode::NodeHashF> Entry;
        return &reinterpret_cast<Entry*>(t + 1)[idx].Value;
    }
    return nullptr;
}

} // namespace Scaleform
}   // namespace f4m_1421c00d0

// @f4 0x1421c0100
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,1,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1421c0110 {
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

namespace Instances { namespace fl_net { 
class NetConnection
{
};
}}

// src: PC_PDB_2019 0x1421c0110
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::NetConnection, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1421c0110

// @f4 0x1421c01b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,11,2,Scaleform::GFx::AS3::Value const &>   as3_obj_net_netconnection.cpp:39
namespace f4m_1421c01c0 {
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

namespace Instances { namespace fl_net { 
class NetConnection
{
};
}}

// src: PC_PDB_2019 0x1421c01c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::NetConnection, 11, 2, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1421c01c0

// @f4 0x1421c0230
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,1,1,Scaleform::GFx::ASString const &>   as3_obj_net_sharedobject.cpp:273
namespace f4m_1421c0240 {
struct ResultHolder140000000_1421c0240
{
    void* unk00;
};

struct SourceObject140000000_1421c0240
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
    void* handler;
};

struct CreatedObject140000000_1421c0240
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder140000000_1421c0240* AS3_Impl_GetMethodDefArg(ResultHolder140000000_1421c0240* result, SourceObject140000000_1421c0240* source)
{
    void* handler = source->handler;
    void* object = GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject140000000_1421c0240*)object)->refCount;
    return result;
}
}   // namespace f4m_1421c0240

// @f4 0x1421c02c0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,0,1,Scaleform::GFx::ASString const &>   as3_obj_net_sharedobject.cpp:266
namespace f4m_1421c02d0 {
struct ResultHolder140000000_1421c02d0
{
    void* unk00;
};

struct SourceObject140000000_1421c02d0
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
    void* handler;
};

struct CreatedObject140000000_1421c02d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder140000000_1421c02d0* AS3_Impl_GetMethodDefArg_2(ResultHolder140000000_1421c02d0* result, SourceObject140000000_1421c02d0* source)
{
    void* handler = source->handler;
    void* object = GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject140000000_1421c02d0*)object)->refCount;
    return result;
}
}   // namespace f4m_1421c02d0

// @f4 0x1421c0330
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,1,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1421c0340 {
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

namespace Instances { namespace fl_net { 
class SharedObject
{
};
}}

// src: PC_PDB_2019 0x1421c0340
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::SharedObject, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1421c0340

// @f4 0x1421c03c0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,10,1,Scaleform::GFx::ASString const &>   as3_obj_net_sharedobject.cpp:252
namespace f4m_1421c03d0 {
struct ResultHolder140000000_1421c03d0
{
    void* unk00;
};

struct SourceObject140000000_1421c03d0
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
    void* handler;
};

struct CreatedObject140000000_1421c03d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder140000000_1421c03d0* AS3_Impl_GetMethodDefArg_3(ResultHolder140000000_1421c03d0* result, SourceObject140000000_1421c03d0* source)
{
    void* handler = source->handler;
    void* object = GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject140000000_1421c03d0*)object)->refCount;
    return result;
}
}   // namespace f4m_1421c03d0

// @f4 0x1421c0440
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_net_sharedobject.cpp:259
namespace f4m_1421c0450 {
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

namespace Instances { namespace fl_net { 
class SharedObject
{
};
}}

// src: PC_PDB_2019 0x1421c0450
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::SharedObject, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_1421c0450

// @f4 0x1421c0620
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::Socket,37,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1421c0630 {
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

namespace Instances { namespace fl_net { 
class Socket
{
};
}}

// src: PC_PDB_2019 0x1421c0630
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::Socket, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1421c0630

// @f4 0x1421c0730
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,0,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1421c0740 {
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

namespace Instances { namespace fl_net { 
class URLLoader
{
};
}}

// src: PC_PDB_2019 0x1421c0740
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::URLLoader, 0, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1421c0740

// @f4 0x1421c0820
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1421c0830 {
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

namespace Instances { namespace fl_net { 
class URLRequest
{
};
}}

// src: PC_PDB_2019 0x1421c0830
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::URLRequest, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1421c0830

// @f4 0x1421c0960
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::NetConnection>   as3_value.h:675
namespace f4m_1421c0970 {
// src: PC_PDB_2019 0x1421c0970

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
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
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class Socket : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x1421c0970
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_net::Socket>(Pickable<Instances::fl_net::Socket> v);
        }
    }
}
}   // namespace f4m_1421c0970

// @f4 0x1421c0970
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>   as3_value.h:675
namespace f4m_1421c0980 {
// src: PC_PDB_2019 0x1421c0980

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
namespace fl_net
{

class SharedObject : public Object
{
};

}  // namespace fl_net
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>);
}   // namespace f4m_1421c0980

// @f4 0x1421c0980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::Socket>   as3_value.h:675
namespace f4m_1421c0990 {
// src: PC_PDB_2019 0x1421c0990
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLRequest>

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

namespace Instances { namespace fl_net {

class URLRequest : public Object
{
};

} } // namespace Instances::fl_net

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_net::URLRequest>(
    Pickable<GFx::AS3::Instances::fl_net::URLRequest> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_1421c0990

// @f4 0x1421c0990
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLLoader>   as3_value.h:675
namespace f4m_1421c09a0 {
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
namespace fl_net
{
class URLLoader : public Object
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

// src: PC_PDB_2019 0x1421c09a0
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_net::URLLoader>(Pickable<Instances::fl_net::URLLoader>);

}
}
}
}   // namespace f4m_1421c09a0

// @f4 0x1421c09a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLRequest>   as3_value.h:675
namespace f4m_1421c09b0 {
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
namespace fl_net
{
class URLVariables : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1421c09b0
template void Value::Pick<Instances::fl_net::URLVariables>(Pickable<Instances::fl_net::URLVariables> p);
}
}
}
}   // namespace f4m_1421c09b0

// @f4 0x1421c09b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader>   as3_value.h:675
namespace f4m_1421c09c0 {
// src: PC_PDB_2019 0x1421c09c0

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
namespace fl_net
{

// The header of an HTTP request the AS3 net API builds.
class URLRequestHeader : public Object
{
public:
    unsigned __int64 m_name;      // 0x10
};

}  // namespace fl_net
}  // namespace Instances

template void Value::Pick<Instances::fl_net::URLRequestHeader>(
    Pickable<Instances::fl_net::URLRequestHeader> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c09c0

// @f4 0x1421c09c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLVariables>   as3_value.h:675
namespace f4m_1421c09d0 {
// src: PC_PDB_2019 0x1421c09d0
//
// Scaleform::GFx::AS3::Value::Pick<fl_net::URLVariables>: a pickable instance is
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
				namespace fl_net
				{
					class URLVariables : public Object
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLVariables>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_net::URLVariables> a_value);
}   // namespace f4m_1421c09d0

// @f4 0x1421c09d0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl::Array *>   as3_marshalling.h:2617
namespace f4m_1421c09e0 {
// src: PC_PDB_2019 0x1421c09e0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_ArrayTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
namespace Instances { namespace fl { class Array; } }
} } }
using namespace Scaleform::GFx::AS3;
void ReadArg(VM &vm, unsigned int n, Instances::fl::Array *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_ArrayTI), tmp, argv[n]);
        result = static_cast<Instances::fl::Array *>(tmp.Object);
    }
}
}   // namespace f4m_1421c09e0

// @f4 0x1421c0a40
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_net::NetConnection *>   as3_marshalling.h:2617
namespace f4m_1421c0a50 {
// src: PC_PDB_2019 0x1421c0a50
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_net_NetConnectionTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_net_NetConnectionTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1421c0a50

// @f4 0x1421c0ab0
// Scaleform::GFx::AS3::ReadArg<bool>   as3_marshalling.h:2617
namespace f4m_1421c0ac0 {
// src: PC_PDB_2019 0x1421c0ac0
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class Value
{
public:
    struct Extra
    {
        uintptr_t Bits;
    };

    union VU
    {
        double    Number;
        void *    VPtr;
        struct { uintptr_t Lo; uintptr_t Hi; } Pair;
    };

    unsigned long Flags;    // +0
    Extra         Bonus;    // +8
    VU            value;    // +16

    bool Convert2Boolean() const;
};

// Reads optional argument number n into result when it is present.
template <class T>
void ReadArg(VM &vm, unsigned n, T &result, unsigned argc, const Value *argv)
{
    if (argc > n)
        result = argv[n].Convert2Boolean();
}

template void ReadArg<bool>(VM &vm, unsigned n, bool &result, unsigned argc,
                            const Value *argv);

}}}
}   // namespace f4m_1421c0ac0

// @f4 0x1421c0ae0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:741
namespace f4m_1421c0af0 {
// src: PC_PDB_2019 0x1421c0af0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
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

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object*, Scaleform::GFx::AS3::Instances::fl::Object*, Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType KeyType;

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1421c0af0

// @f4 0x1421c0c20
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:741
namespace f4m_1421c0c30 {
// src: PC_PDB_2019 0x1421c0c30
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    HashNode& operator=(const HashNode& src);

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Flag_Buffered = 0x400000,
                    Mask_State = 0x70000000
                };

                virtual ~RefCountBaseGC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~(Flag_Buffered | Mask_State);
                }

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr(const SPtr& src) : pObject(src.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject : public RefCountBaseGC<328>
                    {
                    };
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, Scaleform::GFx::ASStringHashFunctor> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType KeyType;

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1421c0c30

// @f4 0x1421c0d90
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:741
namespace f4m_1421c0da0 {
extern void Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef_1421c0da0 {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode_1421c0da0 {
    void* First;
    void* Second;
    HashNode_1421c0da0(const HashNode_1421c0da0& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_1421c0da0& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry_1421c0da0 {
    intptr_t NextInChain;
    HashNode_1421c0da0 Value;
    Entry_1421c0da0(const Entry_1421c0da0& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_1421c0da0& key) { Value = key; }
};

struct TableType_1421c0da0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_1421c0da0 {
    TableType_1421c0da0* pTable;
    Entry_1421c0da0& E(size_t index) { return ((Entry_1421c0da0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef_1421c0da0& key, size_t hashValue);
};

// Inserts an identity-hashed key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x1421c0da0
void HashSetBase_1421c0da0::add(void* pmemAddr, const NodeRef_1421c0da0& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421c0da0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421c0da0* pblank = &E(blankIndex);
        size_t naturalIndex = ((size_t)pe->Value.First) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421c0da0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421c0da0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421c0da0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421c0da0

// @f4 0x1421c0f20
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:741
namespace f4m_1421c0f30 {
// src: PC_PDB_2019 0x1421c0f30
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src);

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Flag_Buffered = 0x400000,
                    Mask_State = 0x70000000
                };

                virtual ~RefCountBaseGC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~(Flag_Buffered | Mask_State);
                }

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr(const SPtr& src) : pObject(src.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject : public RefCountBaseGC<328>
                    {
                    };
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, Scaleform::GFx::ASStringHashFunctor> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1421c0f30

// @f4 0x1421c1110
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:700
namespace f4m_1421c1120 {
struct Object_1421c1120 {
    int64_t next;
    uint64_t hash;
    uint64_t unk10;
};

struct Table_1421c1120 {
    uint64_t unk00;
    uint64_t mask;
    Object_1421c1120 entries[1];
};

struct HashMap_1421c1120 {
    Table_1421c1120* table;
};

int64_t Scaleform_HashSetBase_findIndexCore(HashMap_1421c1120* self, uint64_t* key, int64_t bucket)
{
    Table_1421c1120* table = self->table;
    int64_t index = bucket;
    Object_1421c1120* entry = &table->entries[index];
    if (entry->next != -2 && (entry->hash & table->mask) == bucket)
    {
        uint64_t mask = table->mask;
        for (;;)
        {
            uint64_t hash = entry->hash;
            if ((hash & mask) == bucket && hash == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace f4m_1421c1120

// @f4 0x1421c1180
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:700
namespace f4m_1421c1190 {
namespace Scaleform {
namespace GFx {
class ASStringNode { public: const char* pData; uint64_t unk08, unk10; int RefCount; unsigned HashFlags; };
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& o) const { return pNode == o.pNode; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor { size_t operator()(const ASString& s) const { return s.GetHash(); } };
namespace AS3 {
template <class T> class SPtr { public: T* pObject; };
namespace Instances { namespace fl_net { class SharedObject; } }
}
}
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF { size_t operator()(const HashNode& n) const { return HashF()(n.First); } };
    struct NodeAltHashF {};
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return HashF()(Value) & maskValue; }
    intptr_t NextInChain;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::GFx;
typedef HashNode<ASString, AS3::SPtr<AS3::Instances::fl_net::SharedObject>, ASStringHashFunctor> SONode;
typedef HashsetNodeEntry<SONode, SONode::NodeHashF> SOEntry;
typedef HashSetBase<SONode, SONode::NodeHashF, SONode::NodeAltHashF, AllocatorLH<ASString, 324>, SOEntry> SOHash;

// src: PC_PDB_2019 0x1421c1190
template <>
template <>
intptr_t SOHash::findIndexCore<ASString>(const ASString& key, size_t hashValue) const {
    size_t index = hashValue;
    const SOEntry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
        return -1;
    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == (size_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_1421c1190

// @f4 0x1421c13a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,bool>::Coerce<Scaleform::GFx::AS3::Value,bool>   as3_marshalling.h:843
namespace f4m_1421c13b0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char AS3_Value_Convert2Boolean(void*, void*, void*, void*);

void* Impl_Coerce_ctor(void* apArg1, void* apArg2, Object* apArg3, void* apArg4)
{
    apArg3->m0 = AS3_Value_Convert2Boolean(apArg4, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421c13b0

// @f4 0x1421c1490
// Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::DefArgs2<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:1497
namespace f4m_1421c14a0 {
struct Source_1421c1620;

struct RefCounted_1421c14a0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    long refCount;                     
};

struct Source_1421c14a0 {
    uint32_t flags;                    
    uint32_t unk04;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
};

struct Result_1421c14a0 {
    RefCounted_1421c14a0* object;      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
};
void AS3_Value_AddRefWeakRef(Source_1421c1620*);
void AS3_Value_AddRefInternal(Source_1421c1620*);

Result_1421c14a0* AS3_DefArgs2_ctor(Result_1421c14a0* result, RefCounted_1421c14a0** objectPtr, Source_1421c14a0* source)
{
    RefCounted_1421c14a0* object = *objectPtr;
    result->object = object;
    object->refCount++;

    result->flags = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_AddRefWeakRef((Source_1421c1620*)source);
        else
            AS3_Value_AddRefInternal((Source_1421c1620*)source);
    }

    return result;
}
}   // namespace f4m_1421c14a0

// @f4 0x1421c1580
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString    as3_marshalling.h:1522
namespace f4m_1421c1590 {
struct Source_1421c1620;

struct RefCounted_1421c1590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;                     
};

struct Payload_1421c1590 {
    uint32_t flags;                    
    uint32_t unk04;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
};

struct Result_1421c1590 {
    RefCounted_1421c1590* first;       
    RefCounted_1421c1590* second;      
    uint32_t flags;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
};
void AS3_Value_AddRefWeakRef(Source_1421c1620*);
void AS3_Value_AddRefInternal(Source_1421c1620*);

Result_1421c1590* AS3_DefArgs3_ctor(Result_1421c1590* result, RefCounted_1421c1590** first, RefCounted_1421c1590** second, Payload_1421c1590* payload)
{
    RefCounted_1421c1590* a = *first;
    result->first = a;
    a->refCount++;

    RefCounted_1421c1590* b = *second;
    result->second = b;
    b->refCount++;

    result->flags = payload->flags;
    result->unk18 = payload->unk08;
    result->unk20 = payload->unk10;
    result->unk28 = payload->unk18;

    uint32_t flags = payload->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_AddRefWeakRef(reinterpret_cast<Source_1421c1620*>(payload));
        else
            AS3_Value_AddRefInternal(reinterpret_cast<Source_1421c1620*>(payload));
    }

    return result;
}
}   // namespace f4m_1421c1590

// @f4 0x1421c1610
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>   as3_marshalling.h:1522
namespace f4m_1421c1620 {
struct RefCounted_1421c1620 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Source_1421c1620 {
    uint32_t flags;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1421c1620 {
    RefCounted_1421c1620* object;   
    uint32_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint8_t flag;                   
};

void AS3_Value_AddRefWeakRef(Source_1421c1620* source);
void AS3_Value_AddRefInternal(Source_1421c1620* source);

Result_1421c1620* AS3_DefArgs3_ctor_2(Result_1421c1620* result, RefCounted_1421c1620** objectPtr, Source_1421c1620* source, uint8_t flag)
{
    RefCounted_1421c1620* object = *objectPtr;
    uint8_t savedFlag = flag;
    result->object = object;
    ++object->refCount;
    result->unk08 = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_AddRefWeakRef(source);
        else
            AS3_Value_AddRefInternal(source);
    }
    result->flag = savedFlag;
    return result;
}
}   // namespace f4m_1421c1620

// @f4 0x1421c1690
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>::DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:1522
namespace f4m_1421c16a0 {
// src: PC_PDB_2019 0x1421c16a0

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad[0x18];
    unsigned int RefCount;
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    __forceinline ASString() { pNode = 0; }
    __forceinline ASString(const ASString& other) {
        pNode = other.pNode;
        ++pNode->RefCount;
    }
};

namespace AS3 {

class Value {
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    __forceinline bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    __forceinline void AddRef() const {
        if ((int)(Flags & 0x1f) > 9) {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

template <typename T>
struct Clean<T&> {
    typedef T type;
};

template <typename A0>
struct DefArgs1 {
    __forceinline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    __forceinline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename A0, typename A1, typename A2>
struct DefArgs3 : public DefArgs2<A0, A1> {
    DefArgs3(A0 a0, A1 a1, A2 a2);
    typename Clean<A2>::type _2;
};

template <typename A0, typename A1, typename A2>
DefArgs3<A0, A1, A2>::DefArgs3(A0 a0, A1 a1, A2 a2)
    : DefArgs2<A0, A1>(a0, a1), _2(a2)
{
}

template DefArgs3<Scaleform::GFx::ASString const&, bool, Scaleform::GFx::AS3::Value const&>::DefArgs3(
    Scaleform::GFx::ASString const& a0, bool a1, Scaleform::GFx::AS3::Value const& a2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c16a0

// @f4 0x1421c1710
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASSt   as3_marshalling.h:1536
namespace f4m_1421c1720 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    void* m28;
    uint8_t m30;
    void* AS3_DefArgs4_ctor(Object* __restrict apArg2, Object4* apArg3, Object6* apArg4, unsigned char apArg5);
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int32_t m18;
};

struct Object6
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

void AS3_Value_AddRefInternal(Object6*, Object*, Object4*, Object6*);
void AS3_Value_AddRefWeakRef(Object6*, Object*, Object4*, Object6*);

void* Object2::AS3_DefArgs4_ctor(Object* __restrict apArg2, Object4* __restrict apArg3, Object6* apArg4, unsigned char apArg5)
{
    this->m0 = apArg2->m0;
    ++(&apArg2->m0->m18)[0];
    this->m8 = apArg3->m0;
    ++apArg3->m0->m18;
    this->m10 = (&apArg4->m0)[0];
    this->m18 = apArg4->m8;
    this->m20 = apArg4->m10;
    this->m28 = (&apArg4->m18)[0];
    if (((int)((&apArg4->m0)[0] & 0x1f)) > 9)
    {
        if (0 != (((uint8_t)(apArg4->m0 >> 9) & 1)))
        {
            AS3_Value_AddRefWeakRef(apArg4, apArg2, apArg3, apArg4);
        }
        else
        {
            AS3_Value_AddRefInternal(apArg4, apArg2, apArg3, apArg4);
        }
    }
    this->m30 = apArg5;
    return this;
}
}   // namespace f4m_1421c1720

// @f4 0x1421c1790
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>   as3_marshalling.h:1536
namespace f4m_1421c17a0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F,
        kWeakRefBit = 9
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value), value2(other.value2) {
        if (other.IsRefCounted()) {
            other.AddRef();
        }
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void AddRef() const {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
struct ArgStorage {
    typedef T Type;
};
template <class T>
struct ArgStorage<const T&> {
    typedef T Type;
};

template <class T0, class T1, class T2, class T3>
class DefArgs4 {
public:
    DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : A0(a0), A1(a1), A2(a2), A3(a3) {}

    typename ArgStorage<T0>::Type A0;
    typename ArgStorage<T1>::Type A1;
    typename ArgStorage<T2>::Type A2;
    __declspec(align(8)) typename ArgStorage<T3>::Type A3;
};

// src: PC_PDB_2019 0x1421c17a0
template DefArgs4<const ASString&, const Value&, bool, long>::DefArgs4(const ASString& a0, const Value& a1, bool a2, long a3);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c17a0

// @f4 0x1421c1810
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,lon   as3_marshalling.h:1550
namespace f4m_1421c1820 {
struct Source_1421c1620;

struct RefCounted_1421c1820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Source_1421c1820 {
    uint32_t flags;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Result_1421c1820 {
    RefCounted_1421c1820* ref;  
    uint32_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint8_t unk28;              
    uint8_t unk29[7];
    uint32_t unk30;             
    uint8_t unk34[4];
    uint8_t unk38;              
};
void AS3_Value_AddRefWeakRef(Source_1421c1620*);
void AS3_Value_AddRefInternal(Source_1421c1620*);

Result_1421c1820* AS3_DefArgs5_ctor(Result_1421c1820* result, RefCounted_1421c1820** refPtr, Source_1421c1820* source, uint8_t flag, uint32_t arg4, uint8_t arg5)
{
    RefCounted_1421c1820* ref = *refPtr;
    result->ref = ref;
    ++ref->refCount;

    result->unk08 = source->flags;
    result->unk10 = source->unk08;
    result->unk18 = source->unk10;
    result->unk20 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_AddRefWeakRef(reinterpret_cast<Source_1421c1620*>(source));
        else
            AS3_Value_AddRefInternal(reinterpret_cast<Source_1421c1620*>(source));
    }

    result->unk28 = flag;
    result->unk30 = arg4;
    result->unk38 = arg5;
    return result;
}
}   // namespace f4m_1421c1820

// @f4 0x1421c1c50
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *   as3_marshalling.h:2268
namespace f4m_1421c1c60 {
// src: PC_PDB_2019 0x1421c1c60 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_ArrayTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_ArrayTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_1421c1c60

// @f4 0x1421c1ce0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::NetConnection *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2268
namespace f4m_1421c1cf0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo AS3_fl_net_NetConnectionTI;

class Value;
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_net { class NetConnection; } }

template <class T>
struct DefArgs1
{
    T v0;
};

template <class R, class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da);

    VM* vm;
    Value* result;
    A0 r0;
};

// src: PC_PDB_2019 0x1421c1cf0
template <>
UnboxArgV1<const Value, Instances::fl_net::NetConnection*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_net::NetConnection*>& da)
    : vm(&vm), result(&result), r0(da.v0)
{
    if (argc)
    {
        Value v;
        Impl::CoerceInternal(vm, AS3_fl_net_NetConnectionTI, v, argv[0]);
        r0 = static_cast<Instances::fl_net::NetConnection*>(v.pObject);
    }
}

}}}
}   // namespace f4m_1421c1cf0

// @f4 0x1421c1d70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,bool>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,bool>   as3_marshalling.h:2268
namespace f4m_1421c1d80 {
extern uint64_t AS3_Value_Convert2Boolean(uint64_t);

uint64_t * AS3_UnboxArgV1_ctor_2(uint64_t *argument1,uint64_t argument2,uint64_t argument3,int argument4, uint64_t argument5,uint8_t *argument6)
{
  uint8_t value1;

  *argument1 = argument2;
  argument1[1] = argument3;
  *(uint8_t *)(argument1 + 2) = *argument6;
  if (argument4 != 0) {
    value1 = (uint8_t)AS3_Value_Convert2Boolean((uint64_t)(argument5));
    *(uint8_t *)(argument1 + 2) = value1;
  }
  return argument1;
}
}   // namespace f4m_1421c1d80

// @f4 0x1421c1e60
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,unsigned long>::UnboxArgV1<Scaleform::GFx::ASString,unsigned long>   as3_marshalling.h:2268
namespace f4m_1421c1e70 {
struct Scaleform_GFx_AS3_Value;
struct Scaleform_GFx_AS3_VM;
struct Scaleform_GFx_AS3_StringManager;
struct Scaleform_GFx_ASStringNode;
struct Scaleform_GFx_AS3_CheckResult;
struct Scaleform_GFx_AS3_DefArgs1_ulong;

struct Scaleform_GFx_AS3_DefArgs1_ulong
{
    unsigned int _0;
};

struct Scaleform_GFx_ASStringNode
{
    const char *pData;
    void *pManager;
    void *pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct Scaleform_GFx_AS3_StringManager
{
    char pad[0x208];
    Scaleform_GFx_ASStringNode EmptyStringNode;
};

struct Scaleform_GFx_AS3_VM
{
    char pad[0x10];
    Scaleform_GFx_AS3_StringManager *StringManagerRef;
};

struct Scaleform_GFx_AS3_CheckResult
{
    bool Result;
};

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong
{
    Scaleform_GFx_AS3_VM *Vm;
    Scaleform_GFx_AS3_Value *Result;
    Scaleform_GFx_ASStringNode *pNode;
    unsigned int a0;
};

void AS3_Value_Convert2UInt32(struct Scaleform_GFx_AS3_Value *value, struct Scaleform_GFx_AS3_CheckResult *result, unsigned int *out);

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *AS3_UnboxArgV1_ctor_3(
    struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *pThis,
    struct Scaleform_GFx_AS3_VM *vm,
    struct Scaleform_GFx_AS3_Value *result,
    unsigned int argc,
    const struct Scaleform_GFx_AS3_Value *argv,
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *da)
{
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *v6 = da;
    struct Scaleform_GFx_ASStringNode *p_EmptyStringNode;
    unsigned int argca;

    pThis->Vm = vm;
    pThis->Result = result;
    void *pStringManager = *(void **)((char *)vm->StringManagerRef + 0x208);
    p_EmptyStringNode = (struct Scaleform_GFx_ASStringNode *)((char *)pStringManager + 0x40);
    pThis->pNode = p_EmptyStringNode;
    ++p_EmptyStringNode->RefCount;
    pThis->a0 = v6->_0;
    if (argc != 0)
    {
        AS3_Value_Convert2UInt32((struct Scaleform_GFx_AS3_Value *)argv, (struct Scaleform_GFx_AS3_CheckResult *)&argca, &pThis->a0);
    }
    return pThis;
}
}   // namespace f4m_1421c1e70

// @f4 0x1421c1ec0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASS   as3_marshalling.h:2419
namespace f4m_1421c1ed0 {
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
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da),
          a1(argc > 1 ? argv[1] : da._1)
    {
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c1ed0
}   // namespace f4m_1421c1ed0

// @f4 0x1421c1f80
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASStr   as3_marshalling.h:2342
namespace f4m_1421c1f90 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the null string node (0x68) is reached here
        class ASStringManager
        {
        public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            // stand-in: only the exception flag (0xa8) is reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, R& result) : vm(vm), Result(result) {}

                VM& vm;
                R& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, R& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // src: PC_PDB_2019 0x1421c1f90
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template struct UnboxArgV2<const Value, const ASString&, const ASString&>;
        }
    }
}
}   // namespace f4m_1421c1f90

// @f4 0x1421c20a0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,long>   as3_marshalling.h:2342
namespace f4m_1421c20b0 {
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

template class UnboxArgV2<const Value, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1421c20b0
}   // namespace f4m_1421c20b0

// @f4 0x1421c2180
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool>   as3_marshalling.h:2342
namespace f4m_1421c2190 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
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
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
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

template class UnboxArgV2<const Value, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2190
}   // namespace f4m_1421c2190

// @f4 0x1421c2260
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3   as3_marshalling.h:2342
namespace f4m_1421c2270 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_utils_ByteArrayTI;
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_utils::ByteArray*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_utils_ByteArrayTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_utils::ByteArray*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_utils::ByteArray*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2270
}   // namespace f4m_1421c2270

// @f4 0x1421c2330
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::NetConnection *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Value const   as3_marshalling.h:2342
namespace f4m_1421c2340 {
struct AS3Value_1421c2340;
struct ASStringNode_1421c2340;
struct ASString_1421c2340;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_1421c2340* v);
void AS3_Value_ReleaseInternal(AS3Value_1421c2340* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_1421c2340* outVal, const AS3Value_1421c2340* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1421c2340* node);
struct CheckResult_1421c2340 { bool ok; };
CheckResult_1421c2340* AS3_Value_Convert2String(const AS3Value_1421c2340* self, CheckResult_1421c2340* out, ASString_1421c2340& res);
extern uint8_t AS3_fl_net_NetConnectionTI;
}

struct ASStringManager_1421c2340 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1421c2340 {
    uint8_t unk00[0x08];
    ASStringManager_1421c2340* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1421c2340 {
    ASStringNode_1421c2340* pNode;

    ASString_1421c2340(ASStringNode_1421c2340* n) : pNode(n) {}
    ASString_1421c2340(const ASString_1421c2340& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_1421c2340* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1421c2340 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1421c2340() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_1421c2340();
};

AS3Value_1421c2340::~AS3Value_1421c2340() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_1421c2340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_1421c2340 {
    void* d1;
    ASString_1421c2340 d2;
};

struct UnboxArgV2_1421c2340 {
    VM_1421c2340* vm;
    AS3Value_1421c2340* result;
    void* v1;
    ASString_1421c2340 v2;

    UnboxArgV2_1421c2340() : v2(static_cast<ASStringNode_1421c2340*>(0)) {}
};

// src: PC_PDB_2019 0x1421c2340
UnboxArgV2_1421c2340* AS3_UnboxArgV2_ctor(UnboxArgV2_1421c2340* self, VM_1421c2340& vm_, AS3Value_1421c2340& r_, uint32_t argc, const AS3Value_1421c2340* argv, const DefPair_1421c2340& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_1421c2340 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_net_NetConnectionTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_1421c2340* nn = reinterpret_cast<ASStringNode_1421c2340*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_1421c2340 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_1421c2340

// @f4 0x1421c2450
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform   as3_marshalling.h:2342
namespace f4m_1421c2460 {
// src: PC_PDB_2019 0x1421c2460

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
namespace fl_net { class SharedObject; }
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
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace f4m_1421c2460

// @f4 0x1421c2580
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>   as3_marshalling.h:2342
namespace f4m_1421c2590 {
namespace Scaleform { namespace GFx { class ASString; } }

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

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

class StringNodeManager
{
public:
    unsigned char m_pad_0000[0x40];         // +0x00
    ASStringNode EmptyStringNode;           // +0x40
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
    unsigned char m_pad_0088[0x208 - 0x88]; // +0x88
    StringNodeManager* pNodeManager;        // +0x208
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(StringManager& arManager)
        : pNode(&arManager.pNodeManager->EmptyStringNode)
    {
        ++pNode->RefCount;
    }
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
        unsigned long ulValue;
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
    unsigned char m_pad_0000[0x10];         // +0x00
    StringManager& StringManagerRef;        // +0x10
    unsigned char m_pad_0018[0x90];         // +0x18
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

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(vm.StringManagerRef)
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

template class UnboxArgV2<ASString, unsigned long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1421c2590
}   // namespace f4m_1421c2590

// @f4 0x1421c2670
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx   as3_marshalling.h:2442
namespace f4m_1421c2680 {
struct Result_1421c2680 {
    uint8_t unk00[0x20];
    uint8_t flag;                
};

struct Arg2_1421c2680 {
    uint8_t unk00[0xa8];
    uint8_t flag;                
};

struct Arg5_1421c2680 {
    uint8_t unk00[0x40];
    uint8_t unk40;               
};

struct Arg6_1421c2680 {
    uint8_t unk00[0x28];
    uint8_t flag;                
};

void AS3_UnboxArgV2_ctor_2(Result_1421c2680* result, Arg2_1421c2680* arg2, void* arg3, uint32_t arg4, Arg5_1421c2680* arg5, Arg6_1421c2680* arg6);
bool AS3_Value_Convert2Boolean(void* arg);

Result_1421c2680* AS3_UnboxArgV3_ctor(Result_1421c2680* result, Arg2_1421c2680* arg2, void* arg3, uint32_t arg4, Arg5_1421c2680* arg5, Arg6_1421c2680* arg6)
{
    AS3_UnboxArgV2_ctor_2(result, arg2, arg3, arg4, arg5, arg6);
    result->flag = arg6->flag;
    if (arg2->flag == 0 && arg4 > 2)
        result->flag = AS3_Value_Convert2Boolean(&arg5->unk40);
    return result;
}
}   // namespace f4m_1421c2680

// @f4 0x1421c26f0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx   as3_marshalling.h:2494
namespace f4m_1421c2700 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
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
        bool bValue;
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

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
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

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    A1 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, const ASString&, bool, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c2700
}   // namespace f4m_1421c2700

// @f4 0x1421c2750
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsigned long,unsigned long>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scale   as3_marshalling.h:2442
namespace f4m_1421c2760 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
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

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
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

    T3 a2;                                  // +0x20
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template class UnboxArgV3<const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2760
}   // namespace f4m_1421c2760

// @f4 0x1421c27d0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V   as3_marshalling.h:2494
namespace f4m_1421c27e0 {
struct Object_1421c27e0
{
    uint8_t unk00[0x28];
    void* unk28;                  
};

void AS3_UnboxArgV2_ctor_3(Object_1421c27e0* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object_1421c27e0* AS3_UnboxArgV3_ctor_2(Object_1421c27e0* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5)
{
    AS3_UnboxArgV2_ctor_3(self, arg1, arg2, mode, arg4, arg5);

    void* result;
    if (mode > 2)
        result = (uint8_t*)arg4 + 0x40;
    else
        result = (uint8_t*)arg5 + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace f4m_1421c27e0

// @f4 0x1421c2830
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>::UnboxArgV3<Scal   as3_marshalling.h:2442
namespace f4m_1421c2840 {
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
namespace fl_net
{
class SharedObject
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2840
}   // namespace f4m_1421c2840

// @f4 0x1421c28b0
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform   as3_marshalling.h:2517
namespace f4m_1421c28c0 {
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        long lValue;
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
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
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

    A2 a2;                                  // +0x20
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

    A3 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, const ASString&, const Value&, bool, long>;
}
}
}

// src: PC_PDB_2019 0x1421c28c0
}   // namespace f4m_1421c28c0

// @f4 0x1421c2960
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V   as3_marshalling.h:2517
namespace f4m_1421c2970 {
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
namespace fl_net
{
class SharedObject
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
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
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
    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x28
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

template class UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&,
                          const Value&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2970
}   // namespace f4m_1421c2970

// @f4 0x1421c29f0
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::UnboxArgV5<Scaleform::GFx::AS3::Value const ,Scal   as3_marshalling.h:2548
namespace f4m_1421c2a00 {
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
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    typename StoredArg<X>::Type _4;         // +0x38
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    typename StoredArg<T3>::Type a2;        // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    typename StoredArg<T4>::Type a3;        // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, const ASString&, const Value&, bool, long, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2a00
}   // namespace f4m_1421c2a00

// @f4 0x1421c2ad0
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::FileFilter   as3_obj_net_filefilter.cpp:61
namespace f4m_1421c2ae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142ec72e0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_net_FileFilter_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142ec72e0;
    return object;
}
}   // namespace f4m_1421c2ae0

// @f4 0x1421c2b00
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::FileReference   as3_obj_net_filereference.cpp:80
namespace f4m_1421c2b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7340[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_FileReference_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7340;
    return apArg1;
}
}   // namespace f4m_1421c2b10

// @f4 0x1421c2b30
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::FileReferenceList   as3_obj_net_filereferencelist.cpp:54
namespace f4m_1421c2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7520[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_FileReferenceList_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7520;
    return apArg1;
}
}   // namespace f4m_1421c2b40

// @f4 0x1421c2b60
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::IDynamicPropertyOutput   as3_obj_net_idynamicpropertyoutput.cpp:51
namespace f4m_1421c2b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7580[];
void fl_Object_ctor(void*);

void* fl_net_IDynamicPropertyOutput_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7580;
    return apArg1;
}
}   // namespace f4m_1421c2b70

// @f4 0x1421c2b90
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::IDynamicPropertyWriter   as3_obj_net_idynamicpropertywriter.cpp:52
namespace f4m_1421c2ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec75e0[];
void fl_Object_ctor(void*);

void* fl_net_IDynamicPropertyWriter_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec75e0;
    return apArg1;
}
}   // namespace f4m_1421c2ba0

// @f4 0x1421c2bd0
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::LocalConnection   as3_obj_net_localconnection.cpp:65
namespace f4m_1421c2be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7640[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_LocalConnection_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7640;
    return apArg1;
}
}   // namespace f4m_1421c2be0

// @f4 0x1421c2c00
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:266
namespace f4m_1421c2c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec77c0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_NetConnection_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec77c0;
    return apArg1;
}
}   // namespace f4m_1421c2c10

// @f4 0x1421c2c30
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:244
namespace f4m_1421c2c40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7740[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_NetConnection_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7740;
    return apArg1;
}
}   // namespace f4m_1421c2c40

// @f4 0x1421c2c60
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::NetConnection   as3_obj_net_netconnection.cpp:84
namespace f4m_1421c2c70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec76a0[];
void fl_events_EventDispatcher_ctor_3(void*);

void* fl_net_NetConnection_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_3(apArg1);
    apArg1->m0 = DAT_142ec76a0;
    return apArg1;
}
}   // namespace f4m_1421c2c70

// @f4 0x1421c2cb0
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::ObjectEncoding   as3_obj_net_objectencoding.cpp:74
namespace f4m_1421c2cc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7cc0[];
void fl_Object_ctor(void*);

void* fl_net_ObjectEncoding_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7cc0;
    return apArg1;
}
}   // namespace f4m_1421c2cc0

// @f4 0x1421c2ce0
// Scaleform::GFx::AS3::Classes::fl_net::ObjectEncoding::ObjectEncoding   as3_obj_net_objectencoding.cpp:53
namespace f4m_1421c2cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char DAT_142ec7d20[];
void AS3_Class_ctor(void*);

void* fl_net_ObjectEncoding_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec7d20;
    apArg1->m50 = 0;
    apArg1->m54 = 3;
    apArg1->m58 = 3;
    return apArg1;
}
}   // namespace f4m_1421c2cf0

// @f4 0x1421c2d20
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::Responder   as3_obj_net_responder.cpp:37
namespace f4m_1421c2d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7df0[];
void fl_Object_ctor(void*);

void* fl_net_Responder_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec7df0;
    return apArg1;
}
}   // namespace f4m_1421c2d30

// @f4 0x1421c2d50
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:848
namespace f4m_1421c2d60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7fc0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_SharedObject_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec7fc0;
    return apArg1;
}
}   // namespace f4m_1421c2d60

// @f4 0x1421c2d80
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:733
namespace f4m_1421c2d90 {
extern uint8_t DAT_142ec8020[];
extern void AS3_Class_ctor(void);

uint64_t * fl_net_SharedObject_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec8020);
  argument1[10] = 0;
  return argument1;
}
}   // namespace f4m_1421c2d90

// @f4 0x1421c2db0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:713
namespace f4m_1421c2dc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7f40[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_SharedObject_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7f40;
    return apArg1;
}
}   // namespace f4m_1421c2dc0

// @f4 0x1421c2de0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::SharedObject   as3_obj_net_sharedobject.cpp:325
namespace f4m_1421c2df0 {
extern uint8_t DAT_142ec7ea0[];
extern void Scaleform_String_ctor(uint64_t);
extern void fl_events_EventDispatcher_ctor_3(void);

uint64_t * fl_net_SharedObject_ctor_4(uint64_t *argument1)
{
  fl_events_EventDispatcher_ctor_3();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec7ea0);
  argument1[0xb] = 0;
  Scaleform_String_ctor((uint64_t)(argument1 + 0xc));
  Scaleform_String_ctor((uint64_t)(argument1 + 0xd));
  return argument1;
}
}   // namespace f4m_1421c2df0

// @f4 0x1421c2e20
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::SharedObjectFlushStatus   as3_obj_net_sharedobjectflushstatus.cpp:57
namespace f4m_1421c2e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec80f0[];
void fl_Object_ctor(void*);

void* fl_net_SharedObjectFlushStatus_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec80f0;
    return apArg1;
}
}   // namespace f4m_1421c2e30

// @f4 0x1421c2e50
// Scaleform::GFx::AS3::Classes::fl_net::SharedObjectFlushStatus::SharedObjectFlushStatus   as3_obj_net_sharedobjectflushstatus.cpp:37
namespace f4m_1421c2e60 {
struct Object_1421c2e60
{
    const void* vtable;          
    uint8_t unk08[0x48];         
    const char* flushed;         
    const char* pending;         
};

void AS3_Class_ctor(Object_1421c2e60* object);

extern const char DAT_142ec8150;

Object_1421c2e60* fl_net_SharedObjectFlushStatus_ctor_2(Object_1421c2e60* object)
{
    AS3_Class_ctor(object);
    object->vtable = &DAT_142ec8150;
    object->flushed = "flushed";
    object->pending = "pending";
    return object;
}
}   // namespace f4m_1421c2e60

// @f4 0x1421c2eb0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::Socket   as3_obj_net_socket.cpp:1227
namespace f4m_1421c2ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec87b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_Socket_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec87b0;
    return apArg1;
}
}   // namespace f4m_1421c2ec0

// @f4 0x1421c2ee0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::Socket   as3_obj_net_socket.cpp:1205
namespace f4m_1421c2ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8730[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_Socket_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8730;
    return apArg1;
}
}   // namespace f4m_1421c2ef0

// @f4 0x1421c2f10
// Scaleform::GFx::AS3::Instances::fl_net::Socket::Socket   as3_obj_net_socket.cpp:131
namespace f4m_1421c2f20 {
// src: PC_PDB_2019 0x1421c2f20

// The instance vtable of this class, written by its constructor.
extern "C" const char DAT_142ec8690[];

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{

namespace fl_events
{

// ActionScript object that can carry event listeners; the members below it belong to its own
// base classes and are not touched here.
class EventDispatcher
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50

    explicit EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_net
{

// The AS3 Socket object. Its two settings are packed into the same 32-bit unit after the base.
class Socket : public fl_events::EventDispatcher
{
public:
    // ObjectEncodingValue: the default object encoding is AMF3, which is 3.
    enum { ObjectEncoding_AMF3 = 3 };
    // EndianValue: little endian is 0.
    enum { Endian_Little = 0 };

protected:
    explicit Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t);

    unsigned EncodingType : 3;   // 0x58
    unsigned EndianType : 2;
};

Socket::Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : fl_events::EventDispatcher(t)
{
    vfptr = DAT_142ec8690;
    EncodingType = ObjectEncoding_AMF3;
    EndianType = Endian_Little;
}

}

}

} } }
}   // namespace f4m_1421c2f20

// @f4 0x1421c2f40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::URLLoader   as3_obj_net_urlloader.cpp:269
namespace f4m_1421c2f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8aa0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_URLLoader_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec8aa0;
    return apArg1;
}
}   // namespace f4m_1421c2f50

// @f4 0x1421c2f70
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::URLLoader   as3_obj_net_urlloader.cpp:247
namespace f4m_1421c2f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8a20[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_net_URLLoader_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8a20;
    return apArg1;
}
}   // namespace f4m_1421c2f80

// @f4 0x1421c2fa0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::URLLoader   as3_obj_net_urlloader.cpp:54
namespace f4m_1421c2fb0 {
struct RefCounted_1421c2fb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct Inner_1421c2fb0
{
    uint8_t unk00[0x208];
    RefCounted_1421c2fb0* unk208;
};

struct Mid_1421c2fb0
{
    uint8_t unk00[0x10];
    Inner_1421c2fb0* unk10;
};

struct Outer_1421c2fb0
{
    uint8_t unk00[0x80];
    Mid_1421c2fb0* unk80;
};

struct Base_1421c2fb0
{
    uint8_t unk00[0x28];
    Outer_1421c2fb0* unk28;
};

struct Object_1421c2fb0
{
    void* vtable;               
    uint8_t unk08[0x50];
    uint64_t unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
    uint8_t unk70[0x10];
    RefCounted_1421c2fb0* unk80;
};

extern void* DAT_142ec8980;
extern const char DAT_142d1a378[];

void fl_events_EventDispatcher_ctor_3(Object_1421c2fb0* object);
void GFx_ASString_op_assign(RefCounted_1421c2fb0** slot, const char* name);

Object_1421c2fb0* fl_net_URLLoader_ctor_3(Object_1421c2fb0* object)
{
    fl_events_EventDispatcher_ctor_3(object);
    object->vtable = &DAT_142ec8980;
    object->unk58 = 0;
    object->unk60 = 0;
    object->unk68 = 0;

    Base_1421c2fb0* base = (Base_1421c2fb0*)object;
    Outer_1421c2fb0* outer = base->unk28;
    Mid_1421c2fb0* mid = outer->unk80;
    Inner_1421c2fb0* inner = mid->unk10;
    RefCounted_1421c2fb0* ref = (RefCounted_1421c2fb0*)((uint8_t*)inner->unk208 + 0x40);

    object->unk80 = ref;
    ++ref->unk18;

    GFx_ASString_op_assign(&object->unk80, DAT_142d1a378);
    return object;
}
}   // namespace f4m_1421c2fb0

// @f4 0x1421c3010
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::URLLoaderDataFormat   as3_obj_net_urlloaderdataformat.cpp:59
namespace f4m_1421c3020 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ce0[];
void fl_Object_ctor(void*);

void* fl_net_URLLoaderDataFormat_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec8ce0;
    return apArg1;
}
}   // namespace f4m_1421c3020

// @f4 0x1421c3040
// Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat::URLLoaderDataFormat   as3_obj_net_urlloaderdataformat.cpp:38
namespace f4m_1421c3050 {
extern uint8_t DAT_142d1a378[];
extern uint8_t DAT_142ec8d40[];
extern void AS3_Class_ctor(void);

uint64_t * fl_net_URLLoaderDataFormat_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec8d40);
  argument1[10] = (uint64_t)"binary";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142d1a378);
  argument1[0xc] = (uint64_t)"variables";
  return argument1;
}
}   // namespace f4m_1421c3050

// @f4 0x1421c3090
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:394
namespace f4m_1421c30a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec74c0[];
void fl_Object_ctor(void*);

void* fl_net_URLRequest_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec74c0;
    return apArg1;
}
}   // namespace f4m_1421c30a0

// @f4 0x1421c30c0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:372
namespace f4m_1421c30d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7440[];
void fl_Object_ctor_2(void*);

void* fl_net_URLRequest_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec7440;
    return apArg1;
}
}   // namespace f4m_1421c30d0

// @f4 0x1421c30f0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::URLRequest   as3_obj_net_urlrequest.cpp:94
namespace f4m_1421c3100 {
extern unsigned char DAT_142ec6b8c[];
extern unsigned char DAT_142ec73a0[];
__int64 AS3_VM_MakeArray(__int64, __int64);
void fl_Object_ctor_3();
__int64 GFx_ASStringManager_CreateStringNode(__int64, __int64);

__int64 fl_net_URLRequest_ctor_3(__int64 obj)
{
    __int64 value3;
    fl_Object_ctor_3();
    *(__int64*)obj = (__int64)DAT_142ec73a0;
    __int64 ptr = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x40) = ptr;
    *(int*)((char*)ptr + 0x18) += 1;
    *(int*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x50) = 0;
    __int64 value = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208);
    __int64 ptr2 = GFx_ASStringManager_CreateStringNode(value, (__int64)DAT_142ec6b8c);
    __int64 value2 = (__int64)&value3;
    *(__int64*)((char*)obj + 0x68) = ptr2;
    *(int*)((char*)ptr2 + 0x18) += 1;
    __int64 ptr3 = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x70) = ptr3;
    *(int*)((char*)ptr3 + 0x18) += 1;
    __int64 value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
    *(__int64*)((char*)obj + 0x78) = *(__int64*)AS3_VM_MakeArray(value4, value2);
    return obj;
}
}   // namespace f4m_1421c3100

// @f4 0x1421c31b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::URLRequestHeader   as3_obj_net_urlrequestheader.cpp:99
namespace f4m_1421c31c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec92c0[];
void fl_Object_ctor(void*);

void* fl_net_URLRequestHeader_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec92c0;
    return apArg1;
}
}   // namespace f4m_1421c31c0

// @f4 0x1421c31e0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::URLRequestHeader   as3_obj_net_urlrequestheader.cpp:77
namespace f4m_1421c31f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9240[];
void fl_Object_ctor_2(void*);

void* fl_net_URLRequestHeader_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec9240;
    return apArg1;
}
}   // namespace f4m_1421c31f0

// @f4 0x1421c3210
// Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader::URLRequestHeader   as3_obj_net_urlrequestheader.cpp:39
namespace f4m_1421c3220 {
struct RefCounted_1421c3220
{
    uint8_t unk00[0x18];
    int refCount;                 
};

struct Inner_1421c3220
{
    uint8_t unk00[0x10];
    uint8_t* unk10;               
};

struct Mid_1421c3220
{
    uint8_t unk00[0x10];
    Inner_1421c3220* unk10;       
};

struct Outer_1421c3220
{
    uint8_t unk00[0x80];
    Mid_1421c3220* unk80;         
};

struct Holder_1421c3220
{
    uint8_t unk00[0x208];
    uint8_t* unk208;              
};

struct Object_1421c3220
{
    void* vtable;                 
    uint8_t unk08[0x20];
    void* unk28;                  
    uint8_t unk30[0x10];
    RefCounted_1421c3220* unk40;  
    RefCounted_1421c3220* unk48;  
};

extern char DAT_142ec91a0;

void fl_Object_ctor_3(Object_1421c3220* self);

Object_1421c3220* fl_net_URLRequestHeader_ctor_3(Object_1421c3220* self)
{
    fl_Object_ctor_3(self);
    self->vtable = &DAT_142ec91a0;

    Outer_1421c3220* outer = (Outer_1421c3220*)self->unk28;
    Holder_1421c3220* holder = (Holder_1421c3220*)outer->unk80->unk10;
    RefCounted_1421c3220* first = (RefCounted_1421c3220*)(holder->unk208 + 0x40);
    self->unk40 = first;
    ++first->refCount;

    Outer_1421c3220* outer2 = (Outer_1421c3220*)self->unk28;
    Holder_1421c3220* holder2 = (Holder_1421c3220*)outer2->unk80->unk10;
    RefCounted_1421c3220* second = (RefCounted_1421c3220*)(holder2->unk208 + 0x40);
    self->unk48 = second;
    ++second->refCount;

    return self;
}
}   // namespace f4m_1421c3220

// @f4 0x1421c3280
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::URLRequestMethod   as3_obj_net_urlrequestmethod.cpp:65
namespace f4m_1421c3290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9320[];
void fl_Object_ctor(void*);

void* fl_net_URLRequestMethod_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec9320;
    return apArg1;
}
}   // namespace f4m_1421c3290

// @f4 0x1421c32b0
// Scaleform::GFx::AS3::Classes::fl_net::URLRequestMethod::URLRequestMethod   as3_obj_net_urlrequestmethod.cpp:41
namespace f4m_1421c32c0 {
extern uint8_t DAT_142e3eb88[];
extern uint8_t DAT_142ec6b8c[];
extern uint8_t DAT_142ec6b90[];
extern uint8_t DAT_142ec7250[];
extern uint8_t DAT_142ec9380[];
extern void AS3_Class_ctor(void);

uint64_t * fl_net_URLRequestMethod_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec9380);
  argument1[10] = (uint64_t)"DELETE";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ec6b8c);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142e3eb88);
  argument1[0xd] = (uint64_t)"OPTIONS";
  argument1[0xe] = reinterpret_cast<uint64_t>(DAT_142ec6b90);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142ec7250);
  return argument1;
}
}   // namespace f4m_1421c32c0

// @f4 0x1421c3320
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::URLStream   as3_obj_net_urlstream.cpp:95
namespace f4m_1421c3330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9450[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_URLStream_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec9450;
    return apArg1;
}
}   // namespace f4m_1421c3330

// @f4 0x1421c3350
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:233
namespace f4m_1421c3360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8c20[];
void fl_Object_ctor(void*);

void* fl_net_URLVariables_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142ec8c20;
    return apArg1;
}
}   // namespace f4m_1421c3360

// @f4 0x1421c3380
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:211
namespace f4m_1421c3390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ba0[];
void fl_Object_ctor_2(void*);

void* fl_net_URLVariables_ctor_2(Object* apArg1)
{
    fl_Object_ctor_2(apArg1);
    apArg1->m0 = DAT_142ec8ba0;
    return apArg1;
}
}   // namespace f4m_1421c3390

// @f4 0x1421c33b0
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::URLVariables   as3_obj_net_urlvariables.cpp:43
namespace f4m_1421c33c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8b00[];
void fl_Object_ctor_3(void*);

void* fl_net_URLVariables_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ec8b00;
    return apArg1;
}
}   // namespace f4m_1421c33c0

// @f4 0x1421c33e0
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::XMLSocket   as3_obj_net_xmlsocket.cpp:57
namespace f4m_1421c33f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec94b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_net_XMLSocket_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ec94b0;
    return apArg1;
}
}   // namespace f4m_1421c33f0

// @f4 0x1421c34e0
// Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::~DefArgs2<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>
namespace f4m_1421c34f0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c34f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c34f0
{
    Target_1421c34f0* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs2_dtor(Item_1421c34f0* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c34f0* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c34f0

// @f4 0x1421c3570
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString
namespace f4m_1421c3580 {
struct RefCounted_1421cb470;

struct RefCounted_1421c3580
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c3580
{
    uint32_t flags;                  
};

struct Holder_1421c3580
{
    RefCounted_1421c3580* first;     
    RefCounted_1421c3580* second;    
    FlagObject_1421c3580 flags;      
};

void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580* flags);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580* flags);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs3_dtor(Holder_1421c3580* holder)
{
    FlagObject_1421c3580* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            AS3_Value_ReleaseWeakRef(flagObject);
        else
            AS3_Value_ReleaseInternal(flagObject);
    }

    RefCounted_1421c3580* second = holder->second;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);

    RefCounted_1421c3580* first = holder->first;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c3580

// @f4 0x1421c3600
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>
namespace f4m_1421c3610 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3610
{
    Target_1421c3610* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs3_dtor_2(Item_1421c3610* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3610* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3610

// @f4 0x1421c36a0
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASS
namespace f4m_1421c36b0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c36b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c36b0
{
    uint32_t flags;                  
};

struct Holder_1421c36b0
{
    RefCounted_1421c36b0* first;     
    RefCounted_1421c36b0* second;    
    FlagObject_1421c36b0 flags;      
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor(Holder_1421c36b0* holder)
{
    FlagObject_1421c36b0* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)flagObject);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)flagObject);
    }

    RefCounted_1421c36b0* second = holder->second;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);

    RefCounted_1421c36b0* first = holder->first;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c36b0

// @f4 0x1421c3700
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>
namespace f4m_1421c3710 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3710
{
    Target_1421c3710* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor_2(Item_1421c3710* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3710* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3710

// @f4 0x1421c3750
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::~DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,lo
namespace f4m_1421c3760 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3760
{
    Target_1421c3760* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs5_dtor(Item_1421c3760* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3760* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3760

// @f4 0x1421c37a0
// Scaleform::Hash<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object *>,Scaleform::AllocatorGH<S   sf_hash.h:1284
namespace f4m_1421c37b0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c37b0

// @f4 0x1421c3810
// Scaleform::HashIdentity<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::Iden   sf_hash.h:1517
namespace f4m_1421c3820 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashIdentity_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3820

// @f4 0x1421c3880
// Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>::~HashNode<Scaleform::GFx::ASString,Sc
namespace f4m_1421c3890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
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

void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashNode_dtor(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        if ((((unsigned __int64)apArg1->m8) & 1) != 0)
        {
            apArg1->m8 = (Object2*)((uint8_t*)apArg1->m8 - 1);
        }
        else
        {
            if ((apArg1->m8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m8;
                apArg1->m8->m20 = apArg1->m8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
        return;
    }
}
}   // namespace f4m_1421c3890

// @f4 0x1421c38d0
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object *> >   sf_hash.h:919
namespace f4m_1421c38e0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c38e0

// @f4 0x1421c3940
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:202
namespace f4m_1421c3950 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3950

// @f4 0x1421c3a60
// Scaleform::HashUncached<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object *>,Scaleform::Alloc   sf_hash.h:1460
namespace f4m_1421c3a70 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashUncached_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3a70

// @f4 0x1421c3bf0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedO   as3_marshalling.h:2156
namespace f4m_1421c3c00 {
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

// src: PC_PDB_2019 0x1421c3c00
void target_1421c3c00(UnboxArgV0* self) {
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
}   // namespace f4m_1421c3c00

// @f4 0x1421c3d70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,unsigned long>::~UnboxArgV1<Scaleform::GFx::ASString,unsigned long>
namespace f4m_1421c3d80 {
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

void AS3_Value_AssignUnsafe_2(void* object, Counter** counter);
void GFx_ASStringNode_ReleaseNode(Counter* counter);

void AS3_UnboxArgV1_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        AS3_Value_AssignUnsafe_2(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace f4m_1421c3d80

// @f4 0x1421c3e60
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::~UnboxArgV2<Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>
namespace f4m_1421c3e70 {
struct RefCounted_1421cb470;

struct RefCountedItem_1421c3e70
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct OwnerObject_1421c3e70
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct TaskObject_1421c3e70
{
    RefCountedItem_1421c3e70* firstAt00;
    void* contextAt08;
    RefCountedItem_1421c3e70* secondAt10;
    uint8_t unk18[8];
    RefCountedItem_1421c3e70* itemAt20;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);
void AS3_Value_AssignUnsafe_2(void* context, void* data);

void AS3_UnboxArgV2_dtor(TaskObject_1421c3e70* task)
{
    RefCountedItem_1421c3e70* first = task->itemAt20;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);

    OwnerObject_1421c3e70* owner = (OwnerObject_1421c3e70*)task->firstAt00;
    if (owner->flagA8 == 0)
        AS3_Value_AssignUnsafe_2(task->contextAt08, &task->secondAt10);

    RefCountedItem_1421c3e70* second = task->secondAt10;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);
}
}   // namespace f4m_1421c3e70

// @f4 0x1421c3f10
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>::~UnboxArgV3<Sca
namespace f4m_1421c3f20 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

    ASString m_value;   // +0x20
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>
    UnboxArgV2Shape;

typedef Scaleform::GFx::AS3::UnboxArgV1<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&>
    UnboxArgV1Base;

// src: PC_PDB_2019 0x1421c3f20
extern "C" void AS3_UnboxArgV3_dtor(UnboxArgV2Shape* self)
{
    self->m_value.~ASString();
    static_cast<UnboxArgV1Base*>(self)->~UnboxArgV1();
}
}   // namespace f4m_1421c3f20

// @f4 0x1421c3f90
// Scaleform::GFx::AS3::ASSharedObjectLoader::~ASSharedObjectLoader
namespace f4m_1421c3fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void Scaleform_RefCountNTSImplCore_dtor(Object*);

void AS3_ASSharedObjectLoader_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m20);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_1421c3fa0

// @f4 0x1421c3fc0
// `Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl'::`4'::DataWriter::~DataWriter
namespace f4m_1421c3fd0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void f_4_DataWriter_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3fd0

// @f4 0x1421c4020
// Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher::~EventDispatcher
namespace f4m_1421c4030 {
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

struct __declspec(novtable) TraitsSub_1421c4030 : public Traits {
    virtual ~TraitsSub_1421c4030();
};

TraitsSub_1421c4030::~TraitsSub_1421c4030() {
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
}   // namespace f4m_1421c4030

// @f4 0x1421c4090
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::~FileFilter
namespace f4m_1421c40a0 {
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

struct __declspec(novtable) TraitsSub_1421c40a0 : public Traits {
    virtual ~TraitsSub_1421c40a0();
};

TraitsSub_1421c40a0::~TraitsSub_1421c40a0() {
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
}   // namespace f4m_1421c40a0

// @f4 0x1421c40f0
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::~FileReference
namespace f4m_1421c4100 {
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

struct __declspec(novtable) TraitsSub_1421c4100 : public Traits {
    virtual ~TraitsSub_1421c4100();
};

TraitsSub_1421c4100::~TraitsSub_1421c4100() {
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
}   // namespace f4m_1421c4100

// @f4 0x1421c4150
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::~FileReferenceList
namespace f4m_1421c4160 {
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

struct __declspec(novtable) TraitsSub_1421c4160 : public Traits {
    virtual ~TraitsSub_1421c4160();
};

TraitsSub_1421c4160::~TraitsSub_1421c4160() {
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
}   // namespace f4m_1421c4160

// @f4 0x1421c41b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::~IDynamicPropertyOutput
namespace f4m_1421c41c0 {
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

struct __declspec(novtable) TraitsSub_1421c41c0 : public Traits {
    virtual ~TraitsSub_1421c41c0();
};

TraitsSub_1421c41c0::~TraitsSub_1421c41c0() {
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
}   // namespace f4m_1421c41c0

// @f4 0x1421c4210
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::~IDynamicPropertyWriter
namespace f4m_1421c4220 {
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

struct __declspec(novtable) TraitsSub_1421c4220 : public Traits {
    virtual ~TraitsSub_1421c4220();
};

TraitsSub_1421c4220::~TraitsSub_1421c4220() {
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
}   // namespace f4m_1421c4220

// @f4 0x1421c4270
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::~LocalConnection
namespace f4m_1421c4280 {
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

struct __declspec(novtable) TraitsSub_1421c4280 : public Traits {
    virtual ~TraitsSub_1421c4280();
};

TraitsSub_1421c4280::~TraitsSub_1421c4280() {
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
}   // namespace f4m_1421c4280

// @f4 0x1421c42d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::~NetConnection
namespace f4m_1421c42e0 {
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

struct __declspec(novtable) TraitsSub_1421c42e0 : public Traits {
    virtual ~TraitsSub_1421c42e0();
};

TraitsSub_1421c42e0::~TraitsSub_1421c42e0() {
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
}   // namespace f4m_1421c42e0

// @f4 0x1421c4350
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::~ObjectEncoding
namespace f4m_1421c4360 {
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

struct __declspec(novtable) TraitsSub_1421c4360 : public Traits {
    virtual ~TraitsSub_1421c4360();
};

TraitsSub_1421c4360::~TraitsSub_1421c4360() {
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
}   // namespace f4m_1421c4360

// @f4 0x1421c43c0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::~Responder
namespace f4m_1421c43d0 {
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

struct __declspec(novtable) TraitsSub_1421c43d0 : public Traits {
    virtual ~TraitsSub_1421c43d0();
};

TraitsSub_1421c43d0::~TraitsSub_1421c43d0() {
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
}   // namespace f4m_1421c43d0

// @f4 0x1421c4420
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::~SharedObject
namespace f4m_1421c4430 {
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

struct __declspec(novtable) TraitsSub_1421c4430 : public Traits {
    virtual ~TraitsSub_1421c4430();
};

TraitsSub_1421c4430::~TraitsSub_1421c4430() {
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
}   // namespace f4m_1421c4430

// @f4 0x1421c4480
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::~SharedObject
namespace f4m_1421c4490 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_2(void*);

void fl_net_SharedObject_dtor(Object* apArg1)
{
    Scaleform_HashSetBase_dtor_2(&apArg1->m50);
    AS3_Class_dtor(apArg1);
}
}   // namespace f4m_1421c4490

// @f4 0x1421c44b0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject
namespace f4m_1421c44c0 {
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject (PC_PDB_2019 0x1421c44c0): the body is empty;
// the compiler-generated part releases LocalPath and Name (Scaleform::String, last reference frees the buffer
// through the global heap) and DataObj (SPtr<Object>: a dead weak reference only drops its low bit), then runs
// EventDispatcher's destructor.
namespace Scaleform
{

// The heap interface; only Free (virtual slot 0x60) is called. Q14: throw() on every callee keeps the exception
// frame away that the compiler would otherwise add to the destructor.
class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void Free(void* ptr) throw();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
// Q14: that round trip keeps the two decrements' -1 in a saved register across the first Free call (rbx, saved and
// never read once `lock dec` replaces the exchange-add), which leaves rdi for `this`, as in the original.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile int RefCount;
        char Data[1];

        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    union DataDescUnion
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<size_t>(HT_Mask));
        return u.pData;
    }

private:
    union
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };
};

namespace GFx
{
namespace AS3
{

template <int STAT>
class RefCountBaseGC
{
    void ReleaseInternal() const throw();

public:
    virtual void v0() {}
    void* pRCCRaw;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;

    void Release() const throw()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    // Q14: throw() keeps the exception frame away.
    ~SPtr() throw()
    {
        // A pointer with its low bit set is a weak reference to an object that is gone: drop the flag only.
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

namespace Instances
{

namespace fl
{
class Object : public RefCountBaseGC<328>
{
};
}

namespace fl_events
{
class EventDispatcher
{
public:
    virtual ~EventDispatcher() throw();

private:
    uint8_t pad00[0x50];
};
}

namespace fl_net
{
// Q14: the original's destructor stores no virtual table pointer of its own; novtable suppresses that store while
// the destructor stays virtual (the decorated name keeps its `U`).
class __declspec(novtable) SharedObject : public fl_events::EventDispatcher
{
public:
    virtual ~SharedObject() throw();

private:
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
};
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c44c0
Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject() throw()
{
}
}   // namespace f4m_1421c44c0

// @f4 0x1421c4550
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::~SharedObjectFlushStatus
namespace f4m_1421c4560 {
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

struct __declspec(novtable) TraitsSub_1421c4560 : public Traits {
    virtual ~TraitsSub_1421c4560();
};

TraitsSub_1421c4560::~TraitsSub_1421c4560() {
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
}   // namespace f4m_1421c4560

// @f4 0x1421c45d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::~Socket
namespace f4m_1421c45e0 {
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

struct __declspec(novtable) TraitsSub_1421c45e0 : public Traits {
    virtual ~TraitsSub_1421c45e0();
};

TraitsSub_1421c45e0::~TraitsSub_1421c45e0() {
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
}   // namespace f4m_1421c45e0

// @f4 0x1421c4650
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::~URLLoader
namespace f4m_1421c4660 {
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

struct __declspec(novtable) TraitsSub_1421c4660 : public Traits {
    virtual ~TraitsSub_1421c4660();
};

TraitsSub_1421c4660::~TraitsSub_1421c4660() {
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
}   // namespace f4m_1421c4660

// @f4 0x1421c46c0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::~URLLoader
namespace f4m_1421c46d0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c46d0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Object_1421c46d0
{
    uint8_t unk00[0x60];
    uint32_t flags;
    uint8_t unk64[0x1c];
    RefCounted_1421c46d0* ref;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void fl_events_EventDispatcher_dtor(Object_1421c46d0* object);

void fl_net_URLLoader_dtor(Object_1421c46d0* object)
{
    RefCounted_1421c46d0* ref = object->ref;
    if (--ref->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)ref);

    int32_t flags = object->flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&object->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&object->flags);
    }

    fl_events_EventDispatcher_dtor(object);
}
}   // namespace f4m_1421c46d0

// @f4 0x1421c4720
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::~URLLoaderDataFormat
namespace f4m_1421c4730 {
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

struct __declspec(novtable) TraitsSub_1421c4730 : public Traits {
    virtual ~TraitsSub_1421c4730();
};

TraitsSub_1421c4730::~TraitsSub_1421c4730() {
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
}   // namespace f4m_1421c4730

// @f4 0x1421c4790
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::~URLRequest
namespace f4m_1421c47a0 {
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

struct __declspec(novtable) TraitsSub_1421c47a0 : public Traits {
    virtual ~TraitsSub_1421c47a0();
};

TraitsSub_1421c47a0::~TraitsSub_1421c47a0() {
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
}   // namespace f4m_1421c47a0

// @f4 0x1421c4800
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::~URLRequest
namespace f4m_1421c4810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object5* m40;
    uint32_t m48;
    uint8_t pad4c[0x1c];
    Object4* m68;
    Object3* m70;
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void AS3_Value_ReleaseInternal(void*, unsigned int);
void AS3_Value_ReleaseWeakRef(void*, unsigned int);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_net_URLRequest_dtor(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m70;
    if (--apArg1->m70->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    void* value6 = apArg1->m68;
    if (--apArg1->m68->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value6);
    }
    unsigned int value8 = apArg1->m48;
    if ((int)(value8 & 0x1f) > 9)
    {
        if (((value8 >> 9) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&apArg1->m48, value8 >> 9);
        }
        else
        {
            AS3_Value_ReleaseInternal(&apArg1->m48, value8 >> 9);
        }
    }
    void* value11 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value11);
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_1421c4810

// @f4 0x1421c4890
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::~URLRequestHeader
namespace f4m_1421c48a0 {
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

struct __declspec(novtable) TraitsSub_1421c48a0 : public Traits {
    virtual ~TraitsSub_1421c48a0();
};

TraitsSub_1421c48a0::~TraitsSub_1421c48a0() {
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
}   // namespace f4m_1421c48a0

// @f4 0x1421c4900
// Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader::~URLRequestHeader
namespace f4m_1421c4910 {
// addr: 0x14216aae0
// src: FUN

struct ASStringNode_14216aae0
{
    char pad00[0x18];
    uint32_t refCount;
};

void GFx_ASStringNode_ReleaseNode(ASStringNode_14216aae0* node);

struct Holder_14216aae0
{
    char pad00[0x40];
    ASStringNode_14216aae0* second;
    ASStringNode_14216aae0* first;
};

void AS3_Instance_dtor(Holder_14216aae0* holder);

void fl_net_URLRequestHeader_dtor(Holder_14216aae0* holder)
{
    auto v1 = holder->first;
    if (--v1->refCount == 0)
    {
        GFx_ASStringNode_ReleaseNode(v1);
    }
    auto v2 = holder->second;
    if (--v2->refCount == 0)
    {
        GFx_ASStringNode_ReleaseNode(v2);
    }
    AS3_Instance_dtor(holder);
}
}   // namespace f4m_1421c4910

// @f4 0x1421c4940
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::~URLRequestMethod
namespace f4m_1421c4950 {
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

struct __declspec(novtable) TraitsSub_1421c4950 : public Traits {
    virtual ~TraitsSub_1421c4950();
};

TraitsSub_1421c4950::~TraitsSub_1421c4950() {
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
}   // namespace f4m_1421c4950

// @f4 0x1421c49b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::~URLStream
namespace f4m_1421c49c0 {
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

struct __declspec(novtable) TraitsSub_1421c49c0 : public Traits {
    virtual ~TraitsSub_1421c49c0();
};

TraitsSub_1421c49c0::~TraitsSub_1421c49c0() {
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
}   // namespace f4m_1421c49c0

// @f4 0x1421c4a10
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::~URLVariables
namespace f4m_1421c4a20 {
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

struct __declspec(novtable) TraitsSub_1421c4a20 : public Traits {
    virtual ~TraitsSub_1421c4a20();
};

TraitsSub_1421c4a20::~TraitsSub_1421c4a20() {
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
}   // namespace f4m_1421c4a20

// @f4 0x1421c4a90
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::~XMLSocket
namespace f4m_1421c4aa0 {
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

struct __declspec(novtable) TraitsSub_1421c4aa0 : public Traits {
    virtual ~TraitsSub_1421c4aa0();
};

TraitsSub_1421c4aa0::~TraitsSub_1421c4aa0() {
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
}   // namespace f4m_1421c4aa0

// @f4 0x1421c4b10
// Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>::operator=
namespace f4m_1421c4b20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void GFx_ASStringNode_ReleaseNode(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void AddRef() { ++RefCount; }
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

class ASString
{
public:
    void AssignNode(ASStringNode* p)
    {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
    ASString& operator=(const ASString& src)
    {
        AssignNode(src.pNode);
        return *this;
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor;

namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
};
}
}

void AS3_RefCountBaseGC_ReleaseInternal(void*);

template <class T>
class SPtr
{
public:
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject != 0)
            {
                other.pObject->RefCount = (other.pObject->RefCount + 1) & 0x8fbfffff;
            }
            if (pObject != 0)
            {
                if ((((unsigned __int64)pObject) & 1) != 0)
                {
                    pObject = (T*)((uint8_t*)pObject - 1);
                }
                else
                {
                    if ((pObject->RefCount & 0x3fffff) != 0)
                    {
                        T* old = pObject;
                        pObject->RefCount = pObject->RefCount - 1;
                        AS3_RefCountBaseGC_ReleaseInternal(old);
                    }
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    HashNode& operator=(const HashNode& __that);
    C First;
    U Second;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedObjectNode;

// src: PC_PDB_2019 0x1421c4b20
template <>
SharedObjectNode& SharedObjectNode::operator=(const SharedObjectNode& __that)
{
    First = __that.First;
    Second = __that.Second;
    return *this;
}
}
}   // namespace f4m_1421c4b20

// @f4 0x1421c4ba0
// Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>::operator=   sf_hash.h:1149
namespace f4m_1421c4bb0 {
struct AStringNode
{
    char pad0[0x18];
    unsigned int RefCount;
};

struct AString
{
    AStringNode* pNode;
};

struct SharedObject
{
    char pad0[0x20];
    unsigned int RefCount;
};

struct SharedObjectPtr
{
    SharedObject* pObject;
};

struct HashNode
{
    AString First;
    SharedObjectPtr Second;
};

struct NodeRef
{
    const AString* pFirst;
    const SharedObjectPtr* pSecond;
};

extern "C" void GFx_ASStringNode_ReleaseNode(AStringNode* node);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(SharedObject* object);

void Scaleform_HashNode_op_assign(HashNode* thisPtr, const NodeRef& src)
{
    AStringNode* pNode = src.pFirst->pNode;
    ++pNode->RefCount;

    AStringNode* oldNode = thisPtr->First.pNode;
    if (--oldNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(oldNode);
    thisPtr->First.pNode = pNode;

    const SharedObjectPtr* pSecond = src.pSecond;
    SharedObjectPtr* p_Second = &thisPtr->Second;
    if (pSecond != p_Second)
    {
        SharedObject* newObject = pSecond->pObject;
        if (newObject != nullptr)
            newObject->RefCount = (newObject->RefCount + 1) & 0x8FBFFFFFu;

        SharedObject* pObject = p_Second->pObject;
        if (pObject != nullptr)
        {
            if (((unsigned char)(size_t)pObject & 1) != 0)
            {
                p_Second->pObject = (SharedObject*)((char*)pObject - 1);
            }
            else
            {
                unsigned int RefCount = pObject->RefCount;
                if ((RefCount & 0x3FFFFFu) != 0)
                {
                    pObject->RefCount = RefCount - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(pObject);
                }
            }
        }
        p_Second->pObject = pSecond->pObject;
    }
}
}   // namespace f4m_1421c4bb0

// @f4 0x1421c4c30
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>::operator=   as3_abc_type.h:193
namespace f4m_1421c4c40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c4c40(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c4c40

// @f4 0x1421c4ca0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>::operator=   as3_abc_type.h:193
namespace f4m_1421c4cb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c4cb0(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c4cb0

// @f4 0x1421c4d10
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>::operator=   as3_abc_type.h:193
namespace f4m_1421c4d20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c4d20(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c4d20

// @f4 0x1421c4f80
// Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>::`scalar deleting destructor'
namespace f4m_1421c4f90 {
// src: PC_PDB_2019 0x1421c4f90

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char pad_[0x18];
    long refCount_;
    void ReleaseNode();
};

class ASString {
    ASStringNode* node_;
public:
    ~ASString() {
        ASStringNode* node = node_;
        if (--node->refCount_ == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned long refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
}
}

template <class T>
class SPtr {
    T* ptr_;
public:
    ~SPtr() {
        T* p = ptr_;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            ptr_ = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

} // namespace AS3

struct ASStringHashFunctor {};

template <class K, class V, class H>
class HashNode {
    K First;
    V Second;
public:
    ~HashNode() {}
};

} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::HashNode<
    Scaleform::GFx::ASString,
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASStringHashFunctor> Node;

extern "C" void* Scaleform_HashNode_scalar_deleting_destructor(Node* p, unsigned int flags) {
    p->~Node();
    if (flags & 1)
        operator delete(p);
    return p;
}
}   // namespace f4m_1421c4f90

// @f4 0x1421c4ff0
// Scaleform::RefCountBaseNTS<Scaleform::GFx::SharedObjectVisitor,2>::`scalar deleting destructor'
namespace f4m_1421c5000 {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5000

// @f4 0x1421c5030
// Scaleform::GFx::AS3::ASSharedObjectLoader::`scalar deleting destructor'
namespace f4m_1421c5040 {
struct Manager_1421c5040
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
    virtual void unk60(void* arg);
};

extern Manager_1421c5040* Scaleform_Memory_pGlobalHeap;

struct TargetObject_1421c5040
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    void* unk20;        
};

void Scaleform_RefCountNTSImplCore_dtor(TargetObject_1421c5040* obj);

TargetObject_1421c5040* AS3_ASSharedObjectLoader_scalar_deleting_destructor(TargetObject_1421c5040* obj, uint32_t flag)
{
    void* child = obj->unk20;
    if (child)
        Scaleform_Memory_pGlobalHeap->unk60(child);

    Scaleform_RefCountNTSImplCore_dtor(obj);

    if ((uint8_t)flag & 1)
        Scaleform_Memory_pGlobalHeap->unk60(obj);

    return obj;
}
}   // namespace f4m_1421c5040

// @f4 0x1421c5090
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileFilter::`scalar deleting destructor'
namespace f4m_1421c50a0 {
// src: PC_PDB_2019 0x1421c50a0

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(const void* obj);
extern "C" void AS3_Traits_dtor(void* obj);

struct ScaleformMemoryHeap {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern "C" ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScaleformRefCountBaseGC {
    uint8_t pad00[0x20];
    uint32_t refCount;
};

struct ScaleformFileFilterClassTraits {
    uint8_t pad00[0xC8];
    ScaleformRefCountBaseGC* instanceTraits;
};

extern "C" void* fl_net_FileFilter_scalar_deleting_destructor(ScaleformFileFilterClassTraits* self, unsigned int flags) {
    ScaleformRefCountBaseGC* ptr = self->instanceTraits;
    if (ptr) {
        uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
        if (raw & 1) {
            self->instanceTraits = reinterpret_cast<ScaleformRefCountBaseGC*>(raw - 1);
        } else {
            uint32_t rc = ptr->refCount;
            if ((rc & 0x3FFFFFu) != 0) {
                ptr->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(ptr);
            }
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_1421c50a0

// @f4 0x1421c5170
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::`scalar deleting destructor'
namespace f4m_1421c5180 {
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

Traits* target_1421c5180(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5180

// @f4 0x1421c51e0
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::`scalar deleting destructor'
namespace f4m_1421c51f0 {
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

Traits* target_1421c51f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c51f0

// @f4 0x1421c5250
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::`scalar deleting destructor'
namespace f4m_1421c5260 {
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

Traits* target_1421c5260(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5260

// @f4 0x1421c52c0
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::`scalar deleting destructor'
namespace f4m_1421c52d0 {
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

Traits* target_1421c52d0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c52d0

// @f4 0x1421c5330
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::`scalar deleting destructor'
namespace f4m_1421c5340 {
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

Traits* target_1421c5340(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5340

// @f4 0x1421c53a0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::`scalar deleting destructor'
namespace f4m_1421c53b0 {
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

void* fl_net_NetConnection_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c53b0

// @f4 0x1421c53e0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::`scalar deleting destructor'
namespace f4m_1421c53f0 {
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

void* fl_net_NetConnection_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c53f0

// @f4 0x1421c5420
// Scaleform::GFx::AS3::ClassTraits::fl_net::ObjectEncoding::`scalar deleting destructor'
namespace f4m_1421c5430 {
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

Traits* target_1421c5430(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5430

// @f4 0x1421c5490
// Scaleform::GFx::AS3::Classes::fl_net::ObjectEncoding::`scalar deleting destructor'
namespace f4m_1421c54a0 {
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

void* fl_net_ObjectEncoding_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c54a0

// @f4 0x1421c54d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::Responder::`scalar deleting destructor'
namespace f4m_1421c54e0 {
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

Traits* target_1421c54e0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c54e0

// @f4 0x1421c5540
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c5550 {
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

Traits* target_1421c5550(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5550

// @f4 0x1421c55b0
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c55c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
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
void AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_2(void*, int);

void* fl_net_SharedObject_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor_2(&apArg1->m50, apArg2);
    AS3_Class_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c55c0

// @f4 0x1421c5600
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c5610 {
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

void* fl_net_SharedObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5610

// @f4 0x1421c5640
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::`scalar deleting destructor'
namespace f4m_1421c5650 {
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
void fl_net_SharedObject_dtor_2(void*, int);

void* fl_net_SharedObject_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    fl_net_SharedObject_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5650

// @f4 0x1421c5680
// Scaleform::GFx::AS3::ClassTraits::fl_net::SharedObjectFlushStatus::`scalar deleting destructor'
namespace f4m_1421c5690 {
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

Traits* target_1421c5690(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5690

// @f4 0x1421c56f0
// Scaleform::GFx::AS3::Classes::fl_net::SharedObjectFlushStatus::`scalar deleting destructor'
namespace f4m_1421c5700 {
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

void* fl_net_SharedObjectFlushStatus_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5700

// @f4 0x1421c5730
// Scaleform::GFx::SharedObjectVisitor::`scalar deleting destructor'
namespace f4m_1421c5740 {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* GFx_SharedObjectVisitor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5740

// @f4 0x1421c5770
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::`scalar deleting destructor'
namespace f4m_1421c5780 {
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

Traits* target_1421c5780(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5780

// @f4 0x1421c57e0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::`scalar deleting destructor'
namespace f4m_1421c57f0 {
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

void* fl_net_Socket_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c57f0

// @f4 0x1421c5820
// Scaleform::GFx::AS3::Instances::fl_net::Socket::`scalar deleting destructor'
namespace f4m_1421c5830 {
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

void* fl_net_Socket_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5830

// @f4 0x1421c5860
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::`scalar deleting destructor'
namespace f4m_1421c5870 {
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

Traits* target_1421c5870(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5870

// @f4 0x1421c58d0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::`scalar deleting destructor'
namespace f4m_1421c58e0 {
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

void* fl_net_URLLoader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c58e0

// @f4 0x1421c5910
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::`scalar deleting destructor'
namespace f4m_1421c5920 {
struct FlagObject_1421c3580;
struct Manager_1421c5040;
struct Object_1421c46d0;
struct RefCounted_1421cb470;

struct Object_1421c5920;

struct Manager_1421c5920 {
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
    virtual void unk60(Object_1421c5920* object);
};

struct RefCounted_1421c5920 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Object_1421c5920 {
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
    uint32_t unk64;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    RefCounted_1421c5920* holder;   
};

extern Manager_1421c5040* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void fl_events_EventDispatcher_dtor(Object_1421c46d0*);

Object_1421c5920* fl_net_URLLoader_scalar_deleting_destructor_2(Object_1421c5920* object, int release)
{
    RefCounted_1421c5920* holder = object->holder;
    if (--holder->refCount == 0)
        GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_1421cb470*>(holder));

    uint32_t flags = object->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            AS3_Value_ReleaseWeakRef(reinterpret_cast<FlagObject_1421c3580*>(&object->flags));
        else
            AS3_Value_ReleaseInternal(reinterpret_cast<FlagObject_1421c3580*>(&object->flags));
    }

    fl_events_EventDispatcher_dtor(reinterpret_cast<Object_1421c46d0*>(object));

    if (release & 1)
    {
        Manager_1421c5920* manager = (*reinterpret_cast<Manager_1421c5920**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_1421c5920

// @f4 0x1421c5990
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoaderDataFormat::`scalar deleting destructor'
namespace f4m_1421c59a0 {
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

Traits* target_1421c59a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c59a0

// @f4 0x1421c5a00
// Scaleform::GFx::AS3::Classes::fl_net::URLLoaderDataFormat::`scalar deleting destructor'
namespace f4m_1421c5a10 {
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

void* fl_net_URLLoaderDataFormat_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5a10

// @f4 0x1421c5a40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5a50 {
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

Traits* target_1421c5a50(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5a50

// @f4 0x1421c5ab0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5ac0 {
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

void* fl_net_URLRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5ac0

// @f4 0x1421c5af0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::`scalar deleting destructor'
namespace f4m_1421c5b00 {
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
void fl_net_URLRequest_dtor(void*, int);

void* fl_net_URLRequest_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_net_URLRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5b00

// @f4 0x1421c5b30
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::`scalar deleting destructor'
namespace f4m_1421c5b40 {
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

Traits* target_1421c5b40(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5b40

// @f4 0x1421c5ba0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::`scalar deleting destructor'
namespace f4m_1421c5bb0 {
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

void* fl_net_URLRequestHeader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5bb0

// @f4 0x1421c5be0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader::`scalar deleting destructor'
namespace f4m_1421c5bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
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
void AS3_Instance_dtor(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void* fl_net_URLRequestHeader_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    void* value = apArg1->m48;
    if (--apArg1->m48->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    void* value3 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value3);
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5bf0

// @f4 0x1421c5c40
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestMethod::`scalar deleting destructor'
namespace f4m_1421c5c50 {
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

Traits* target_1421c5c50(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5c50

// @f4 0x1421c5cb0
// Scaleform::GFx::AS3::Classes::fl_net::URLRequestMethod::`scalar deleting destructor'
namespace f4m_1421c5cc0 {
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

void* fl_net_URLRequestMethod_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5cc0

// @f4 0x1421c5d60
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5d70 {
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

Traits* target_1421c5d70(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5d70

// @f4 0x1421c5dd0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5de0 {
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

void* fl_net_URLVariables_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5de0

// @f4 0x1421c5e10
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::`scalar deleting destructor'
namespace f4m_1421c5e20 {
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

void* fl_net_URLVariables_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421c5e20

// @f4 0x1421c5e50
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::`scalar deleting destructor'
namespace f4m_1421c5e60 {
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

Traits* target_1421c5e60(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1421c5e60

// @f4 0x1421c5fb0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::AS3Constructor   as3_obj_net_urlloader.cpp:97
namespace f4m_1421c5fc0 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLower;
    class ASStringManager* pManager;
    unsigned long RefCount;  // src: reference count used by ASString

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* text, size_t length, unsigned long flags);
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
namespace Instances
{
namespace fl
{
class Namespace;
class XMLList;
}
}

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    typedef RefCountCollector<Stat> Collector;
    typedef void (*ChildVisitor)(Collector*, const RefCountBaseGC**);

    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC(Collector*, ChildVisitor) const;
    virtual void Finalize_GC();

    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    Collector* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    mutable unsigned int RefCount;
    unsigned int CollectorFlags;
};

typedef RefCountBaseGC<328> GcObject;

// src: PC_PDB_2019 0x1421c5fc0
class Value
{
public:
    Value() : Flags(0) { Bonus.Raw = 0; }
    explicit Value(const ASString&);
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    bool IsNullOrUndefined() const
    {
        return GetKind() == kUndefined || IsNull();
    }

private:
    enum Kind
    {
        kUndefined = 0,
        kLastPrimitive = 9,
        kObject = 10,
        kFirstNullableObject = 12,
        kLastNullableObject = 15
    };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsNull() const
    {
        const Kind kind = GetKind();
        return (kind >= kFirstNullableObject && kind <= kLastNullableObject || kind == kObject)
               && value.VS.pObject == 0;
    }
    bool IsRefCounted() const { return GetKind() > kLastPrimitive; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra
    {
        uintptr_t Raw;
    } Bonus;
    union VU
    {
        struct
        {
            GcObject* pObject;
            GcObject* pClosure;
        } VS;
        double Number;
    } value;
};

class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    void Release()
    {
        Name.Release();
        Ns.Release();
    }

private:
    // src: namespace reference and tag observed in cleanup
    class NamespaceRef
    {
    public:
        void Release()
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<GcObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
        }

    private:
        GcObject* pObject;
    };

    unsigned int Kind;
    NamespaceRef Ns;
    Value Name;
};

class CheckResult
{
public:
    explicit CheckResult(bool result);

private:
    bool Result;
};

class StringManager
{
public:
    ASStringManager& GetManager() const { return *pManager; }

private:
    ASStringNode* Builtins[65];  // src: built-in string manager specialization
    ASStringManager* pManager;
};

// src: VM accessors and the namespace used for public property lookup
class VM
{
public:
    virtual ~VM();

    MemoryHeap* pHeap;
    StringManager* pStringManager;
    class FlashUI* pUI;
    RefCountCollector<328>* pGC;
    class VMAppDomain* pSystemDomain;
    class VMAppDomain* pCurrentDomain;
    class VMFile* pCurrentFile;
    class CallFrame* pCurrentFrame;
    Value Exception;
    Value GlobalObject;
    Value DefaultXMLNamespace;
    class OpStack* pOpStack;
    class ScopeStack* pScopeStack;
    class RegisterFile* pRegisterFile;
    class VMAppDomain* pFrameDomain;
    class ClassesClass* pClassClass;
    class ClassesFunction* pClassFunction;
    class ClassesString* pClassString;
    class InstanceTraitsClass* pITraitsClass;
    class InstanceTraitsObject* pITraitsObject;
    class InstanceTraitsFunction* pITraitsFunction;
    class InstanceTraitsString* pITraitsString;
    class InstanceTraitsNamespace* pITraitsNamespace;
    class InstanceTraitsNumber* pITraitsNumber;
    class InstanceTraitsBoolean* pITraitsBoolean;
    class InstanceTraitsSInt* pITraitsSInt;
    class InstanceTraitsUInt* pITraitsUInt;
    class InstanceTraitsNull* pITraitsNull;
    class InstanceTraitsVoid* pITraitsVoid;
    class InstanceTraitsArray* pITraitsArray;
    class InstanceTraitsDomain* pITraitsDomain;
    class VectorTraits* pITraitsVectorSInt;
    class VectorTraits* pITraitsVectorNumber;
    class VectorTraits* pITraitsVectorString;
    class VectorTraits* pITraitsVectorUInt;
    class NamespaceSet* pNamespaces;
    class Class* pClassUInt;
    class Class* pClassVectorUInt;
    class VTable* pCurrentVTable;
    class NamespaceSet* pNamespacePool;
    class ExceptionTable* pExceptionTable;
    class GlobalObjectScript* pGlobalObject;
    Instances::fl::Namespace* pVectorNamespace;
    Instances::fl::Namespace* pPublicNamespace;
};

// src: Traits accessors and the VM link used by Object
class Traits : public GcObject
{
public:
    Traits* pParent;
    class VTable* pVTable;
    class Class* pConstructor;
    class Slots* pSlots;
    class VMAppDomain* pAppDomain;
    class VMAbcFile* pFile;
    class ScopeStack* pStoredScopeStack;
    size_t FirstOwnSlot;
    unsigned int MemSize;
    unsigned int TraitsFlags;
    const class TypeInfo* pTypeInfo;
    class GlobalObjectScript* pGlobalObject;
    VM* pVM;
};

class SlotInfo
{
public:
    enum Attribute : unsigned int;
};

class Object : public GcObject
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    virtual void Call(const Value& receiver, Value& result, unsigned int argc, const Value* argv);
    virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, SlotInfo::Attribute attrs);
    virtual bool HasProperty(const Multiname& name, bool inherited);
    virtual CheckResult GetProperty(const Multiname& name, Value& result);
    virtual CheckResult SetProperty(const Multiname& name, const Value& value);
    virtual CheckResult DeleteProperty(const Multiname& name);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned int argc, const Value* argv);

protected:
    Traits* pTraits;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public Object {};
}

namespace fl_net
{
class URLLoader : public fl_events::EventDispatcher
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421c5fc0
void URLLoader::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
        return;

    if (argv[0].IsNullOrUndefined())
        return;

    VM& vm = *pTraits->pVM;
    Value result;
    ASString name(vm.pStringManager->GetManager().CreateConstStringNode("load", 4, 0));
    Value nameValue(name);
    Multiname prop_name(*vm.pPublicNamespace, nameValue);
    nameValue.Release();
    name.Release();
    ExecutePropertyUnsafe(prop_name, result, argc, argv);
    prop_name.Release();
    result.Release();
}
}
}
}
}
}
}   // namespace f4m_1421c5fc0

// @f4 0x1421c6160
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::AS3Constructor   as3_obj_net_urlrequest.cpp:293
namespace f4m_1421c6170 {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
	unsigned char m_data[8];
};

namespace AS3
{

class CheckResult
{
public:
	CheckResult(bool result);
	~CheckResult()
	{
	}
	void DoNotCheck() const
	{
	}

private:
	bool Result;
};

class Value
{
public:
	CheckResult Convert2String(ASString& result) const;
};

namespace Instances
{
namespace fl_net
{

class URLRequest
{
public:
	virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
	unsigned char m_head[0x38];
	ASString m_url;
};

// src: PC_PDB_2019 0x1421c6170
void URLRequest::AS3Constructor(unsigned int argc, const Value* argv)
{
	if (argc < 1)
		return;
	argv[0].Convert2String(m_url).DoNotCheck();
}

}
}
}
}
}
}   // namespace f4m_1421c6170

// @f4 0x1421c6190
// Scaleform::GFx::AS3::Instances::fl_net::URLRequestHeader::AS3Constructor   as3_obj_net_urlrequestheader.cpp:47
namespace f4m_1421c61a0 {
struct Source_1421c61a0
{
    uint8_t unk00[0x40];
    uint32_t field40;   
    uint32_t field44;   
    uint32_t field48;   
    uint32_t field4c;   
};

struct Dest_1421c61a0
{
    uint8_t unk00[0x20];
    uint8_t unk20[0x20];
};

void AS3_Value_Convert2String(Dest_1421c61a0* dest, uint32_t* unused, uint32_t* source);

void fl_net_URLRequestHeader_AS3Constructor(Source_1421c61a0* source, uint32_t count, Dest_1421c61a0* dest)
{
    if (count < 1)
        return;

    uint32_t unused;
    AS3_Value_Convert2String(dest, &unused, &source->field40);

    if (count >= 2)
        AS3_Value_Convert2String((Dest_1421c61a0*)((uint8_t*)dest + 0x20), &unused, &source->field48);
}
}   // namespace f4m_1421c61a0

// @f4 0x1421c62a0
// Scaleform::Hash<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object *>,Scaleform::AllocatorGH<S   sf_hash.h:1300
namespace f4m_1421c62b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_HashSetBase_add(void*, void*, void*, void*);

void Scaleform_Hash_Add(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    void* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_add(apArg1, apArg1, &tmp, value);
}
}   // namespace f4m_1421c62b0

// @f4 0x1421c62d0
// Scaleform::Hash<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor,Scaleform::AllocatorLH<Scaleform::GFx::ASSt   sf_hash.h:1300
namespace f4m_1421c62e0 {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t HashFlags;   // 1c
};
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor {
    size_t operator()(const ASString& str) const { return str.GetHash(); }
};
namespace AS3 {
template <class T>
class SPtr {
public:
    T* pObject;
};
namespace Instances { namespace fl_net {
class SharedObject;
}}
}
}

template <class T, int SID>
struct AllocatorLH {
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) {
            pSecond = &s;
            pFirst = &f;
        }
        const C* pFirst;
        const U* pSecond;
    };
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };
    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    template <class, class, class, class, class, class, class>
    friend class Hash;
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, size_t hashValue);
    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    void Add(const C& key, const U& value);
    Container mHash;
};
}

typedef Scaleform::GFx::ASString SFString;
typedef Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> SharedObjectPtr;
typedef Scaleform::HashNode<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor> SharedObjectNode;
typedef Scaleform::AllocatorLH<SFString, 324> SharedObjectAllocator;
typedef Scaleform::HashsetNodeEntry<SharedObjectNode, SharedObjectNode::NodeHashF> SharedObjectEntry;
typedef Scaleform::HashSet<SharedObjectNode, SharedObjectNode::NodeHashF, SharedObjectNode::NodeAltHashF, SharedObjectAllocator, SharedObjectEntry> SharedObjectSet;

// src: PC_PDB_2019 0x1421c62e0
template <>
void Scaleform::Hash<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor, SharedObjectAllocator, SharedObjectNode, SharedObjectEntry, SharedObjectSet>::Add(const SFString& key, const SharedObjectPtr& value) {
    SharedObjectNode::NodeRef e(key, value);
    mHash.add(this, e, Scaleform::GFx::ASStringHashFunctor()(key));
}
}   // namespace f4m_1421c62e0

// @f4 0x1421c6790
// Scaleform::GFx::AS3::ASSharedObjectLoader::Begin   as3_obj_net_sharedobject.cpp:65
namespace f4m_1421c67a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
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
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct Memory
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
struct AllocatorBaseGH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Stat>
struct AllocatorGH : AllocatorBaseGH<Stat> {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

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
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

namespace GFx {

class SharedObjectVisitor
{
public:
    virtual ~SharedObjectVisitor();
    virtual void Begin() = 0;
    char pad08[8];
};

namespace AS3 {

class VM;

namespace Instances { namespace fl { class Object; } }

class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    virtual void Begin();

    VM* pVM;                                                                                 // 0x10
    Instances::fl::Object* pData;                                                            // 0x18
    ArrayData<Instances::fl::Object*, AllocatorGH<Instances::fl::Object*, 2>, ArrayDefaultPolicy> ObjectStack;   // 0x20
    bool bArrayIsTop;                                                                        // 0x38
};

// src: PC_PDB_2019 0x1421c67a0
void ASSharedObjectLoader::Begin()
{
    ObjectStack.Clear();
    ObjectStack.PushBack(pData);
}

}
}
}
}   // namespace f4m_1421c67a0

// @f4 0x1421c6800
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:414
namespace f4m_1421c6810 {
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
}   // namespace f4m_1421c6810

// @f4 0x1421c6850
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:414
namespace f4m_1421c6860 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_2(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_2(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_2(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_2(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421c6860

// @f4 0x1421c68a0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_1421c68b0 {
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
}   // namespace f4m_1421c68b0

// @f4 0x1421c6900
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:236
namespace f4m_1421c6910 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c6910

// @f4 0x1421c6a30
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform:   sf_hash.h:1209
namespace f4m_1421c6a40 {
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
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor {};

namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
} }

} }

template <class K, class V, class H>
struct HashNode
{
    struct NodeHashF {};
    K First;
    V Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    void Clear() throw();
    int64_t NextInChain;
    C Value;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedNode;

// src: PC_PDB_2019 0x1421c6a40
template <>
void HashsetNodeEntry<SharedNode, SharedNode::NodeHashF>::Clear() throw()
{
    Value.Second.~SPtr();
    Value.First.~ASString();
    NextInChain = -2;
}

}
}   // namespace f4m_1421c6a40

// @f4 0x1421c6a90
// Scaleform::ConstructorMov<Scaleform::GFx::AS3::Instances::fl::Object *>::Construct   sf_allocator.h:326
namespace f4m_1421c6aa0 {
namespace Scaleform {

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void Construct(void* p, T const& source)
    {
        if (p)
            *static_cast<T*>(p) = source;
    }
};

// src: PC_PDB_2019 0x1421c6aa0
template struct ConstructorMov<GFx::AS3::Instances::fl::Object*>;

}
}   // namespace f4m_1421c6aa0

// @f4 0x1421c6aa0
// Scaleform::ConstructorMov<Scaleform::GFx::AS3::Instances::fl::Object *>::ConstructArray   sf_allocator.h:338
namespace f4m_1421c6ab0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_ConstructArray() {
}
}   // namespace f4m_1421c6ab0

// @f4 0x1421c6ab0
// Scaleform::GFx::AS3::VM::ConstructBuiltinValue   as3_vm.h:2411
namespace f4m_1421c6ac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value {
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsNull() const {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && value == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    uint32_t Flags; // +0x00
    void* Bonus;    // +0x08
    void* value;    // +0x10
    void* unk18;    // +0x18
};

class VMAppDomain;

class VM {
public:
    CheckResult ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv);
    bool IsException() const { return HandleException; }

private:
    bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, const Value* argv,
                   bool extCall);

public:
    const void* const* vtable;   // +0x000
    bool Initialized;            // +0x008
    bool InDestructor;           // +0x009
    bool LoadingAbcFile;         // +0x00A
    void* StringManagerRef;      // +0x010
    void* GC;                    // +0x018
    void* UI;                    // +0x020
    int InInitializer;           // +0x028
    void* MHeap;                 // +0x030
    void* XMLSupport_;           // +0x038
    void* OpStack[4];            // +0x040
    void* RegisterFile[5];       // +0x060
    void* ScopeStack[4];         // +0x088
    bool HandleException;        // +0x0A8
    Value ExceptionObj;          // +0x0B0
    void* GlobalObjects[3];      // +0x0D0
    void* CallStack[22];         // +0x0E8
    VMAppDomain* SystemDomain;   // +0x198
    VMAppDomain* CurrentDomain;  // +0x1A0
};

// Constructs a builtin class instance by name in the current domain and reports whether a value came back.
CheckResult VM::ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv)
// src: PC_PDB_2019 0x1421c6ac0
{
    Construct(gname, *CurrentDomain, v, argc, argv, true);
    return CheckResult(!IsException() && !v.IsNullOrUndefined());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c6ac0

// @f4 0x1421c6be0
// Scaleform::GFx::AS3::ASSharedObjectLoader::End   as3_obj_net_sharedobject.cpp:228
namespace f4m_1421c6bf0 {
// Empty stub: returns immediately without touching any state.
void AS3_ASSharedObjectLoader_End() {
}
}   // namespace f4m_1421c6bf0

// @f4 0x1421c6bf0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteCloseEvent   as3_obj_net_socket.cpp:1061
namespace f4m_1421c6c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct RefNode;
struct Event;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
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

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Event
{
    uint8_t pad0[0x20];
    int refCount;
    uint8_t pad24[0x2c];
    void* target;
};

void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* AS3_SPtr_SetPtr(void*, Object*);
RefNode* GFx_ASStringManager_CreateConstStringNode(void*, void*, int, int);
void* GFx_ASStringNode_ReleaseNode(void*);
void* fl_events_EventDispatcher_CreateEventObject(Object*, void*, void*, int, unsigned char);
void* fl_events_EventDispatcher_DispatchSingleEvent(Object*, void*, int);
unsigned char fl_events_EventDispatcher_HasEventHandler(Object*, void*, int);

static inline void ReleaseEventIfNeeded(Event* evt)
{
    if (((uintptr_t)evt & 1) != 0)
        return;
    int count = evt->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    evt->refCount = count - 1;
    AS3_RefCountBaseGC_ReleaseInternal(evt);
}

static inline void ReleaseName(RefNode* node)
{
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

void fl_net_Socket_ExecuteCloseEvent(Object* apArg1)
{
    Object2* base;
    base = apArg1->m28;
    int flags;
    flags = 0;
    auto t2 = base->m80->m10->m208;
    RefNode* evtName = (RefNode*)GFx_ASStringManager_CreateConstStringNode(t2, "close", 5, flags);
    ++evtName->refCount;

    if (fl_events_EventDispatcher_HasEventHandler(apArg1, &evtName, 0) != 0)
    {
        Event* efe;
        fl_events_EventDispatcher_CreateEventObject(apArg1, &efe, &evtName, 0, 0);
        auto t1 = (uint8_t*)efe;
        AS3_SPtr_SetPtr(t1 + 0x50, apArg1);
        fl_events_EventDispatcher_DispatchSingleEvent(apArg1, efe, 0);
        if (efe != 0)
            ReleaseEventIfNeeded(efe);
    }

    ReleaseName(evtName);
}
}   // namespace f4m_1421c6c00

// @f4 0x1421c6cc0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteCompleteEvent   as3_obj_net_urlloader.cpp:153
namespace f4m_1421c6cd0 {
void AS3_RefCountBaseGC_ReleaseInternal(__int64);          // ReleaseInternal
void AS3_SPtr_SetPtr(__int64, __int64); // SPtr<Object>::SetPtr
void GFx_ASStringNode_ReleaseNode(__int64);          // ASStringNode::ReleaseNode
void fl_events_EventDispatcher_CreateEventObject(__int64, __int64, __int64, bool, bool);
void fl_events_EventDispatcher_DispatchSingleEvent(__int64, __int64, bool);
bool fl_events_EventDispatcher_HasEventHandler(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1421c6cd0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (fl_events_EventDispatcher_HasEventHandler((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        fl_events_EventDispatcher_CreateEventObject((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        AS3_SPtr_SetPtr((__int64)&efe.pObject->Target, (__int64)this);
        fl_events_EventDispatcher_DispatchSingleEvent((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c6cd0

// @f4 0x1421c6d70
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent   as3_obj_net_socket.cpp:1073
namespace f4m_1421c6d80 {
// src: PC_PDB_2019 0x1421c6d80

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* node_;
    ~ASString() throw() {
        ASStringNode* n = node_;
        if (--n->RefCount == 0)
            n->ReleaseNode();
    }
};

struct ASStringManager {
    char pad0[0x200];
    ASStringNode* pDummy;
    ASStringNode* CreateConstStringNode(const char* p, unsigned __int64 len, unsigned long flags) throw();
};

struct StrChain3 {
    char pad3[0x208];
    ASStringManager* pMgr; // +0x208
};
struct StrChain2 {
    char pad2[0x10];
    StrChain3* p3; // +0x10
};
struct StrChain1 {
    char pad1[0x80];
    StrChain2* p2; // +0x80
};

namespace AS3 {

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x28];
    StrChain1* pChain1; // +0x28
};
} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p) throw();
    ~SPtr() throw();
};

namespace Instances {
namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object {
public:
    bool HasEventHandler(const ASString& name, bool b) const throw();
    SPtr<Event> CreateEventObject(const ASString& name, bool b1, bool b2) throw();
protected:
    bool DispatchSingleEvent(Event* pEvent, bool b) throw();
};

} // namespace fl_events
} // namespace Instances

template <unsigned int N>
class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned long RefCount; // +0x20
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_events {
class Event : public RefCountBaseGC<328> {
};
} // namespace fl_events
} // namespace Instances

template <class T>
SPtr<T>::~SPtr() throw() {
    T* p = pObject;
    if (!p)
        return;
    if ((uintptr_t)p & 1)
        return;
    if (p->RefCount & 0x3fffff)
    {
        --p->RefCount;
        p->ReleaseInternal();
    }
}

namespace Instances {
namespace fl_net {

class Socket : public Instances::fl_events::EventDispatcher {
public:
    void ExecuteConnectEvent();
};

} // namespace fl_net
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent()
{
    ASString evtName;
    StrChain1* c1 = pChain1;
    StrChain2* c2 = c1->p2;
    StrChain3* c3 = c2->p3;
    ASStringManager* mgr = c3->pMgr;
    evtName.node_ = mgr->CreateConstStringNode("connect", 7, 0);
    ++evtName.node_->RefCount;

    if (HasEventHandler(evtName, false))
    {
        SPtr<Instances::fl_events::Event> efe = CreateEventObject(evtName, false, false);
        ((SPtr<Instances::fl::Object>*)((char*)efe.pObject + 0x50))->SetPtr(this);
        DispatchSingleEvent(efe.pObject, false);
    }
}
}   // namespace f4m_1421c6d80

// @f4 0x1421c6e40
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteErrorEvent   as3_obj_net_urlloader.cpp:165
namespace f4m_1421c6e50 {
struct Node_1421c6e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void fl_events_EventDispatcher_CreateIOErrorEventObject(void* owner, Node_1421c6e50** out, void* arg);
extern "C" void AS3_SPtr_SetPtr(void* ptr, void* owner);
extern "C" void fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void AS3_RefCountBaseGC_ReleaseInternal();

void fl_net_URLLoader_ExecuteErrorEvent(void* owner, void* arg)
{
    Node_1421c6e50* node;
    fl_events_EventDispatcher_CreateIOErrorEventObject(owner, &node, arg);
    AS3_SPtr_SetPtr((char*)node + 0x50, owner);
    fl_events_EventDispatcher_DispatchSingleEvent(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }
}
}   // namespace f4m_1421c6e50

// @f4 0x1421c6ea0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteIOErrorEvent   as3_obj_net_socket.cpp:1099
namespace f4m_1421c6eb0 {
struct Node_1421c6e50;

struct Node_1421c6eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void fl_events_EventDispatcher_CreateIOErrorEventObject(void*, Node_1421c6e50**, void*);
extern "C" void AS3_SPtr_SetPtr(void* ptr, void* owner);
extern "C" void fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void AS3_RefCountBaseGC_ReleaseInternal();

void fl_net_Socket_ExecuteIOErrorEvent(void* owner, void* arg)
{
    Node_1421c6eb0* node;
    fl_events_EventDispatcher_CreateIOErrorEventObject(owner, reinterpret_cast<Node_1421c6e50**>(&node), arg);
    AS3_SPtr_SetPtr((char*)node + 0x50, owner);
    fl_events_EventDispatcher_DispatchSingleEvent(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }
}
}   // namespace f4m_1421c6eb0

// @f4 0x1421c6fb0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteProgressEvent   as3_obj_net_urlloader.cpp:125
namespace f4m_1421c6fc0 {
// A string node keeps a reference count at a fixed offset.  src: reasoned name
struct ASStringNode {
    char reserved[0x18];
    long refCount;                 // +0x18
};

// A string is a single pointer to its interned node.  src: reasoned name
struct ASString {
    ASStringNode* node;            // +0x00
};

struct Level1 {
    char reserved[0x80];
    void* field80;                 // +0x80
};

struct Level2 {
    char reserved[0x2d0];
    void* field2d0;                // +0x2d0
};

struct Level3 {
    char reserved[0x2a0];
    ASStringNode* field2a0;        // +0x2a0
};

struct Object {
    char opaque;
};

struct Event {
    char reserved0[0x20];
    long gcFlags;                  // +0x20
    char reserved1[0x3c];
    unsigned long long bytesLoaded; // +0x60
    unsigned long long bytesTotal;  // +0x68
};

struct URLLoader {
    char reserved0[0x28];
    Level1* context;               // +0x28
    char reserved1[0x28];
    unsigned long bytesLoaded;     // +0x58
    unsigned long bytesTotal;      // +0x5c
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(Event* event);
extern "C" void AS3_SPtr_SetPtr(void* slot, Object* value);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void fl_events_EventDispatcher_CreateProgressEventObject(URLLoader* self, Event** outEvent, const ASString& name);
extern "C" bool fl_events_EventDispatcher_DispatchSingleEvent(URLLoader* self, Event* event, bool bubble);
extern "C" bool fl_events_EventDispatcher_HasEventHandler(URLLoader* self, const ASString& name, bool checkHandlers);

// Fires a progress event when the loader has a handler for it.  src: PC_PDB_2019 0x1421c6fc0
extern "C" void fl_net_URLLoader_ExecuteProgressEvent(URLLoader* self, unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName;
    evtName.node = ((Level3*)((Level2*)((Level1*)self->context)->field80)->field2d0)->field2a0;
    ++evtName.node->refCount;

    if (fl_events_EventDispatcher_HasEventHandler(self, evtName, false))
    {
        self->bytesLoaded = bytesLoaded;
        self->bytesTotal = totalBytes;

        Event* efe;
        fl_events_EventDispatcher_CreateProgressEventObject(self, &efe, evtName);
        AS3_SPtr_SetPtr((char*)efe + 0x50, (Object*)self);
        efe->bytesLoaded = bytesLoaded;
        efe->bytesTotal = totalBytes;
        fl_events_EventDispatcher_DispatchSingleEvent(self, efe, false);

        Event* released = efe;
        if (released)
        {
            if (!((uintptr_t)released & 1))
            {
                if (released->gcFlags & 0x3fffff)
                {
                    --released->gcFlags;
                    AS3_RefCountBaseGC_ReleaseInternal(released);
                }
            }
        }
    }

    ASStringNode* node = evtName.node;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace f4m_1421c6fc0

// @f4 0x1421c7160
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl   as3_obj_net_sharedobject.cpp:502
namespace f4m_1421c7170 {
namespace Scaleform {
namespace GFx {
class SharedObjectVisitor;
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject {
protected:
    bool FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer);
};
}
}
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;
uint8_t f_4_DataWriter_VisitMembers(int64_t *, uint64_t);

// src: PC_PDB_2019 0x1421c7170
bool Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)writer;
    uint64_t v1;
    int64_t v2;
    int64_t v3;
    struct { int64_t f0; uint64_t f1; uint8_t *f2; } m_s28;

    if (a1 == (uint8_t *)0x0) {
        return false;
    }
    v1 = *(uint64_t *)(self + 0x58);
    m_s28.f1 = *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x80);
    m_s28.f0 = 0;
    v3 = 0;
    m_s28.f2 = a1;
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
    f_4_DataWriter_VisitMembers(&m_s28.f0,v1);
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 0x38))(a1);
    if (m_s28.f0 != 0) {
        v2 = *(int64_t *)(m_s28.f0 + 8) + 1;
        do {
            if (*(int64_t *)(v3 + 0x10 + m_s28.f0) != -2) {
                *(uint64_t *)(v3 + 0x10 + m_s28.f0) = 0xfffffffffffffffe;
            }
            v3 = v3 + 0x18;
            v2 = v2 + -1;
        } while (v2 != 0);
        if (m_s28.f0 != 0) {
            (*(void (**)(int64_t *, int64_t))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,m_s28.f0);
        }
    }
    return true;
}
}   // namespace f4m_1421c7170

// @f4 0x1421c7220
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC   as3_obj_net_sharedobject.cpp:807
namespace f4m_1421c7230 {
// src: PC_PDB_2019 0x1421c7230

namespace Scaleform
{
    template <class T>
    class SPtr
    {
    public:
        const T* pObject;   // +0x00
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Class
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padClass[0x48];  // +0x08
            };

            // Keys are string objects; a free slot holds this marker instead.
            const void* const kEmptyKey = (const void*)-2;

            // A hash table of string keyed values, chained over one table of
            // nodes.
            template <class T>
            class ASStringHash
            {
            public:
                typedef unsigned long long UPInt;
                typedef long long          SPInt;

                struct Node
                {
                    const void* Key;    // +0x00
                    UPInt       Hash;   // +0x08
                    T           Value;  // +0x10
                };

                struct Table
                {
                    char  m_pad00[0x08];    // +0x00
                    UPInt Size;             // +0x08
                    Node  Nodes[1];         // +0x10
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}

                    ConstIterator(const ASStringHash* phash, UPInt index)
                        : pHash(phash), Index(index) {}

                    // The slot count is compared as a signed offset: a walk
                    // that has run past the table has a larger index than any
                    // table can hold.
                    bool IsEnd() const
                    {
                        return !pHash || !pHash->pTable ||
                               (SPInt)Index > (SPInt)pHash->pTable->Size;
                    }

                    const Node* operator->() const
                    {
                        return &pHash->pTable->Nodes[Index];
                    }

                    ConstIterator& operator++()
                    {
                        if ((SPInt)Index > (SPInt)pHash->pTable->Size)
                            return *this;

                        ++Index;

                        while (Index <= pHash->pTable->Size &&
                               pHash->pTable->Nodes[Index].Key == kEmptyKey)
                            ++Index;

                        return *this;
                    }

                private:
                    const ASStringHash* pHash;  // +0x00
                    UPInt               Index;  // +0x08
                };

                // The first occupied slot, or an iterator that is at its end
                // when the table has no slots at all.
                ConstIterator Begin() const
                {
                    if (!pTable)
                        return ConstIterator(0, 0);

                    UPInt index = 0;
                    while (index <= pTable->Size && pTable->Nodes[index].Key == kEmptyKey)
                        ++index;

                    return ConstIterator(this, index);
                }

            private:
                Table* pTable;  // +0x00
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    class SharedObject : public Class
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        ASStringHash<SPtr<Instances::fl_net::SharedObject> > SharedObjects;  // +0x50
                    };
                }
            }
        }
    }
}

// Hands the shared objects this class keeps to the collector, after the
// references of the class itself.
void Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    typedef Scaleform::GFx::AS3::ASStringHash<
        Scaleform::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > HashType;

    Class::ForEachChild_GC(prcc, pfnForEach);

    HashType::ConstIterator it;
    it = SharedObjects.Begin();

    for (; !it.IsEnd(); ++it)
    {
        if (it->Value.pObject)
            pfnForEach(prcc,
                (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&it->Value);
    }
}
}   // namespace f4m_1421c7230

// @f4 0x1421c7310
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::ForEachChild_GC   as3_obj_net_urlrequest.cpp:287
namespace f4m_1421c7320 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void AS3_Object_ForEachChild_GC(void);

void fl_net_URLRequest_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_1421c7320

// @f4 0x1421c7360
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform:   sf_hash.h:1215
namespace f4m_1421c7370 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __int64 m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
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

void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashsetNodeEntry_Free(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m8;
    if (--apArg1->m8->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1421c7370

// @f4 0x1421c73b0
// Scaleform::Hash<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object *>,Scaleform::AllocatorGH<S   sf_hash.h:1349
namespace f4m_1421c73c0 {
// src: PC_PDB_2019 0x1421c73c0
// Scaleform Hash<Instances::fl::Object*, Instances::fl::Object*>::Get: looks the object up (identity hash) and
// returns a pointer to the object stored with it, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Object;
}
}
}
}

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::Object* MovieDefKey;
typedef GFx::AS3::Instances::fl::Object* LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorGH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorGH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace f4m_1421c73c0

// @f4 0x1421c7400
// Scaleform::Hash<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor,Scaleform::AllocatorLH<Scaleform::GFx::ASSt   sf_hash.h:1349
namespace f4m_1421c7410 {
struct StringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct Ptr {
    StringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct HashOwner {
    HashData* mHash;
};

long long Scaleform_HashSetBase_findIndexCore_2(HashOwner* self, const Ptr* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x1421c7410
const unsigned long* Scaleform_Hash_Get(const HashOwner* self, const Ptr* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = Scaleform_HashSetBase_findIndexCore_2((HashOwner*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace f4m_1421c7410

// @f4 0x1421c75a0
// Scaleform::GFx::StateBag::GetSharedObjectManager   gfx_sharedobject.h:102
namespace f4m_1421c75b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetSharedObjectManager(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x23);
    return apArg2;
}
}   // namespace f4m_1421c75b0

// @f4 0x1421c75f0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::GetUrl   as3_obj_net_urlrequest.cpp:304
namespace f4m_1421c7600 {
struct Obj_1421c7600
{
    char pad[64];
    char f;
    void* fl_net_URLRequest_GetUrl();
};

void* Obj_1421c7600::fl_net_URLRequest_GetUrl()
{
    return &f;
}
}   // namespace f4m_1421c7600

// @f4 0x1421c7600
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> >::GetVM   as3_marshalling.h:2165
namespace f4m_1421c7610 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

template <class T>
class SPtr {
    T* ptr;
};

template <class T>
class UnboxArgV0 {
public:
    VM& Vm;
    Value& Result;
    SPtr<T> r;

    VM& GetVM() const;
};

// src: PC_PDB_2019 0x1421c7610
VM& UnboxArgV0<SPtr<Instances::fl_net::SharedObject> >::GetVM() const
{
    return Vm;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7610

// @f4 0x1421c7610
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Ob   sf_hash.h:1203
namespace f4m_1421c7620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1421c7620

// @f4 0x1421c7620
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform:   sf_hash.h:1203
namespace f4m_1421c7630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_2(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1421c7630

// @f4 0x1421c7630
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASStringHashFunctor>,Scaleform::Hash   sf_hash.h:505
namespace f4m_1421c7640 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool HashSetBase_ConstIterator_IsEnd(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1421c7640

// @f4 0x1421c7650
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingBinary   as3_obj_net_urlloader.cpp:120
namespace f4m_1421c7660 {
struct StrNode { const char* pData; };
struct Obj {
    char pad[0x80];
    StrNode* pNode;
};

extern "C" int strcmp(const char*, const char*);

bool fl_net_URLLoader_IsLoadingBinary(Obj* self)
{
    return strcmp(self->pNode->pData, "binary") == 0;
}
}   // namespace f4m_1421c7660

// @f4 0x1421c7690
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingText   as3_obj_net_urlloader.cpp:115
namespace f4m_1421c76a0 {
// bool Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingText() const
// src: PC_PDB_2019 0x1421c76a0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    ASStringNode* pNode;
    const char* ToCStr() const { return pNode->pData; }
};

namespace AS3 { namespace Instances { namespace fl_net {

class URLLoader
{
public:
    char pad[0x80];
    ASString dataFormat;
    bool IsLoadingText() const;
};

// src: PC_PDB_2019 0x1421c76a0
bool URLLoader::IsLoadingText() const
{
    return strcmp(dataFormat.ToCStr(), "text") == 0;
}

}}}}}
}   // namespace f4m_1421c76a0

// @f4 0x1421c76d0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingVariables   as3_obj_net_urlloader.cpp:110
namespace f4m_1421c76e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
};

int strcmp_f(void*, const char*);

bool fl_net_URLLoader_IsLoadingVariables(Object* apArg1)
{
    return ((strcmp_f(apArg1->m80->m0, "variables")) == 0);
}
}   // namespace f4m_1421c76e0

// @f4 0x1421c7710
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::MakeInstance   as3_obj_net_netconnection.h:222
namespace f4m_1421c7720 {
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

extern unsigned char DAT_142ec76a0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_events_EventDispatcher_ctor_3(Object2*, void*);

void* fl_net_NetConnection_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_events_EventDispatcher_ctor_3(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ec76a0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7720

// @f4 0x1421c7780
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::MakeInstance   as3_obj_net_sharedobject.h:253
namespace f4m_1421c7790 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7ea0[];
Object* AS3_Traits_Alloc(void*, void*);
void Scaleform_String_ctor(void*);
void fl_events_EventDispatcher_ctor_3(Object*, void*);

void* fl_net_SharedObject_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_events_EventDispatcher_ctor_3(result, apArg2);
        result->m0 = DAT_142ec7ea0;
        result->m58 = 0;
        Scaleform_String_ctor(&result->m60);
        Scaleform_String_ctor(&result->m68);
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7790

// @f4 0x1421c7810
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::MakeInstance   as3_obj_net_socket.h:515
namespace f4m_1421c7820 {
extern "C" const void* const DAT_142ec8690[];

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
namespace fl_events
{
class EventDispatcher : public Traits {};
}
}

namespace Instances
{
namespace fl_net
{
class Socket;
}
}

namespace InstanceTraits
{
namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_net::Socket> MakeInstance(Socket& t);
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
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x38];
};
}

namespace fl_events
{
class EventDispatcher : public fl::Object
{
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    char dispatchState[0x18];
};
}

namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    explicit Socket(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        vtable = DAT_142ec8690;
        status = 3;
        reserved = 0;
    }

private:
    unsigned int status : 2;
    unsigned int reserved : 3;
    unsigned int stateRest : 27;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421c7820
Pickable<Instances::fl_net::Socket> Socket::MakeInstance(Socket& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::Socket>(
        storage ? new (storage) Instances::fl_net::Socket(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1421c7820

// @f4 0x1421c7890
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::MakeInstance   as3_obj_net_urlloader.h:170
namespace f4m_1421c78a0 {
// src: PC_PDB_2019 0x1421c78a0 (declaration types; members are read and written at byte offsets)

struct Node1421c78a0 { uint8_t pad00[0x18]; uint32_t RefCount; void AddRef() { ++RefCount; } };
struct SM1421c78a0 { uint8_t pad00[0x40]; Node1421c78a0 EmptyNode; Node1421c78a0* GetEmptyStringNode() { return &EmptyNode; } };
struct BSM1421c78a0 { uint8_t pad00[0x208]; SM1421c78a0* pStringManager; SM1421c78a0& GetStringManager() const { return *pStringManager; } };
struct VM1421c78a0 { uint8_t pad00[0x10]; BSM1421c78a0* pSM; BSM1421c78a0& GetStringManager() const { return *pSM; } };
struct Traits1421c78a0 {
    uint8_t pad00[0x80];
    VM1421c78a0* pVM;
    VM1421c78a0& GetVM() const { return *pVM; }
};
struct ASString1421c78a0 {
    Node1421c78a0* pNode;
    ASString1421c78a0(Node1421c78a0* n) : pNode(n) { pNode->AddRef(); }
};
extern const void* const DAT_142ec8980[];
extern const char DAT_142d1a378[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void fl_events_EventDispatcher_ctor_3(void*, uint8_t*) throw();
void GFx_ASString_op_assign(ASString1421c78a0*, const char*) throw();

struct Base1421c78a0 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits1421c78a0* pTraits;
    uint8_t pad30[0x28];
    Base1421c78a0(uint8_t* t) { fl_events_EventDispatcher_ctor_3(this, t); }
    Traits1421c78a0& GetTraits() const { return *pTraits; }
    VM1421c78a0& GetVM() const { return GetTraits().GetVM(); }
};
struct Value1421c78a0 {
    uint32_t Flags;
    void* Bonus;
    uint64_t V[2];
    Value1421c78a0() : Flags(0), Bonus(0) {}
};
struct Mid1421c78a0 : Base1421c78a0 {
    Mid1421c78a0(uint8_t* t) : Base1421c78a0(t) { vt = DAT_142ec8980; }
};
struct Obj1421c78a0 : Mid1421c78a0 {
    uint32_t bytesLoaded;
    uint32_t bytesTotal;
    Value1421c78a0 data;
    ASString1421c78a0 dataFormat;
    Obj1421c78a0(uint8_t* t) : Mid1421c78a0(t), bytesLoaded(), bytesTotal(), data(),
        dataFormat(GetVM().GetStringManager().GetStringManager().GetEmptyStringNode()) {
        GFx_ASString_op_assign(&dataFormat, DAT_142d1a378);
    }
};

struct Pickable1421c78a0 {
    Obj1421c78a0* pV;
    explicit Pickable1421c78a0(Obj1421c78a0* p) : pV(p) {}
};

Pickable1421c78a0 fl_net_URLLoader_MakeInstance(uint8_t* a1)
{
    return Pickable1421c78a0(new (AS3_Traits_Alloc(a1)) Obj1421c78a0(a1));
}
}   // namespace f4m_1421c78a0

// @f4 0x1421c7940
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::MakeInstance   as3_obj_net_urlrequest.h:298
namespace f4m_1421c7950 {
void *AS3_Traits_Alloc(void *key);
void *fl_net_URLRequest_ctor_3(void *parent, void *key);

void **fl_net_URLRequest_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_net_URLRequest_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1421c7950

// @f4 0x1421c7990
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::MakeInstance   as3_obj_net_urlrequestheader.h:112
namespace f4m_1421c79a0 {
extern "C" const void* const DAT_142ec91a0[];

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

namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    __forceinline explicit URLRequestHeader(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        ((const void**)this)[0] = DAT_142ec91a0;
        name = pTraits->pVM->StringManagerRef.pBuiltinBase;
        value = pTraits->pVM->StringManagerRef.pBuiltinBase;
    }

    ASString name;
    ASString value;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    static Pickable<Instances::fl_net::URLRequestHeader> MakeInstance(URLRequestHeader& t);
};

// src: PC_PDB_2019 0x1421c79a0
Pickable<Instances::fl_net::URLRequestHeader> URLRequestHeader::MakeInstance(URLRequestHeader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::URLRequestHeader>(
        storage ? new (storage) Instances::fl_net::URLRequestHeader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1421c79a0

// @f4 0x1421c7a40
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::MakeInstance   as3_obj_net_urlvariables.h:133
namespace f4m_1421c7a50 {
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

extern unsigned char DAT_142ec8b00[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object2*, void*);

void* fl_net_URLVariables_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ec8b00;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421c7a50

// @f4 0x1421c7ab0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::NetConnection::MakeObject   as3_obj_net_netconnection.cpp:251
namespace f4m_1421c7ac0 {
extern unsigned char DAT_142ec76a0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_events_EventDispatcher_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_net_NetConnection_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_events_EventDispatcher_ctor_3(created, source);
        created->unknown000 = DAT_142ec76a0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1421c7ac0

// @f4 0x1421c7b90
// Scaleform::GFx::AS3::InstanceTraits::fl_net::Socket::MakeObject   as3_obj_net_socket.cpp:1212
namespace f4m_1421c7ba0 {
// src: PC_PDB_2019 0x1421c7ba0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

struct Value
{
    void* vtable;
    char gap[0x18];
};

struct Traits
{
    void* vtable;
    char gap[0xc8];
};

namespace InstanceTraits {

struct Traits : Scaleform::GFx::AS3::Traits
{
    void* Ns;
};

} // namespace InstanceTraits

extern "C" void* AS3_Traits_Alloc(const InstanceTraits::Traits* t);
extern "C" void AS3_Value_Pick(Value* v, Object* obj);
extern "C" void fl_events_EventDispatcher_ctor_3(void* obj, const InstanceTraits::Traits& t);
extern "C" char DAT_142ec8690[];

namespace Instances {
namespace fl_events {

struct EventDispatcher
{
    void* VTable;
    char gap[0x50];
    unsigned long Flags;
    char tail[0xd8];
};

} // namespace fl_events

namespace fl_net {

struct Socket : fl_events::EventDispatcher
{
};

} // namespace fl_net
} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

struct Socket
{
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};

void Socket::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl_net::Socket* obj = (Instances::fl_net::Socket*)AS3_Traits_Alloc(&t);
    Instances::fl_net::Socket* p = obj;
    if (p) {
        fl_events_EventDispatcher_ctor_3(obj, t);
        p->VTable = DAT_142ec8690;
        union { unsigned long u; struct { unsigned long bits : 32; } b; } f;
        f.b.bits = p->Flags;
        f.b.bits = f.b.bits & ~0x1Cu;
        f.b.bits = f.b.bits | 3u;
        p->Flags = f.b.bits;
    } else {
        p = 0;
    }
    AS3_Value_Pick(&result, (Object*)p);
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7ba0

// @f4 0x1421c7ca0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequest::MakeObject   as3_obj_net_urlrequest.cpp:379
namespace f4m_1421c7cb0 {
void* AS3_Traits_Alloc(void* object);
void* fl_net_URLRequest_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_net_URLRequest_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_net_URLRequest_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1421c7cb0

// @f4 0x1421c7ce0
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLRequestHeader::MakeObject   as3_obj_net_urlrequestheader.cpp:84
namespace f4m_1421c7cf0 {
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

extern unsigned char DAT_142ec91a0[];
Object* AS3_Traits_Alloc(void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_net_URLRequestHeader_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3));
    Object* value6;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142ec91a0;
        Object5* first = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m40 = first;
        ((Object6*)first)->m18++;
        Object5* second = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m48 = second;
        ((Object6*)second)->m18++;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    AS3_Value_Pick(apArg2, value6);
}
}   // namespace f4m_1421c7cf0

// @f4 0x1421c7d80
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLVariables::MakeObject   as3_obj_net_urlvariables.cpp:218
namespace f4m_1421c7d90 {
extern unsigned char DAT_142ec8b00[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_net_URLVariables_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, source);
        created->unknown000 = DAT_142ec8b00;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1421c7d90

// @f4 0x1421c7de0
// Scaleform::GFx::AS3::ASSharedObjectLoader::PopArray   as3_obj_net_sharedobject.cpp:218
namespace f4m_1421c7df0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void AS3_ASSharedObjectLoader_PopArray(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_1421c7df0

// @f4 0x1421c7df0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy> >::PopBack   sf_array.h:519
namespace f4m_1421c7e00 {
struct Range_1421c7e00
{
    uint64_t unk00;
    uint64_t end;
};

void Scaleform_ArrayData_Resize(void* self, uint64_t value);

void Scaleform_ArrayBase_PopBack(Range_1421c7e00* range, uint64_t value)
{
    Scaleform_ArrayData_Resize(range, range->end - value);
}
}   // namespace f4m_1421c7e00

// @f4 0x1421c7e00
// Scaleform::GFx::AS3::ASSharedObjectLoader::PopObject   as3_obj_net_sharedobject.cpp:201
namespace f4m_1421c7e10 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

namespace GFx {

    class SharedObjectVisitor {
    public:
        virtual ~SharedObjectVisitor();
        virtual void PopObject() = 0;

        int RefCount;
    };

    namespace AS3 {

        class VM;

        enum BuiltinTraitsType {
            Traits_Array = 7
        };

        class Traits {
        public:
            BuiltinTraitsType GetTraitsType() const { return TraitsType; }
            bool IsInstanceTraits() const { return (~(Flags >> 5) & 1) != 0; }

            void* vtable;
            uint64_t unk08[13];
            uint8_t Flags;
            uint8_t unk7x[7];
            BuiltinTraitsType TraitsType;
        };

        namespace Instances {
        namespace fl {
            class Object {
            public:
                const Traits& GetTraits() const { return *pTraits; }

                void* vtable;
                uint64_t unk08[4];
                Traits* pTraits;
            };
        }
        }

        class ASSharedObjectLoader : public SharedObjectVisitor {
        public:
            virtual void PopObject();

            VM* pVM;
            Instances::fl::Object* pData;
            Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
            bool bArrayIsTop;
        };

        // src: PC_PDB_2019 0x1421c7e10
        void ASSharedObjectLoader::PopObject()
        {
            ObjectStack.PopBack();
            const Traits& tr = ObjectStack.Back()->GetTraits();
            bArrayIsTop = tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits();
        }

    }  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
}   // namespace f4m_1421c7e10

// @f4 0x1421c8060
// Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421c8070 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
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
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8070
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl::Object* const& val);
}
}   // namespace f4m_1421c8070

// @f4 0x1421c83c0
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421c83d0 {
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
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421c83d0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::Object*, AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2> Allocator;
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
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421c83d0

// @f4 0x1421c8460
// Scaleform::ArrayData<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421c8470 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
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
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8470
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1421c8470

// @f4 0x1421c84e0
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421c84f0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1421c84f0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421c84f0

// @f4 0x1421c8590
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>::Set   as3_abc_type.h:265
namespace f4m_1421c85a0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c85a0(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c85a0

// @f4 0x1421c8600
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>::Set   as3_abc_type.h:265
namespace f4m_1421c8610 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c8610(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c8610

// @f4 0x1421c8670
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>::Set   as3_abc_type.h:265
namespace f4m_1421c8680 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_1421c8680(RCntPtr** self, RCntPtr** other) {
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
}   // namespace f4m_1421c8680

// @f4 0x1421c8840
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::SetNameAndLocalPath   as3_obj_net_sharedobject.cpp:468
namespace f4m_1421c8850 {
extern const uint16_t Scaleform_UnicodeSpaceBits[];

namespace Scaleform {

inline int SFiswspace(wchar_t ch)
{
    unsigned page = Scaleform_UnicodeSpaceBits[ch >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    unsigned bits = Scaleform_UnicodeSpaceBits[page + ((ch >> 4) & 15)];
    return (bits & (1u << (ch & 15))) != 0;
}

class String {
    uintptr_t heapTypeBits;
public:
    void operator=(const char*);
};

template<class T> class AutoPtr {
    T* object;
    bool ownsObject;
};

namespace GFx {
struct ASStringNode { const char* pData; };
class ASConstString {
public:
    ASStringNode* pNode;
    unsigned long GetFirstCharAt(size_t index, const char** pstr) const;
    unsigned long GetNextChar(const char** pstr) const;
};
class ASString : public ASConstString {};

namespace AS3 {
class VM;
class Traits;
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* prev;
    unsigned refCount;
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    SPtr<Traits> pTraits;
    class UserDataHolder;
    void* DynAttrs; // Hash table storage.
    UserDataHolder* pUserDataHolder;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    VM* vm;
    struct EventDispatcherImpl;
    AutoPtr<EventDispatcherImpl> impl;
};
}
namespace fl_net {

class SharedObject : public fl_events::EventDispatcher {
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
public:
    bool SetNameAndLocalPath(const ASString& name, const ASString& localPath);
};

// src: PC_PDB_2019 0x1421c8850
bool SharedObject::SetNameAndLocalPath(const ASString& name, const ASString& localPath)
{
    const char* pstr;
    for (unsigned long ch = name.GetFirstCharAt(0, &pstr); ch; ch = name.GetNextChar(&pstr)) {
        switch (ch) {
        case '"': case '#': case '%': case '&': case '\'':
        case ',': case ':': case ';': case '<': case '>':
        case '?': case '\\': case '~':
            return false;
        }
        if (SFiswspace(static_cast<wchar_t>(ch)))
            return false;
    }
    Name = name.pNode->pData;
    LocalPath = localPath.pNode->pData;
    return true;
}

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c8850

// @f4 0x1421c8990
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>::SetPtr   as3_abc_type.h:250
namespace f4m_1421c89a0 {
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
}   // namespace f4m_1421c89a0

// @f4 0x1421c8a10
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::SetTextString   as3_obj_net_urlloader.cpp:193
namespace f4m_1421c8a20 {
struct RefObject_1421c8a20 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint32_t refCount;             
};

struct Level4_1421c8a20 {
    uint8_t unk00[0x208];          
    void* unk208;                  
};

struct Level3_1421c8a20 {
    uint8_t unk00[0x10];           
    Level4_1421c8a20* unk10;       
};

struct Level2_1421c8a20 {
    uint8_t unk00[0x80];           
    Level3_1421c8a20* unk80;       
};

struct Self_1421c8a20 {
    uint8_t unk00[0x28];           
    Level2_1421c8a20* unk28;       
    uint8_t unk30[0x30];           
    void* unk60;                   
};

struct Variant_1421c8a20 {
    int32_t bits;                  
    uint64_t value;                
    uint64_t extra;                

    inline void Release();
};

RefObject_1421c8a20* GFx_ASStringManager_CreateStringNode(void* source, void* tag);
void* AS3_Value_ctor_2(Variant_1421c8a20* variant, RefObject_1421c8a20** objectSlot);
void AS3_Value_Assign(void** target, void* value);
void AS3_Value_ReleaseWeakRef(Variant_1421c8a20* variant);
void AS3_Value_ReleaseInternal(Variant_1421c8a20* variant);
void GFx_ASStringNode_ReleaseNode(RefObject_1421c8a20* object);

inline void Variant_1421c8a20::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void fl_net_URLLoader_SetTextString(Self_1421c8a20* self, void* tag)
{
    void* chainValue = self->unk28->unk80->unk10->unk208;
    RefObject_1421c8a20* object = GFx_ASStringManager_CreateStringNode(chainValue, tag);

    RefObject_1421c8a20* objectSlot = object;
    ++object->refCount;

    Variant_1421c8a20 variant;
    void* value = AS3_Value_ctor_2(&variant, &objectSlot);
    AS3_Value_Assign(&self->unk60, value);
    variant.Release();

    RefObject_1421c8a20* finalObject = objectSlot;
    if (--finalObject->refCount == 0)
        GFx_ASStringNode_ReleaseNode(finalObject);
}
}   // namespace f4m_1421c8a20

// @f4 0x1421c8c20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ThrowEOFError   as3_obj_net_socket.cpp:1043
namespace f4m_1421c8c30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
    void ThrowEOFError_1421c8c30();
};

// src: PC_PDB_2019 0x1421c8c30
void ByteArray::ThrowEOFError_1421c8c30()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_1421c8c30

// @f4 0x1421c9530
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::addEventListener   as3_obj_net_urlloader.cpp:61
namespace f4m_1421c9540 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    void addEventListener(const Value&, const ASString&, const Value&, bool, long, bool);
};
}}
}}}

void fl_net_URLLoader_addEventListener(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher* self, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& type, const Scaleform::GFx::AS3::Value& listener, bool capture, long priority, bool weak)
{
    self->addEventListener(result, type, listener, capture, priority, weak);
}
}   // namespace f4m_1421c9540

// @f4 0x1421c9550
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::addHeader   as3_obj_net_netconnection.cpp:167
namespace f4m_1421c9560 {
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
namespace fl_net {

class NetConnection
{
public:
    void addHeader(const Value& result, const ASString&, bool, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::addHeader() is not implemented"
void NetConnection::addHeader(const Value&, const ASString&, bool, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::addHeader() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9560

// @f4 0x1421c9580
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::authenticateGet   as3_obj_net_urlrequest.cpp:100
namespace f4m_1421c9590 {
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

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void authenticateGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateGet() is not implemented"
void URLRequest::authenticateGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9590

// @f4 0x1421c95b0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::authenticateSet   as3_obj_net_urlrequest.cpp:107
namespace f4m_1421c95c0 {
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
namespace fl_net {

class URLRequest
{
public:
    void authenticateSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateSet() is not implemented"
void URLRequest::authenticateSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c95c0

// @f4 0x1421c95e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::bytesAvailableGet   as3_obj_net_socket.cpp:141
namespace f4m_1421c95f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_bytesAvailableGet()
{
}
}   // namespace f4m_1421c95f0

// @f4 0x1421c95f0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::bytesPendingGet   as3_obj_net_socket.cpp:151
namespace f4m_1421c9600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_bytesPendingGet()
{
}
}   // namespace f4m_1421c9600

// @f4 0x1421c9600
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::cacheResponseGet   as3_obj_net_urlrequest.cpp:114
namespace f4m_1421c9610 {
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

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void cacheResponseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseGet() is not implemented"
void URLRequest::cacheResponseGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9610

// @f4 0x1421c9630
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::cacheResponseSet   as3_obj_net_urlrequest.cpp:121
namespace f4m_1421c9640 {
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
namespace fl_net {

class URLRequest
{
public:
    void cacheResponseSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseSet() is not implemented"
void URLRequest::cacheResponseSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9640

// @f4 0x1421c9660
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::call   as3_obj_net_netconnection.cpp:174
namespace f4m_1421c9670 {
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
namespace fl_net {

class NetConnection
{
public:
    void call(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::call() is not implemented"
void NetConnection::call(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::call() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9670

// @f4 0x1421c9690
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::clear   as3_obj_net_sharedobject.cpp:386
namespace f4m_1421c96a0 {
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
namespace fl_net {

class SharedObject
{
public:
    void clear(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clear() is not implemented"
void SharedObject::clear(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clear() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c96a0

// @f4 0x1421c96c0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::clientGet   as3_obj_net_netconnection.cpp:90
namespace f4m_1421c96d0 {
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
namespace fl { class Object; }
namespace fl_net {

class NetConnection
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientGet() is not implemented"
void NetConnection::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c96d0

// @f4 0x1421c96f0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::clientGet   as3_obj_net_sharedobject.cpp:331
namespace f4m_1421c9700 {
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
namespace fl { class Object; }
namespace fl_net {

class SharedObject
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientGet() is not implemented"
void SharedObject::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9700

// @f4 0x1421c9720
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::clientSet   as3_obj_net_netconnection.cpp:97
namespace f4m_1421c9730 {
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
namespace fl_net {

class NetConnection
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientSet() is not implemented"
void NetConnection::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9730

// @f4 0x1421c9750
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::clientSet   as3_obj_net_sharedobject.cpp:338
namespace f4m_1421c9760 {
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
namespace fl_net {

class SharedObject
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientSet() is not implemented"
void SharedObject::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9760

// @f4 0x1421c9780
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::close   as3_obj_net_netconnection.cpp:181
namespace f4m_1421c9790 {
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
namespace fl_net {

class NetConnection
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::close() is not implemented"
void NetConnection::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9790

// @f4 0x1421c97b0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::close   as3_obj_net_sharedobject.cpp:393
namespace f4m_1421c97c0 {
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
namespace fl_net {

class SharedObject
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::close() is not implemented"
void SharedObject::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c97c0

// @f4 0x1421c97e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::close   as3_obj_net_socket.cpp:268
namespace f4m_1421c97f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_close()
{
}
}   // namespace f4m_1421c97f0

// @f4 0x1421c97f0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::close   as3_obj_net_urlloader.cpp:68
namespace f4m_1421c9800 {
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
namespace fl_net {

class URLLoader
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLLoader::close() is not implemented"
void URLLoader::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLLoader::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9800

// @f4 0x1421c9820
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::connect   as3_obj_net_netconnection.cpp:188
namespace f4m_1421c9830 {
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
namespace fl_net {

class NetConnection
{
public:
    void connect(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connect() is not implemented"
void NetConnection::connect(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9830

// @f4 0x1421c9850
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::connect   as3_obj_net_sharedobject.cpp:400
namespace f4m_1421c9860 {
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
namespace fl_net { class NetConnection; }
namespace fl_net {

class SharedObject
{
public:
    void connect(const Value& result, fl_net::NetConnection*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::connect() is not implemented"
void SharedObject::connect(const Value&, fl_net::NetConnection*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9860

// @f4 0x1421c9890
// Scaleform::GFx::AS3::Instances::fl_net::Socket::connect   as3_obj_net_socket.cpp:282
namespace f4m_1421c98a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_connect()
{
}
}   // namespace f4m_1421c98a0

// @f4 0x1421c98a0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::connectedGet   as3_obj_net_netconnection.cpp:104
namespace f4m_1421c98b0 {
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

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void connectedGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedGet() is not implemented"
void NetConnection::connectedGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c98b0

// @f4 0x1421c98d0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::connectedGet   as3_obj_net_socket.cpp:161
namespace f4m_1421c98e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_connectedGet()
{
}
}   // namespace f4m_1421c98e0

// @f4 0x1421c98e0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::connectedProxyTypeGet   as3_obj_net_netconnection.cpp:111
namespace f4m_1421c98f0 {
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
namespace fl_net {

class NetConnection
{
public:
    void connectedProxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedProxyTypeGet() is not implemented"
void NetConnection::connectedProxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedProxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c98f0

// @f4 0x1421c9910
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::contentTypeGet   as3_obj_net_urlrequest.cpp:128
namespace f4m_1421c9920 {
struct RefCounted_1421c9920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421c9920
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
    RefCounted_1421c9920* target;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1421c9920* object);

void fl_net_URLRequest_contentTypeGet(Owner_1421c9920* owner, RefCounted_1421c9920** slot)
{
    RefCounted_1421c9920* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421c9920* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_1421c9920

// @f4 0x1421c9950
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::contentTypeSet   as3_obj_net_urlrequest.cpp:134
namespace f4m_1421c9960 {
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

void fl_net_URLRequest_contentTypeSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& source)
{
    Scaleform::GFx::ASStringNode* node = source.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace f4m_1421c9960

// @f4 0x1421c9980
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::dataGet   as3_obj_net_sharedobject.cpp:345
namespace f4m_1421c9990 {
struct RefCounted_1421c9990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_1421c9990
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
    RefCounted_1421c9990* ptr;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1421c9990* object);

void fl_net_SharedObject_dataGet(Holder_1421c9990* holder, RefCounted_1421c9990** target)
{
    RefCounted_1421c9990* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_1421c9990* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_1421c9990* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_1421c9990*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_1421c9990

// @f4 0x1421c9a00
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::dataGet   as3_obj_net_urlrequest.cpp:141
namespace f4m_1421c9a10 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property getter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataGet(Value& result)
{
    result.Assign(data);
}

}
}
}
}
}
}   // namespace f4m_1421c9a10

// @f4 0x1421c9a10
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::dataSet   as3_obj_net_urlrequest.cpp:147
namespace f4m_1421c9a20 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property setter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataSet(const Value&, const Value& value)
{
    data.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1421c9a20

// @f4 0x1421c9f30
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::defaultObjectEncodingSet   as3_obj_net_netconnection.cpp:118
namespace f4m_1421c9f40 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class NetConnection
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented"
void NetConnection::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9f40

// @f4 0x1421c9f60
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::defaultObjectEncodingSet   as3_obj_net_sharedobject.cpp:351
namespace f4m_1421c9f70 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class SharedObject
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented"
void SharedObject::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9f70

// @f4 0x1421c9f90
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::digestGet   as3_obj_net_urlrequest.cpp:154
namespace f4m_1421c9fa0 {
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
namespace fl_net {

class URLRequest
{
public:
    void digestGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestGet() is not implemented"
void URLRequest::digestGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9fa0

// @f4 0x1421c9fc0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::digestSet   as3_obj_net_urlrequest.cpp:161
namespace f4m_1421c9fd0 {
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
namespace fl_net {

class URLRequest
{
public:
    void digestSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestSet() is not implemented"
void URLRequest::digestSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9fd0

// @f4 0x1421c9ff0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::endianGet   as3_obj_net_socket.cpp:171
namespace f4m_1421ca000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_endianGet()
{
}
}   // namespace f4m_1421ca000

// @f4 0x1421ca000
// Scaleform::GFx::AS3::Instances::fl_net::Socket::endianSet   as3_obj_net_socket.cpp:181
namespace f4m_1421ca010 {
struct RefCounted_1421cb470;

struct SubObject_1421ca010 {
    uint8_t unk00[0x80];                       
    void* worker;                              
};

struct Context_1421ca010 {
    uint8_t unk00[0x28];                       
    SubObject_1421ca010* subObject;            
    uint8_t unk30[0x28];                       
    uint32_t flags;                            
};

struct RefCounted_1421ca010 {
    uint8_t unk00[0x18];                       
    uint32_t refCount;                         
};

struct Local_1421ca010 {
    uint64_t unk00;                            
    RefCounted_1421ca010* refCounted;          
};

void* VM_Error_ctor(Local_1421ca010* local, uint32_t id, void* worker);
void AS3_VM_ThrowArgumentError(void* worker, void* result);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void fl_net_Socket_endianSet(Context_1421ca010* context, void* unused, const char*** nameHolder)
{
    const char* name = **nameHolder;

    if (strcmp(name, "bigEndian") == 0) {
        context->flags &= ~0x18u;
    } else if (strcmp(name, "littleEndian") == 0) {
        context->flags &= ~0x10u;
        context->flags |= 8u;
    } else {
        void* worker = context->subObject->worker;
        Local_1421ca010 local;
        void* result = VM_Error_ctor(&local, 0x5e4, worker);
        AS3_VM_ThrowArgumentError(worker, result);
        RefCounted_1421ca010* ref = local.refCounted;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)ref);
    }
}
}   // namespace f4m_1421ca010

// @f4 0x1421ca200
// Scaleform::GFx::AS3::Instances::fl_net::Socket::flush   as3_obj_net_socket.cpp:296
namespace f4m_1421ca210 {
// Empty stub: returns immediately without touching any state.
void fl_net_Socket_flush() {
}
}   // namespace f4m_1421ca210

// @f4 0x1421ca210
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::followRedirectsGet   as3_obj_net_urlrequest.cpp:168
namespace f4m_1421ca220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void fl_net_URLRequest_followRedirectsGet(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsGet() is not implemented\012");
}
}   // namespace f4m_1421ca220

// @f4 0x1421ca240
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::followRedirectsSet   as3_obj_net_urlrequest.cpp:175
namespace f4m_1421ca250 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void fl_net_URLRequest_followRedirectsSet(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsSet() is not implemented\012");
}
}   // namespace f4m_1421ca250

// @f4 0x1421ca270
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::fpsSet   as3_obj_net_sharedobject.cpp:358
namespace f4m_1421ca280 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void fl_net_SharedObject_fpsSet(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method instance::SharedObject::fpsSet() is not implemented\012");
}
}   // namespace f4m_1421ca280

// @f4 0x1421ca700
// Scaleform::GFx::AS3::Classes::fl_net::SharedObject::getRemote   as3_obj_net_sharedobject.cpp:798
namespace f4m_1421ca710 {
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
namespace fl_net { class SharedObject; }
}

namespace Classes {
namespace fl_net {

class SharedObject
{
public:
    void getRemote(SPtr<Instances::fl_net::SharedObject>& result, const ASString&, const ASString&, const Value&, bool);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SharedObject::getRemote() is not implemented"
void SharedObject::getRemote(SPtr<Instances::fl_net::SharedObject>&, const ASString&, const ASString&, const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SharedObject::getRemote() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca710

// @f4 0x1421ca860
// Scaleform::GFx::AS3::Instances::fl_net::Socket::localAddressGet   as3_obj_net_socket.cpp:200
namespace f4m_1421ca870 {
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
namespace fl_net {

class Socket
{
public:
    void localAddressGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::localAddressGet() is not implemented"
void Socket::localAddressGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::localAddressGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca870

// @f4 0x1421ca890
// Scaleform::GFx::AS3::Instances::fl_net::Socket::localPortGet   as3_obj_net_socket.cpp:207
namespace f4m_1421ca8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_localPortGet()
{
}
}   // namespace f4m_1421ca8a0

// @f4 0x1421ca8a0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::manageCookiesGet   as3_obj_net_urlrequest.cpp:182
namespace f4m_1421ca8b0 {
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

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void manageCookiesGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesGet() is not implemented"
void URLRequest::manageCookiesGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca8b0

// @f4 0x1421ca8d0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::manageCookiesSet   as3_obj_net_urlrequest.cpp:189
namespace f4m_1421ca8e0 {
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
namespace fl_net {

class URLRequest
{
public:
    void manageCookiesSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesSet() is not implemented"
void URLRequest::manageCookiesSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca8e0

// @f4 0x1421ca970
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::methodGet   as3_obj_net_urlrequest.cpp:196
namespace f4m_1421ca980 {
struct RefCounted_1421ca980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421ca980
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
    RefCounted_1421ca980* target;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1421ca980* object);

void fl_net_URLRequest_methodGet(Owner_1421ca980* owner, RefCounted_1421ca980** slot)
{
    RefCounted_1421ca980* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421ca980* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_1421ca980

// @f4 0x1421ca9b0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::methodSet   as3_obj_net_urlrequest.cpp:202
namespace f4m_1421ca9c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 {

class Value
{
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    uint8_t unknown000[0x68];
    ASStringNode* node;
};

}
}
}
}
}

void fl_net_URLRequest_methodSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& text)
{
    Scaleform::GFx::ASStringNode* replacement = text.node;
    ++replacement->refCount;
    Scaleform::GFx::ASStringNode* previous = object->node;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->node = replacement;
}
}   // namespace f4m_1421ca9c0

// @f4 0x1421ca9e0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::objectEncodingGet   as3_obj_net_netconnection.cpp:125
namespace f4m_1421ca9f0 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class NetConnection
{
public:
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingGet() is not implemented"
void NetConnection::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca9f0

// @f4 0x1421caa10
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::objectEncodingGet   as3_obj_net_sharedobject.cpp:365
namespace f4m_1421caa20 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class SharedObject
{
public:
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingGet() is not implemented"
void SharedObject::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa20

// @f4 0x1421caa40
// Scaleform::GFx::AS3::Instances::fl_net::Socket::objectEncodingGet   as3_obj_net_socket.cpp:217
namespace f4m_1421caa50 {
struct Record_1421caa50 { unsigned char unknown[0x58]; int value : 3; };

void fl_net_Socket_objectEncodingGet(const Record_1421caa50* self, int* result)
{
    *result = self->value;
}
}   // namespace f4m_1421caa50

// @f4 0x1421caa50
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::objectEncodingSet   as3_obj_net_netconnection.cpp:132
namespace f4m_1421caa60 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class NetConnection
{
public:
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingSet() is not implemented"
void NetConnection::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa60

// @f4 0x1421caa80
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::objectEncodingSet   as3_obj_net_sharedobject.cpp:372
namespace f4m_1421caa90 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class SharedObject
{
public:
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingSet() is not implemented"
void SharedObject::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa90

// @f4 0x1421caab0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::objectEncodingSet   as3_obj_net_socket.cpp:223
namespace f4m_1421caac0 {
struct Record_1421caac0 { unsigned char unknown[0x58]; unsigned value : 3; };

void fl_net_Socket_objectEncodingSet(Record_1421caac0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1421caac0

// @f4 0x1421caac0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::proxyTypeGet   as3_obj_net_netconnection.cpp:139
namespace f4m_1421caad0 {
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
namespace fl_net {

class NetConnection
{
public:
    void proxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeGet() is not implemented"
void NetConnection::proxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caad0

// @f4 0x1421caaf0
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::proxyTypeSet   as3_obj_net_netconnection.cpp:146
namespace f4m_1421cab00 {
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
namespace fl_net {

class NetConnection
{
public:
    void proxyTypeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeSet() is not implemented"
void NetConnection::proxyTypeSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cab00

// @f4 0x1421cab20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readBoolean   as3_obj_net_socket.cpp:303
namespace f4m_1421cab30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readBoolean()
{
}
}   // namespace f4m_1421cab30

// @f4 0x1421cab30
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readByte   as3_obj_net_socket.cpp:324
namespace f4m_1421cab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readByte()
{
}
}   // namespace f4m_1421cab40

// @f4 0x1421cab40
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readBytes   as3_obj_net_socket.cpp:348
namespace f4m_1421cab50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readBytes()
{
}
}   // namespace f4m_1421cab50

// @f4 0x1421cab50
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readDouble   as3_obj_net_socket.cpp:384
namespace f4m_1421cab60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readDouble()
{
}
}   // namespace f4m_1421cab60

// @f4 0x1421cab60
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readFloat   as3_obj_net_socket.cpp:408
namespace f4m_1421cab70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readFloat()
{
}
}   // namespace f4m_1421cab70

// @f4 0x1421cab70
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readInt   as3_obj_net_socket.cpp:433
namespace f4m_1421cab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readInt()
{
}
}   // namespace f4m_1421cab80

// @f4 0x1421cab80
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readMultiByte   as3_obj_net_socket.cpp:456
namespace f4m_1421cab90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readMultiByte()
{
}
}   // namespace f4m_1421cab90

// @f4 0x1421cab90
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readObject   as3_obj_net_socket.cpp:532
namespace f4m_1421caba0 {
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
namespace fl_net {

class Socket
{
public:
    void readObject(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::readObject() is not implemented"
void Socket::readObject(Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::readObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caba0

// @f4 0x1421cabc0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readShort   as3_obj_net_socket.cpp:539
namespace f4m_1421cabd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readShort()
{
}
}   // namespace f4m_1421cabd0

// @f4 0x1421cabd0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUTF   as3_obj_net_socket.cpp:638
namespace f4m_1421cabe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUTF()
{
}
}   // namespace f4m_1421cabe0

// @f4 0x1421cabe0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUTFBytes   as3_obj_net_socket.cpp:672
namespace f4m_1421cabf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUTFBytes()
{
}
}   // namespace f4m_1421cabf0

// @f4 0x1421cabf0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedByte   as3_obj_net_socket.cpp:564
namespace f4m_1421cac00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedByte()
{
}
}   // namespace f4m_1421cac00

// @f4 0x1421cac00
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedInt   as3_obj_net_socket.cpp:588
namespace f4m_1421cac10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedInt()
{
}
}   // namespace f4m_1421cac10

// @f4 0x1421cac10
// Scaleform::GFx::AS3::Instances::fl_net::Socket::readUnsignedShort   as3_obj_net_socket.cpp:613
namespace f4m_1421cac20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_readUnsignedShort()
{
}
}   // namespace f4m_1421cac20

// @f4 0x1421cac20
// Scaleform::GFx::AS3::Instances::fl_net::Socket::remoteAddressGet   as3_obj_net_socket.cpp:230
namespace f4m_1421cac30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_remoteAddressGet()
{
}
}   // namespace f4m_1421cac30

// @f4 0x1421cac30
// Scaleform::GFx::AS3::Instances::fl_net::Socket::remotePortGet   as3_obj_net_socket.cpp:240
namespace f4m_1421cac40 {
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
namespace fl_net {

class Socket
{
public:
    void remotePortGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::remotePortGet() is not implemented"
void Socket::remotePortGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::remotePortGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cac40

// @f4 0x1421cac60
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::requestHeadersGet   as3_obj_net_urlrequest.cpp:280
namespace f4m_1421cac70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_net_URLRequest_requestHeadersGet(void*, Object*);

void* fl_net_URLRequest_requestHeadersGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_net_URLRequest_requestHeadersGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421cac70

// @f4 0x1421cac80
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::requestHeadersGet   as3_obj_net_urlrequest.cpp:209
namespace f4m_1421cac90 {
struct Array
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    Array* pObject;
};

struct URLRequest
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
    uint64_t base70;
    SPtr Headers;
};

void AS3_RefCountBaseGC_ReleaseInternal(void*);

void fl_net_URLRequest_requestHeadersGet(URLRequest* apArg1, SPtr& apArg2)
{
    SPtr* source = &apArg1->Headers;
    if (source == &apArg2)
        return;

    Array* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffff;

    Array* resultObject = apArg2.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            apArg2.pObject = (Array*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffff) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(resultObject);
        }
    }

    apArg2.pObject = source->pObject;
}
}   // namespace f4m_1421cac90

// @f4 0x1421cad00
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::requestHeadersSet   as3_obj_net_urlrequest.cpp:215
namespace f4m_1421cad10 {
extern unsigned char DAT_142ec9080[];
unsigned char AS3_VM_IsOfType(__int64, __int64, __int64, __int64);
void AS3_RefCountBaseGC_ReleaseInternal(__int64);
__int64 Impl_SparseArray_At(__int64, __int64);

void fl_net_URLRequest_requestHeadersSet(__int64 obj, __int64 unused, __int64 obj2)
{
    __int64 index;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    unsigned int value5;
    if (obj2 != 0) {
        index = 0;
        if ((unsigned __int64)*(__int64*)((char*)obj2 + 0x40) > (unsigned __int64)index) {
            do {
                ptr = *(__int64*)((char*)obj + 0x28);
                value = index;
                value2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x80) + 0x1a0);
                value3 = Impl_SparseArray_At(obj2 + 64, value);
                value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
                if (AS3_VM_IsOfType(value4, value3, (__int64)DAT_142ec9080, value2) == 0) goto done2;
                index = index + 1;
            } while ((unsigned __int64)index < (unsigned __int64)*(__int64*)((char*)obj2 + 0x40));
        }
    }
    if (obj2 != *(__int64*)((char*)obj + 0x78)) {
        if (obj2 != 0) {
            *(int*)((char*)obj2 + 0x20) = ((unsigned int)*(int*)((char*)obj2 + 0x20) + 1) & -1883242497;
        }
        ptr2 = *(__int64*)((char*)obj + 0x78);
        if (ptr2 != 0) {
            if (((unsigned char)ptr2 & 1) != 0) {
                *(__int64*)((char*)obj + 0x78) = ptr2 + -1;
                goto done;
            }
            value5 = *(int*)((char*)ptr2 + 0x20);
            if ((value5 & 4194303) != 0) {
                *(int*)((char*)ptr2 + 0x20) = value5 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(ptr2);
            }
        }
        done:
        *(__int64*)((char*)obj + 0x78) = obj2;
    }
    done2:
    return;
}
}   // namespace f4m_1421cad10

// @f4 0x1421cade0
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::send   as3_obj_net_sharedobject.cpp:444
namespace f4m_1421cadf0 {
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
namespace fl_net {

class SharedObject
{
public:
    void send(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::send() is not implemented"
void SharedObject::send(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::send() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cadf0

// @f4 0x1421cae10
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::setDirty   as3_obj_net_sharedobject.cpp:451
namespace f4m_1421cae20 {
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
namespace fl_net {

class SharedObject
{
public:
    void setDirty(const Value& result, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setDirty() is not implemented"
void SharedObject::setDirty(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setDirty() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cae20

// @f4 0x1421cae40
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::setProperty   as3_obj_net_sharedobject.cpp:458
namespace f4m_1421cae50 {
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
namespace fl_net {

class SharedObject
{
public:
    void setProperty(const Value& result, const ASString&, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setProperty() is not implemented"
void SharedObject::setProperty(const Value&, const ASString&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setProperty() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cae50

// @f4 0x1421cae70
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object    sf_hash.h:829
namespace f4m_1421cae80 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Object {};
}}}}

typedef GFx::AS3::Instances::fl::Object* ObjPtr;
typedef HashNode<ObjPtr, ObjPtr, IdentityHash<ObjPtr> > ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<ObjPtr, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421cae80
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421cae80

// @f4 0x1421cb130
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::sizeGet   as3_obj_net_sharedobject.cpp:379
namespace f4m_1421cb140 {
namespace Scaleform {
typedef unsigned long UInt32;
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
namespace fl_net {

class SharedObject
{
public:
    void sizeGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::sizeGet() is not implemented"
void SharedObject::sizeGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::sizeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb140

// @f4 0x1421cb160
// Scaleform::GFx::AS3::Instances::fl_net::Socket::timeoutGet   as3_obj_net_socket.cpp:247
namespace f4m_1421cb170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_timeoutGet()
{
}
}   // namespace f4m_1421cb170

// @f4 0x1421cb170
// Scaleform::GFx::AS3::Instances::fl_net::Socket::timeoutSet   as3_obj_net_socket.cpp:257
namespace f4m_1421cb180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_timeoutSet()
{
}
}   // namespace f4m_1421cb180

// @f4 0x1421cb430
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::uriGet   as3_obj_net_netconnection.cpp:153
namespace f4m_1421cb440 {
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
namespace fl_net {

class NetConnection
{
public:
    void uriGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::uriGet() is not implemented"
void NetConnection::uriGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::uriGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb440

// @f4 0x1421cb460
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::urlGet   as3_obj_net_urlrequest.cpp:238
namespace f4m_1421cb470 {
struct RefCounted_1421cb470
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421cb470
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421cb470* target;   
};

void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470* object);

void fl_net_URLRequest_urlGet(Owner_1421cb470* owner, RefCounted_1421cb470** slot)
{
    RefCounted_1421cb470* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421cb470* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_1421cb470

// @f4 0x1421cb4a0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::urlSet   as3_obj_net_urlrequest.cpp:244
namespace f4m_1421cb4b0 {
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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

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

    class URLRequest : public Object
    {
    public:
        void urlSet(Value const& result, ASString const& value);

        ASString Url;
    };

    // src: PC_PDB_2019 0x1421cb4b0
    void URLRequest::urlSet(Value const& result, ASString const& value)
    {
        Url = value;
    }
} } } } }
}   // namespace f4m_1421cb4b0

// @f4 0x1421cb4d0
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::useCacheGet   as3_obj_net_urlrequest.cpp:251
namespace f4m_1421cb4e0 {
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

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void useCacheGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheGet() is not implemented"
void URLRequest::useCacheGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb4e0

// @f4 0x1421cb500
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::useCacheSet   as3_obj_net_urlrequest.cpp:258
namespace f4m_1421cb510 {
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
namespace fl_net {

class URLRequest
{
public:
    void useCacheSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheSet() is not implemented"
void URLRequest::useCacheSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb510

// @f4 0x1421cb530
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::userAgentGet   as3_obj_net_urlrequest.cpp:265
namespace f4m_1421cb540 {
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
namespace fl_net {

class URLRequest
{
public:
    void userAgentGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentGet() is not implemented"
void URLRequest::userAgentGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb540

// @f4 0x1421cb560
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::userAgentSet   as3_obj_net_urlrequest.cpp:272
namespace f4m_1421cb570 {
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
namespace fl_net {

class URLRequest
{
public:
    void userAgentSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentSet() is not implemented"
void URLRequest::userAgentSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb570

// @f4 0x1421cb590
// Scaleform::GFx::AS3::Instances::fl_net::NetConnection::usingTLSGet   as3_obj_net_netconnection.cpp:160
namespace f4m_1421cb5a0 {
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

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void usingTLSGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::usingTLSGet() is not implemented"
void NetConnection::usingTLSGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::usingTLSGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb5a0

// @f4 0x1421cb5c0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeBoolean   as3_obj_net_socket.cpp:698
namespace f4m_1421cb5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeBoolean()
{
}
}   // namespace f4m_1421cb5d0

// @f4 0x1421cb5d0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeByte   as3_obj_net_socket.cpp:715
namespace f4m_1421cb5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeByte()
{
}
}   // namespace f4m_1421cb5e0

// @f4 0x1421cb5e0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeBytes   as3_obj_net_socket.cpp:732
namespace f4m_1421cb5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeBytes()
{
}
}   // namespace f4m_1421cb5f0

// @f4 0x1421cb5f0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeDouble   as3_obj_net_socket.cpp:774
namespace f4m_1421cb600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeDouble()
{
}
}   // namespace f4m_1421cb600

// @f4 0x1421cb600
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeFloat   as3_obj_net_socket.cpp:792
namespace f4m_1421cb610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeFloat()
{
}
}   // namespace f4m_1421cb610

// @f4 0x1421cb610
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeInt   as3_obj_net_socket.cpp:811
namespace f4m_1421cb620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeInt()
{
}
}   // namespace f4m_1421cb620

// @f4 0x1421cb620
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeMultiByte   as3_obj_net_socket.cpp:829
namespace f4m_1421cb630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeMultiByte()
{
}
}   // namespace f4m_1421cb630

// @f4 0x1421cb630
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeObject   as3_obj_net_socket.cpp:880
namespace f4m_1421cb640 {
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
namespace fl_net {

class Socket
{
public:
    void writeObject(const Value& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::writeObject() is not implemented"
void Socket::writeObject(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::writeObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb640

// @f4 0x1421cb660
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeShort   as3_obj_net_socket.cpp:887
namespace f4m_1421cb670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeShort()
{
}
}   // namespace f4m_1421cb670

// @f4 0x1421cb670
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUTF   as3_obj_net_socket.cpp:925
namespace f4m_1421cb680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUTF()
{
}
}   // namespace f4m_1421cb680

// @f4 0x1421cb680
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUTFBytes   as3_obj_net_socket.cpp:950
namespace f4m_1421cb690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUTFBytes()
{
}
}   // namespace f4m_1421cb690

// @f4 0x1421cb690
// Scaleform::GFx::AS3::Instances::fl_net::Socket::writeUnsignedInt   as3_obj_net_socket.cpp:907
namespace f4m_1421cb6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_net_Socket_writeUnsignedInt()
{
}
}   // namespace f4m_1421cb6a0

// @f4 0x142b19aa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b19ab0 {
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
}   // namespace f4m_142b19ab0

// @f4 0x142b19ae0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,2,bool>::Method''   as3_obj_net_netconnection.cpp:64
namespace f4m_142b19af0 {
struct StaticDispatchReceiver_142b19af0State {};
struct StaticDispatchReceiver_142b19af0Target {};
class StaticDispatchReceiver_142b19af0 : public StaticDispatchReceiver_142b19af0State, public StaticDispatchReceiver_142b19af0Target {
public:
    void fl_net_NetConnection_connectedGet(void* event);
};

extern void (StaticDispatchReceiver_142b19af0::*AS3_ThunkFunc0_Method_23)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method() {
    AS3_ThunkFunc0_Method_23 = &StaticDispatchReceiver_142b19af0::fl_net_NetConnection_connectedGet;
}
}   // namespace f4m_142b19af0

// @f4 0x142b19b10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,3,Scaleform::GFx::ASString>::Method''   as3_obj_net_netconnection.cpp:65
namespace f4m_142b19b20 {
struct StaticDispatchReceiver_142b19b20State {};
struct StaticDispatchReceiver_142b19b20Target {};
class StaticDispatchReceiver_142b19b20 : public StaticDispatchReceiver_142b19b20State, public StaticDispatchReceiver_142b19b20Target {
public:
    void fl_net_NetConnection_connectedProxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver_142b19b20::*AS3_ThunkFunc0_Method_24)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_2() {
    AS3_ThunkFunc0_Method_24 = &StaticDispatchReceiver_142b19b20::fl_net_NetConnection_connectedProxyTypeGet;
}
}   // namespace f4m_142b19b20

// @f4 0x142b19b40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,5,unsigned long>::Method''   as3_obj_net_netconnection.cpp:67
namespace f4m_142b19b50 {
struct StaticDispatchReceiver_142b19b50State {};
struct StaticDispatchReceiver_142b19b50Target {};
class StaticDispatchReceiver_142b19b50 : public StaticDispatchReceiver_142b19b50State, public StaticDispatchReceiver_142b19b50Target {
public:
    void fl_net_NetConnection_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver_142b19b50::*AS3_ThunkFunc0_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_3() {
    AS3_ThunkFunc0_Method_10 = &StaticDispatchReceiver_142b19b50::fl_net_NetConnection_objectEncodingGet;
}
}   // namespace f4m_142b19b50

// @f4 0x142b19b70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,7,Scaleform::GFx::ASString>::Method''   as3_obj_net_netconnection.cpp:69
namespace f4m_142b19b80 {
struct StaticDispatchReceiver_142b19b80State {};
struct StaticDispatchReceiver_142b19b80Target {};
class StaticDispatchReceiver_142b19b80 : public StaticDispatchReceiver_142b19b80State, public StaticDispatchReceiver_142b19b80Target {
public:
    void fl_net_NetConnection_proxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver_142b19b80::*AS3_ThunkFunc0_Method_25)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_4() {
    AS3_ThunkFunc0_Method_25 = &StaticDispatchReceiver_142b19b80::fl_net_NetConnection_proxyTypeGet;
}
}   // namespace f4m_142b19b80

// @f4 0x142b19ba0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,9,Scaleform::GFx::ASString>::Method''   as3_obj_net_netconnection.cpp:71
namespace f4m_142b19bb0 {
struct StaticDispatchReceiver_142b19bb0State {};
struct StaticDispatchReceiver_142b19bb0Target {};
class StaticDispatchReceiver_142b19bb0 : public StaticDispatchReceiver_142b19bb0State, public StaticDispatchReceiver_142b19bb0Target {
public:
    void fl_net_NetConnection_uriGet(void* event);
};

extern void (StaticDispatchReceiver_142b19bb0::*AS3_ThunkFunc0_Method_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_5() {
    AS3_ThunkFunc0_Method_26 = &StaticDispatchReceiver_142b19bb0::fl_net_NetConnection_uriGet;
}
}   // namespace f4m_142b19bb0

// @f4 0x142b19bd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,10,bool>::Method''   as3_obj_net_netconnection.cpp:72
namespace f4m_142b19be0 {
struct StaticDispatchReceiver_142b19be0State {};
struct StaticDispatchReceiver_142b19be0Target {};
class StaticDispatchReceiver_142b19be0 : public StaticDispatchReceiver_142b19be0State, public StaticDispatchReceiver_142b19be0Target {
public:
    void fl_net_NetConnection_usingTLSGet(void* event);
};

extern void (StaticDispatchReceiver_142b19be0::*AS3_ThunkFunc0_Method_27)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_6() {
    AS3_ThunkFunc0_Method_27 = &StaticDispatchReceiver_142b19be0::fl_net_NetConnection_usingTLSGet;
}
}   // namespace f4m_142b19be0

// @f4 0x142b19c00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_net_netconnection.cpp:62
namespace f4m_142b19c10 {
struct StaticDispatchReceiver_142b19c10State {};
struct StaticDispatchReceiver_142b19c10Target {};
class StaticDispatchReceiver_142b19c10 : public StaticDispatchReceiver_142b19c10State, public StaticDispatchReceiver_142b19c10Target {
public:
    void fl_net_NetConnection_clientGet(void* event);
};

extern void (StaticDispatchReceiver_142b19c10::*AS3_ThunkFunc0_Method_28)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_7() {
    AS3_ThunkFunc0_Method_28 = &StaticDispatchReceiver_142b19c10::fl_net_NetConnection_clientGet;
}
}   // namespace f4m_142b19c10

// @f4 0x142b19c30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,13,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_netconnection.cpp:75
namespace f4m_142b19c40 {
struct StaticDispatchReceiver_142b19c40State {};
struct StaticDispatchReceiver_142b19c40Target {};
class StaticDispatchReceiver_142b19c40 : public StaticDispatchReceiver_142b19c40State, public StaticDispatchReceiver_142b19c40Target {
public:
    void fl_net_NetConnection_close(void* event);
};

extern void (StaticDispatchReceiver_142b19c40::*AS3_ThunkFunc0_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_8() {
    AS3_ThunkFunc0_Method_16 = &StaticDispatchReceiver_142b19c40::fl_net_NetConnection_close;
}
}   // namespace f4m_142b19c40

// @f4 0x142b19c60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_net_sharedobject.cpp:305
namespace f4m_142b19c70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_SharedObject_dataGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_29)();

// stores a pointer to member
void init_Method_9()
{
    AS3_ThunkFunc0_Method_29 = &PmfOwner::fl_net_SharedObject_dataGet;
}
}   // namespace f4m_142b19c70

// @f4 0x142b19c90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,5,unsigned long>::Method''   as3_obj_net_sharedobject.cpp:308
namespace f4m_142b19ca0 {
struct StaticDispatchReceiver_142b19ca0State {};
struct StaticDispatchReceiver_142b19ca0Target {};
class StaticDispatchReceiver_142b19ca0 : public StaticDispatchReceiver_142b19ca0State, public StaticDispatchReceiver_142b19ca0Target {
public:
    void fl_net_SharedObject_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver_142b19ca0::*AS3_ThunkFunc0_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_10() {
    AS3_ThunkFunc0_Method_3 = &StaticDispatchReceiver_142b19ca0::fl_net_SharedObject_objectEncodingGet;
}
}   // namespace f4m_142b19ca0

// @f4 0x142b19cc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,7,unsigned long>::Method''   as3_obj_net_sharedobject.cpp:310
namespace f4m_142b19cd0 {
struct StaticDispatchReceiver_142b19cd0State {};
struct StaticDispatchReceiver_142b19cd0Target {};
class StaticDispatchReceiver_142b19cd0 : public StaticDispatchReceiver_142b19cd0State, public StaticDispatchReceiver_142b19cd0Target {
public:
    void fl_net_SharedObject_sizeGet(void* event);
};

extern void (StaticDispatchReceiver_142b19cd0::*AS3_ThunkFunc0_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_11() {
    AS3_ThunkFunc0_Method_5 = &StaticDispatchReceiver_142b19cd0::fl_net_SharedObject_sizeGet;
}
}   // namespace f4m_142b19cd0

// @f4 0x142b19cf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,8,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_sharedobject.cpp:311
namespace f4m_142b19d00 {
struct StaticDispatchReceiver_142b19d00State {};
struct StaticDispatchReceiver_142b19d00Target {};
class StaticDispatchReceiver_142b19d00 : public StaticDispatchReceiver_142b19d00State, public StaticDispatchReceiver_142b19d00Target {
public:
    void fl_net_SharedObject_clear(void* event);
};

extern void (StaticDispatchReceiver_142b19d00::*AS3_ThunkFunc0_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_12() {
    AS3_ThunkFunc0_Method_6 = &StaticDispatchReceiver_142b19d00::fl_net_SharedObject_clear;
}
}   // namespace f4m_142b19d00

// @f4 0x142b19d20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,9,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_sharedobject.cpp:312
namespace f4m_142b19d30 {
struct StaticDispatchReceiver_142b19d30State {};
struct StaticDispatchReceiver_142b19d30Target {};
class StaticDispatchReceiver_142b19d30 : public StaticDispatchReceiver_142b19d30State, public StaticDispatchReceiver_142b19d30Target {
public:
    void fl_net_SharedObject_close(void* event);
};

extern void (StaticDispatchReceiver_142b19d30::*AS3_ThunkFunc0_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_13() {
    AS3_ThunkFunc0_Method_7 = &StaticDispatchReceiver_142b19d30::fl_net_SharedObject_close;
}
}   // namespace f4m_142b19d30

// @f4 0x142b19d50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_net_sharedobject.cpp:303
namespace f4m_142b19d60 {
struct StaticDispatchReceiver_142b19d60State {};
struct StaticDispatchReceiver_142b19d60Target {};
class StaticDispatchReceiver_142b19d60 : public StaticDispatchReceiver_142b19d60State, public StaticDispatchReceiver_142b19d60Target {
public:
    void fl_net_SharedObject_clientGet(void* event);
};

extern void (StaticDispatchReceiver_142b19d60::*AS3_ThunkFunc0_Method_30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_14() {
    AS3_ThunkFunc0_Method_30 = &StaticDispatchReceiver_142b19d60::fl_net_SharedObject_clientGet;
}
}   // namespace f4m_142b19d60

// @f4 0x142b19d80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,1,unsigned long>::Method''   as3_obj_net_socket.cpp:81
namespace f4m_142b19d90 {
struct StaticDispatchReceiver_142b19d90State {};
struct StaticDispatchReceiver_142b19d90Target {};
class StaticDispatchReceiver_142b19d90 : public StaticDispatchReceiver_142b19d90State, public StaticDispatchReceiver_142b19d90Target {
public:
    void fl_net_Socket_bytesPendingGet(void* event);
};

extern void (StaticDispatchReceiver_142b19d90::*AS3_ThunkFunc0_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_15() {
    AS3_ThunkFunc0_Method_4 = &StaticDispatchReceiver_142b19d90::fl_net_Socket_bytesPendingGet;
}
}   // namespace f4m_142b19d90

// @f4 0x142b19db0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,2,bool>::Method''   as3_obj_net_socket.cpp:82
namespace f4m_142b19dc0 {
struct StaticDispatchReceiver_142b19dc0State {};
struct StaticDispatchReceiver_142b19dc0Target {};
class StaticDispatchReceiver_142b19dc0 : public StaticDispatchReceiver_142b19dc0State, public StaticDispatchReceiver_142b19dc0Target {
public:
    void fl_net_Socket_connectedGet(void* event);
};

extern void (StaticDispatchReceiver_142b19dc0::*AS3_ThunkFunc0_Method_31)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_16() {
    AS3_ThunkFunc0_Method_31 = &StaticDispatchReceiver_142b19dc0::fl_net_Socket_connectedGet;
}
}   // namespace f4m_142b19dc0

// @f4 0x142b19de0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,3,Scaleform::GFx::ASString>::Method''   as3_obj_net_socket.cpp:83
namespace f4m_142b19df0 {
struct StaticDispatchReceiver_142b19df0State {};
struct StaticDispatchReceiver_142b19df0Target {};
class StaticDispatchReceiver_142b19df0 : public StaticDispatchReceiver_142b19df0State, public StaticDispatchReceiver_142b19df0Target {
public:
    void fl_net_Socket_endianGet(void* event);
};

extern void (StaticDispatchReceiver_142b19df0::*AS3_ThunkFunc0_Method_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_17() {
    AS3_ThunkFunc0_Method_32 = &StaticDispatchReceiver_142b19df0::fl_net_Socket_endianGet;
}
}   // namespace f4m_142b19df0

// @f4 0x142b19e10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,5,Scaleform::GFx::ASString>::Method''   as3_obj_net_socket.cpp:85
namespace f4m_142b19e20 {
struct StaticDispatchReceiver_142b19e20State {};
struct StaticDispatchReceiver_142b19e20Target {};
class StaticDispatchReceiver_142b19e20 : public StaticDispatchReceiver_142b19e20State, public StaticDispatchReceiver_142b19e20Target {
public:
    void fl_net_Socket_localAddressGet(void* event);
};

extern void (StaticDispatchReceiver_142b19e20::*AS3_ThunkFunc0_Method_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_18() {
    AS3_ThunkFunc0_Method_33 = &StaticDispatchReceiver_142b19e20::fl_net_Socket_localAddressGet;
}
}   // namespace f4m_142b19e20

// @f4 0x142b19e40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,6,long>::Method''   as3_obj_net_socket.cpp:86
namespace f4m_142b19e50 {
struct StaticDispatchReceiver_142b19e50State {};
struct StaticDispatchReceiver_142b19e50Target {};
class StaticDispatchReceiver_142b19e50 : public StaticDispatchReceiver_142b19e50State, public StaticDispatchReceiver_142b19e50Target {
public:
    void fl_net_Socket_localPortGet(void* event);
};

extern void (StaticDispatchReceiver_142b19e50::*AS3_ThunkFunc0_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_19() {
    AS3_ThunkFunc0_Method_8 = &StaticDispatchReceiver_142b19e50::fl_net_Socket_localPortGet;
}
}   // namespace f4m_142b19e50

// @f4 0x142b19e70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,7,unsigned long>::Method''   as3_obj_net_socket.cpp:87
namespace f4m_142b19e80 {
struct StaticDispatchReceiver_142b19e80State {};
struct StaticDispatchReceiver_142b19e80Target {};
class StaticDispatchReceiver_142b19e80 : public StaticDispatchReceiver_142b19e80State, public StaticDispatchReceiver_142b19e80Target {
public:
    void fl_net_Socket_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver_142b19e80::*AS3_ThunkFunc0_Method_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_20() {
    AS3_ThunkFunc0_Method_9 = &StaticDispatchReceiver_142b19e80::fl_net_Socket_objectEncodingGet;
}
}   // namespace f4m_142b19e80

// @f4 0x142b19ea0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,9,Scaleform::GFx::ASString>::Method''   as3_obj_net_socket.cpp:89
namespace f4m_142b19eb0 {
struct StaticDispatchReceiver_142b19eb0State {};
struct StaticDispatchReceiver_142b19eb0Target {};
class StaticDispatchReceiver_142b19eb0 : public StaticDispatchReceiver_142b19eb0State, public StaticDispatchReceiver_142b19eb0Target {
public:
    void fl_net_Socket_remoteAddressGet(void* event);
};

extern void (StaticDispatchReceiver_142b19eb0::*AS3_ThunkFunc0_Method_34)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_21() {
    AS3_ThunkFunc0_Method_34 = &StaticDispatchReceiver_142b19eb0::fl_net_Socket_remoteAddressGet;
}
}   // namespace f4m_142b19eb0

// @f4 0x142b19ed0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,10,long>::Method''   as3_obj_net_socket.cpp:90
namespace f4m_142b19ee0 {
struct StaticDispatchReceiver_142b19ee0State {};
struct StaticDispatchReceiver_142b19ee0Target {};
class StaticDispatchReceiver_142b19ee0 : public StaticDispatchReceiver_142b19ee0State, public StaticDispatchReceiver_142b19ee0Target {
public:
    void fl_net_Socket_remotePortGet(void* event);
};

extern void (StaticDispatchReceiver_142b19ee0::*AS3_ThunkFunc0_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_22() {
    AS3_ThunkFunc0_Method_11 = &StaticDispatchReceiver_142b19ee0::fl_net_Socket_remotePortGet;
}
}   // namespace f4m_142b19ee0

// @f4 0x142b19f00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,0,unsigned long>::Method''   as3_obj_net_socket.cpp:80
namespace f4m_142b19f10 {
struct StaticDispatchReceiver_142b19f10State {};
struct StaticDispatchReceiver_142b19f10Target {};
class StaticDispatchReceiver_142b19f10 : public StaticDispatchReceiver_142b19f10State, public StaticDispatchReceiver_142b19f10Target {
public:
    void fl_net_Socket_bytesAvailableGet(void* event);
};

extern void (StaticDispatchReceiver_142b19f10::*AS3_ThunkFunc0_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_23() {
    AS3_ThunkFunc0_Method_2 = &StaticDispatchReceiver_142b19f10::fl_net_Socket_bytesAvailableGet;
}
}   // namespace f4m_142b19f10

// @f4 0x142b19f30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,16,bool>::Method''   as3_obj_net_socket.cpp:96
namespace f4m_142b19f40 {
struct StaticDispatchReceiver_142b19f40State {};
struct StaticDispatchReceiver_142b19f40Target {};
class StaticDispatchReceiver_142b19f40 : public StaticDispatchReceiver_142b19f40State, public StaticDispatchReceiver_142b19f40Target {
public:
    void fl_net_Socket_readBoolean(void* event);
};

extern void (StaticDispatchReceiver_142b19f40::*AS3_ThunkFunc0_Method_35)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_24() {
    AS3_ThunkFunc0_Method_35 = &StaticDispatchReceiver_142b19f40::fl_net_Socket_readBoolean;
}
}   // namespace f4m_142b19f40

// @f4 0x142b19f60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,17,long>::Method''   as3_obj_net_socket.cpp:97
namespace f4m_142b19f70 {
struct StaticDispatchReceiver_142b19f70State {};
struct StaticDispatchReceiver_142b19f70Target {};
class StaticDispatchReceiver_142b19f70 : public StaticDispatchReceiver_142b19f70State, public StaticDispatchReceiver_142b19f70Target {
public:
    void fl_net_Socket_readByte(void* event);
};

extern void (StaticDispatchReceiver_142b19f70::*AS3_ThunkFunc0_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_25() {
    AS3_ThunkFunc0_Method_15 = &StaticDispatchReceiver_142b19f70::fl_net_Socket_readByte;
}
}   // namespace f4m_142b19f70

// @f4 0x142b19f90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,19,double>::Method''   as3_obj_net_socket.cpp:99
namespace f4m_142b19fa0 {
struct StaticDispatchReceiver_142b19fa0State {};
struct StaticDispatchReceiver_142b19fa0Target {};
class StaticDispatchReceiver_142b19fa0 : public StaticDispatchReceiver_142b19fa0State, public StaticDispatchReceiver_142b19fa0Target {
public:
    void fl_net_Socket_readDouble(void* event);
};

extern void (StaticDispatchReceiver_142b19fa0::*AS3_ThunkFunc0_Method_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_26() {
    AS3_ThunkFunc0_Method_36 = &StaticDispatchReceiver_142b19fa0::fl_net_Socket_readDouble;
}
}   // namespace f4m_142b19fa0

// @f4 0x142b19fc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,20,double>::Method''   as3_obj_net_socket.cpp:100
namespace f4m_142b19fd0 {
struct StaticDispatchReceiver_142b19fd0State {};
struct StaticDispatchReceiver_142b19fd0Target {};
class StaticDispatchReceiver_142b19fd0 : public StaticDispatchReceiver_142b19fd0State, public StaticDispatchReceiver_142b19fd0Target {
public:
    void fl_net_Socket_readFloat(void* event);
};

extern void (StaticDispatchReceiver_142b19fd0::*AS3_ThunkFunc0_Method_37)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_27() {
    AS3_ThunkFunc0_Method_37 = &StaticDispatchReceiver_142b19fd0::fl_net_Socket_readFloat;
}
}   // namespace f4m_142b19fd0

// @f4 0x142b19ff0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,21,long>::Method''   as3_obj_net_socket.cpp:101
namespace f4m_142b1a000 {
struct StaticDispatchReceiver_142b1a000State {};
struct StaticDispatchReceiver_142b1a000Target {};
class StaticDispatchReceiver_142b1a000 : public StaticDispatchReceiver_142b1a000State, public StaticDispatchReceiver_142b1a000Target {
public:
    void fl_net_Socket_readInt(void* event);
};

extern void (StaticDispatchReceiver_142b1a000::*AS3_ThunkFunc0_Method_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_28() {
    AS3_ThunkFunc0_Method_18 = &StaticDispatchReceiver_142b1a000::fl_net_Socket_readInt;
}
}   // namespace f4m_142b1a000

// @f4 0x142b1a020
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,23,Scaleform::GFx::AS3::Value>::Method''   as3_obj_net_socket.cpp:103
namespace f4m_142b1a030 {
struct StaticDispatchReceiver_142b1a030State {};
struct StaticDispatchReceiver_142b1a030Target {};
class StaticDispatchReceiver_142b1a030 : public StaticDispatchReceiver_142b1a030State, public StaticDispatchReceiver_142b1a030Target {
public:
    void fl_net_Socket_readObject(void* event);
};

extern void (StaticDispatchReceiver_142b1a030::*AS3_ThunkFunc0_Method_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_29() {
    AS3_ThunkFunc0_Method_19 = &StaticDispatchReceiver_142b1a030::fl_net_Socket_readObject;
}
}   // namespace f4m_142b1a030

// @f4 0x142b1a050
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,24,long>::Method''   as3_obj_net_socket.cpp:104
namespace f4m_142b1a060 {
struct StaticDispatchReceiver_142b1a060State {};
struct StaticDispatchReceiver_142b1a060Target {};
class StaticDispatchReceiver_142b1a060 : public StaticDispatchReceiver_142b1a060State, public StaticDispatchReceiver_142b1a060Target {
public:
    void fl_net_Socket_readShort(void* event);
};

extern void (StaticDispatchReceiver_142b1a060::*AS3_ThunkFunc0_Method_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_30() {
    AS3_ThunkFunc0_Method_20 = &StaticDispatchReceiver_142b1a060::fl_net_Socket_readShort;
}
}   // namespace f4m_142b1a060

// @f4 0x142b1a080
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,25,unsigned long>::Method''   as3_obj_net_socket.cpp:105
namespace f4m_142b1a090 {
struct StaticDispatchReceiver_142b1a090State {};
struct StaticDispatchReceiver_142b1a090Target {};
class StaticDispatchReceiver_142b1a090 : public StaticDispatchReceiver_142b1a090State, public StaticDispatchReceiver_142b1a090Target {
public:
    void fl_net_Socket_readUnsignedByte(void* event);
};

extern void (StaticDispatchReceiver_142b1a090::*AS3_ThunkFunc0_Method_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_31() {
    AS3_ThunkFunc0_Method_21 = &StaticDispatchReceiver_142b1a090::fl_net_Socket_readUnsignedByte;
}
}   // namespace f4m_142b1a090

// @f4 0x142b1a0b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,26,unsigned long>::Method''   as3_obj_net_socket.cpp:106
namespace f4m_142b1a0c0 {
struct StaticDispatchReceiver_142b1a0c0State {};
struct StaticDispatchReceiver_142b1a0c0Target {};
class StaticDispatchReceiver_142b1a0c0 : public StaticDispatchReceiver_142b1a0c0State, public StaticDispatchReceiver_142b1a0c0Target {
public:
    void fl_net_Socket_readUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver_142b1a0c0::*AS3_ThunkFunc0_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_32() {
    AS3_ThunkFunc0_Method_38 = &StaticDispatchReceiver_142b1a0c0::fl_net_Socket_readUnsignedInt;
}
}   // namespace f4m_142b1a0c0

// @f4 0x142b1a0e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,27,unsigned long>::Method''   as3_obj_net_socket.cpp:107
namespace f4m_142b1a0f0 {
struct StaticDispatchReceiver_142b1a0f0State {};
struct StaticDispatchReceiver_142b1a0f0Target {};
class StaticDispatchReceiver_142b1a0f0 : public StaticDispatchReceiver_142b1a0f0State, public StaticDispatchReceiver_142b1a0f0Target {
public:
    void fl_net_Socket_readUnsignedShort(void* event);
};

extern void (StaticDispatchReceiver_142b1a0f0::*AS3_ThunkFunc0_Method_22)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_33() {
    AS3_ThunkFunc0_Method_22 = &StaticDispatchReceiver_142b1a0f0::fl_net_Socket_readUnsignedShort;
}
}   // namespace f4m_142b1a0f0

// @f4 0x142b1a110
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,28,Scaleform::GFx::ASString>::Method''   as3_obj_net_socket.cpp:108
namespace f4m_142b1a120 {
struct StaticDispatchReceiver_142b1a120State {};
struct StaticDispatchReceiver_142b1a120Target {};
class StaticDispatchReceiver_142b1a120 : public StaticDispatchReceiver_142b1a120State, public StaticDispatchReceiver_142b1a120Target {
public:
    void fl_net_Socket_readUTF(void* event);
};

extern void (StaticDispatchReceiver_142b1a120::*AS3_ThunkFunc0_Method_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_34() {
    AS3_ThunkFunc0_Method_39 = &StaticDispatchReceiver_142b1a120::fl_net_Socket_readUTF;
}
}   // namespace f4m_142b1a120

// @f4 0x142b1a140
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,11,unsigned long>::Method''   as3_obj_net_socket.cpp:91
namespace f4m_142b1a150 {
struct StaticDispatchReceiver_142b1a150State {};
struct StaticDispatchReceiver_142b1a150Target {};
class StaticDispatchReceiver_142b1a150 : public StaticDispatchReceiver_142b1a150State, public StaticDispatchReceiver_142b1a150Target {
public:
    void fl_net_Socket_timeoutGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a150::*AS3_ThunkFunc0_Method_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_35() {
    AS3_ThunkFunc0_Method_12 = &StaticDispatchReceiver_142b1a150::fl_net_Socket_timeoutGet;
}
}   // namespace f4m_142b1a150

// @f4 0x142b1a170
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,13,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_socket.cpp:93
namespace f4m_142b1a180 {
struct StaticDispatchReceiver_142b1a180State {};
struct StaticDispatchReceiver_142b1a180Target {};
class StaticDispatchReceiver_142b1a180 : public StaticDispatchReceiver_142b1a180State, public StaticDispatchReceiver_142b1a180Target {
public:
    void fl_net_Socket_close(void* event);
};

extern void (StaticDispatchReceiver_142b1a180::*AS3_ThunkFunc0_Method_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_36() {
    AS3_ThunkFunc0_Method_13 = &StaticDispatchReceiver_142b1a180::fl_net_Socket_close;
}
}   // namespace f4m_142b1a180

// @f4 0x142b1a1a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,15,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_socket.cpp:95
namespace f4m_142b1a1b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_Socket_flush();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_14)();

// stores a pointer to member
void init_Method_37()
{
    AS3_ThunkFunc0_Method_14 = &PmfOwner::fl_net_Socket_flush;
}
}   // namespace f4m_142b1a1b0

// @f4 0x142b1a1d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,1,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_net_urlloader.cpp:41
namespace f4m_142b1a1e0 {
struct StaticDispatchReceiver_142b1a1e0State {};
struct StaticDispatchReceiver_142b1a1e0Target {};
class StaticDispatchReceiver_142b1a1e0 : public StaticDispatchReceiver_142b1a1e0State, public StaticDispatchReceiver_142b1a1e0Target {
public:
    void fl_net_URLLoader_close(void* event);
};

extern void (StaticDispatchReceiver_142b1a1e0::*AS3_ThunkFunc0_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_38() {
    AS3_ThunkFunc0_Method = &StaticDispatchReceiver_142b1a1e0::fl_net_URLLoader_close;
}
}   // namespace f4m_142b1a1e0

// @f4 0x142b1a200
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,2,bool>::Method''   as3_obj_net_urlrequest.cpp:61
namespace f4m_142b1a210 {
struct StaticDispatchReceiver_142b1a210State {};
struct StaticDispatchReceiver_142b1a210Target {};
class StaticDispatchReceiver_142b1a210 : public StaticDispatchReceiver_142b1a210State, public StaticDispatchReceiver_142b1a210Target {
public:
    void fl_net_URLRequest_cacheResponseGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a210::*AS3_ThunkFunc0_Method_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_39() {
    AS3_ThunkFunc0_Method_40 = &StaticDispatchReceiver_142b1a210::fl_net_URLRequest_cacheResponseGet;
}
}   // namespace f4m_142b1a210

// @f4 0x142b1a230
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,4,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlrequest.cpp:63
namespace f4m_142b1a240 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_contentTypeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_41)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc0_Method_41 = &PmfOwner::fl_net_URLRequest_contentTypeGet;
}
}   // namespace f4m_142b1a240

// @f4 0x142b1a260
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,6,Scaleform::GFx::AS3::Value>::Method''   as3_obj_net_urlrequest.cpp:65
namespace f4m_142b1a270 {
struct StaticDispatchReceiver_142b1a270State {};
struct StaticDispatchReceiver_142b1a270Target {};
class StaticDispatchReceiver_142b1a270 : public StaticDispatchReceiver_142b1a270State, public StaticDispatchReceiver_142b1a270Target {
public:
    void fl_net_URLRequest_dataGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a270::*AS3_ThunkFunc0_Method_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_41() {
    AS3_ThunkFunc0_Method_17 = &StaticDispatchReceiver_142b1a270::fl_net_URLRequest_dataGet;
}
}   // namespace f4m_142b1a270

// @f4 0x142b1a290
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,8,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlrequest.cpp:67
namespace f4m_142b1a2a0 {
struct StaticDispatchReceiver_142b1a2a0State {};
struct StaticDispatchReceiver_142b1a2a0Target {};
class StaticDispatchReceiver_142b1a2a0 : public StaticDispatchReceiver_142b1a2a0State, public StaticDispatchReceiver_142b1a2a0Target {
public:
    void fl_net_URLRequest_digestGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a2a0::*AS3_ThunkFunc0_Method_42)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_42() {
    AS3_ThunkFunc0_Method_42 = &StaticDispatchReceiver_142b1a2a0::fl_net_URLRequest_digestGet;
}
}   // namespace f4m_142b1a2a0

// @f4 0x142b1a2c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,10,bool>::Method''   as3_obj_net_urlrequest.cpp:69
namespace f4m_142b1a2d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_followRedirectsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_43)();

// stores a pointer to member
void init_Method_43()
{
    AS3_ThunkFunc0_Method_43 = &PmfOwner::fl_net_URLRequest_followRedirectsGet;
}
}   // namespace f4m_142b1a2d0

// @f4 0x142b1a2f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,0,bool>::Method''   as3_obj_net_urlrequest.cpp:59
namespace f4m_142b1a300 {
struct StaticDispatchReceiver_142b1a300State {};
struct StaticDispatchReceiver_142b1a300Target {};
class StaticDispatchReceiver_142b1a300 : public StaticDispatchReceiver_142b1a300State, public StaticDispatchReceiver_142b1a300Target {
public:
    void fl_net_URLRequest_authenticateGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a300::*AS3_ThunkFunc0_Method_44)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_44() {
    AS3_ThunkFunc0_Method_44 = &StaticDispatchReceiver_142b1a300::fl_net_URLRequest_authenticateGet;
}
}   // namespace f4m_142b1a300

// @f4 0x142b1a320
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_net_urlrequest.cpp:75
namespace f4m_142b1a330 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_requestHeadersGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_45)();

// stores a pointer to member
void init_Method_45()
{
    AS3_ThunkFunc0_Method_45 = &PmfOwner::fl_net_URLRequest_requestHeadersGet;
}
}   // namespace f4m_142b1a330

// @f4 0x142b1a350
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,18,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlrequest.cpp:77
namespace f4m_142b1a360 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_urlGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_46)();

// stores a pointer to member
void init_Method_46()
{
    AS3_ThunkFunc0_Method_46 = &PmfOwner::fl_net_URLRequest_urlGet;
}
}   // namespace f4m_142b1a360

// @f4 0x142b1a380
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,20,bool>::Method''   as3_obj_net_urlrequest.cpp:79
namespace f4m_142b1a390 {
struct StaticDispatchReceiver_142b1a390State {};
struct StaticDispatchReceiver_142b1a390Target {};
class StaticDispatchReceiver_142b1a390 : public StaticDispatchReceiver_142b1a390State, public StaticDispatchReceiver_142b1a390Target {
public:
    void fl_net_URLRequest_useCacheGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a390::*AS3_ThunkFunc0_Method_47)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_47() {
    AS3_ThunkFunc0_Method_47 = &StaticDispatchReceiver_142b1a390::fl_net_URLRequest_useCacheGet;
}
}   // namespace f4m_142b1a390

// @f4 0x142b1a3b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,22,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlrequest.cpp:81
namespace f4m_142b1a3c0 {
struct StaticDispatchReceiver_142b1a3c0State {};
struct StaticDispatchReceiver_142b1a3c0Target {};
class StaticDispatchReceiver_142b1a3c0 : public StaticDispatchReceiver_142b1a3c0State, public StaticDispatchReceiver_142b1a3c0Target {
public:
    void fl_net_URLRequest_userAgentGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a3c0::*AS3_ThunkFunc0_Method_48)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_48() {
    AS3_ThunkFunc0_Method_48 = &StaticDispatchReceiver_142b1a3c0::fl_net_URLRequest_userAgentGet;
}
}   // namespace f4m_142b1a3c0

// @f4 0x142b1a3e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,12,bool>::Method''   as3_obj_net_urlrequest.cpp:71
namespace f4m_142b1a3f0 {
struct StaticDispatchReceiver_142b1a3f0State {};
struct StaticDispatchReceiver_142b1a3f0Target {};
class StaticDispatchReceiver_142b1a3f0 : public StaticDispatchReceiver_142b1a3f0State, public StaticDispatchReceiver_142b1a3f0Target {
public:
    void fl_net_URLRequest_manageCookiesGet(void* event);
};

extern void (StaticDispatchReceiver_142b1a3f0::*AS3_ThunkFunc0_Method_49)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_49() {
    AS3_ThunkFunc0_Method_49 = &StaticDispatchReceiver_142b1a3f0::fl_net_URLRequest_manageCookiesGet;
}
}   // namespace f4m_142b1a3f0

// @f4 0x142b1a410
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,14,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlrequest.cpp:73
namespace f4m_142b1a420 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_methodGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_50)();

// stores a pointer to member
void init_Method_50()
{
    AS3_ThunkFunc0_Method_50 = &PmfOwner::fl_net_URLRequest_methodGet;
}
}   // namespace f4m_142b1a420

// @f4 0x142b1a440
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::URLVariables,1,Scaleform::GFx::ASString>::Method''   as3_obj_net_urlvariables.cpp:35
namespace f4m_142b1a450 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLVariables_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_51)();

// stores a pointer to member
void init_Method_51()
{
    AS3_ThunkFunc0_Method_51 = &PmfOwner::fl_net_URLVariables_toString;
}
}   // namespace f4m_142b1a450

// @f4 0x142b1a470
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_net_netconnection.cpp:63
namespace f4m_142b1a480 {
struct StaticDispatchReceiver_142b1a480State {};
struct StaticDispatchReceiver_142b1a480Target {};
class StaticDispatchReceiver_142b1a480 : public StaticDispatchReceiver_142b1a480State, public StaticDispatchReceiver_142b1a480Target {
public:
    void fl_net_NetConnection_clientSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a480::*AS3_ThunkFunc1_Method_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_52() {
    AS3_ThunkFunc1_Method_20 = &StaticDispatchReceiver_142b1a480::fl_net_NetConnection_clientSet;
}
}   // namespace f4m_142b1a480

// @f4 0x142b1a4a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,4,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_netconnection.cpp:66
namespace f4m_142b1a4b0 {
struct StaticDispatchReceiver_142b1a4b0State {};
struct StaticDispatchReceiver_142b1a4b0Target {};
class StaticDispatchReceiver_142b1a4b0 : public StaticDispatchReceiver_142b1a4b0State, public StaticDispatchReceiver_142b1a4b0Target {
public:
    void fl_net_NetConnection_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a4b0::*AS3_ThunkFunc1_Method_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_53() {
    AS3_ThunkFunc1_Method_13 = &StaticDispatchReceiver_142b1a4b0::fl_net_NetConnection_defaultObjectEncodingSet;
}
}   // namespace f4m_142b1a4b0

// @f4 0x142b1a4d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_netconnection.cpp:68
namespace f4m_142b1a4e0 {
struct StaticDispatchReceiver_142b1a4e0State {};
struct StaticDispatchReceiver_142b1a4e0Target {};
class StaticDispatchReceiver_142b1a4e0 : public StaticDispatchReceiver_142b1a4e0State, public StaticDispatchReceiver_142b1a4e0Target {
public:
    void fl_net_NetConnection_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a4e0::*AS3_ThunkFunc1_Method_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_54() {
    AS3_ThunkFunc1_Method_14 = &StaticDispatchReceiver_142b1a4e0::fl_net_NetConnection_objectEncodingSet;
}
}   // namespace f4m_142b1a4e0

// @f4 0x142b1a500
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_netconnection.cpp:70
namespace f4m_142b1a510 {
struct StaticDispatchReceiver_142b1a510State {};
struct StaticDispatchReceiver_142b1a510Target {};
class StaticDispatchReceiver_142b1a510 : public StaticDispatchReceiver_142b1a510State, public StaticDispatchReceiver_142b1a510Target {
public:
    void fl_net_NetConnection_proxyTypeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a510::*AS3_ThunkFunc1_Method_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_55() {
    AS3_ThunkFunc1_Method_21 = &StaticDispatchReceiver_142b1a510::fl_net_NetConnection_proxyTypeSet;
}
}   // namespace f4m_142b1a510

// @f4 0x142b1a530
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_net_sharedobject.cpp:304
namespace f4m_142b1a540 {
struct StaticDispatchReceiver_142b1a540State {};
struct StaticDispatchReceiver_142b1a540Target {};
class StaticDispatchReceiver_142b1a540 : public StaticDispatchReceiver_142b1a540State, public StaticDispatchReceiver_142b1a540Target {
public:
    void fl_net_SharedObject_clientSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a540::*AS3_ThunkFunc1_Method_22)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_56() {
    AS3_ThunkFunc1_Method_22 = &StaticDispatchReceiver_142b1a540::fl_net_SharedObject_clientSet;
}
}   // namespace f4m_142b1a540

// @f4 0x142b1a560
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_sharedobject.cpp:306
namespace f4m_142b1a570 {
struct StaticDispatchReceiver_142b1a570State {};
struct StaticDispatchReceiver_142b1a570Target {};
class StaticDispatchReceiver_142b1a570 : public StaticDispatchReceiver_142b1a570State, public StaticDispatchReceiver_142b1a570Target {
public:
    void fl_net_SharedObject_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a570::*AS3_ThunkFunc1_Method_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_57() {
    AS3_ThunkFunc1_Method_9 = &StaticDispatchReceiver_142b1a570::fl_net_SharedObject_defaultObjectEncodingSet;
}
}   // namespace f4m_142b1a570

// @f4 0x142b1a590
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,4,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_net_sharedobject.cpp:307
namespace f4m_142b1a5a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_SharedObject_fpsSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_10)();

// stores a pointer to member
void init_Method_58()
{
    AS3_ThunkFunc1_Method_10 = &PmfOwner::fl_net_SharedObject_fpsSet;
}
}   // namespace f4m_142b1a5a0

// @f4 0x142b1a5c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,6,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_sharedobject.cpp:309
namespace f4m_142b1a5d0 {
struct StaticDispatchReceiver_142b1a5d0State {};
struct StaticDispatchReceiver_142b1a5d0Target {};
class StaticDispatchReceiver_142b1a5d0 : public StaticDispatchReceiver_142b1a5d0State, public StaticDispatchReceiver_142b1a5d0Target {
public:
    void fl_net_SharedObject_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a5d0::*AS3_ThunkFunc1_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_59() {
    AS3_ThunkFunc1_Method_11 = &StaticDispatchReceiver_142b1a5d0::fl_net_SharedObject_objectEncodingSet;
}
}   // namespace f4m_142b1a5d0

// @f4 0x142b1a5f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,11,Scaleform::GFx::ASString,long>::Method''   as3_obj_net_sharedobject.cpp:314
namespace f4m_142b1a600 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_SharedObject_flush();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_23)();

// stores a pointer to member
void init_Method_60()
{
    AS3_ThunkFunc1_Method_23 = &PmfOwner::fl_net_SharedObject_flush;
}
}   // namespace f4m_142b1a600

// @f4 0x142b1a620
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_sharedobject.cpp:316
namespace f4m_142b1a630 {
struct StaticDispatchReceiver_142b1a630State {};
struct StaticDispatchReceiver_142b1a630Target {};
class StaticDispatchReceiver_142b1a630 : public StaticDispatchReceiver_142b1a630State, public StaticDispatchReceiver_142b1a630Target {
public:
    void fl_net_SharedObject_setDirty(void* event);
};

extern void (StaticDispatchReceiver_142b1a630::*AS3_ThunkFunc1_Method_24)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_61() {
    AS3_ThunkFunc1_Method_24 = &StaticDispatchReceiver_142b1a630::fl_net_SharedObject_setDirty;
}
}   // namespace f4m_142b1a630

// @f4 0x142b1a650
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_socket.cpp:84
namespace f4m_142b1a660 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_Socket_endianSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_25)();

// stores a pointer to member
void init_Method_62()
{
    AS3_ThunkFunc1_Method_25 = &PmfOwner::fl_net_Socket_endianSet;
}
}   // namespace f4m_142b1a660

// @f4 0x142b1a680
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,8,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_socket.cpp:88
namespace f4m_142b1a690 {
struct StaticDispatchReceiver_142b1a690State {};
struct StaticDispatchReceiver_142b1a690Target {};
class StaticDispatchReceiver_142b1a690 : public StaticDispatchReceiver_142b1a690State, public StaticDispatchReceiver_142b1a690Target {
public:
    void fl_net_Socket_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a690::*AS3_ThunkFunc1_Method_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_63() {
    AS3_ThunkFunc1_Method_12 = &StaticDispatchReceiver_142b1a690::fl_net_Socket_objectEncodingSet;
}
}   // namespace f4m_142b1a690

// @f4 0x142b1a6b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,29,Scaleform::GFx::ASString,unsigned long>::Method''   as3_obj_net_socket.cpp:109
namespace f4m_142b1a6c0 {
struct StaticDispatchReceiver_142b1a6c0State {};
struct StaticDispatchReceiver_142b1a6c0Target {};
class StaticDispatchReceiver_142b1a6c0 : public StaticDispatchReceiver_142b1a6c0State, public StaticDispatchReceiver_142b1a6c0Target {
public:
    void fl_net_Socket_readUTFBytes(void* event);
};

extern void (StaticDispatchReceiver_142b1a6c0::*AS3_ThunkFunc1_Method_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_64() {
    AS3_ThunkFunc1_Method_26 = &StaticDispatchReceiver_142b1a6c0::fl_net_Socket_readUTFBytes;
}
}   // namespace f4m_142b1a6c0

// @f4 0x142b1a6e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,30,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_socket.cpp:110
namespace f4m_142b1a6f0 {
struct StaticDispatchReceiver_142b1a6f0State {};
struct StaticDispatchReceiver_142b1a6f0Target {};
class StaticDispatchReceiver_142b1a6f0 : public StaticDispatchReceiver_142b1a6f0State, public StaticDispatchReceiver_142b1a6f0Target {
public:
    void fl_net_Socket_writeBoolean(void* event);
};

extern void (StaticDispatchReceiver_142b1a6f0::*AS3_ThunkFunc1_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_65() {
    AS3_ThunkFunc1_Method = &StaticDispatchReceiver_142b1a6f0::fl_net_Socket_writeBoolean;
}
}   // namespace f4m_142b1a6f0

// @f4 0x142b1a710
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,31,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_net_socket.cpp:111
namespace f4m_142b1a720 {
struct StaticDispatchReceiver_142b1a720State {};
struct StaticDispatchReceiver_142b1a720Target {};
class StaticDispatchReceiver_142b1a720 : public StaticDispatchReceiver_142b1a720State, public StaticDispatchReceiver_142b1a720Target {
public:
    void fl_net_Socket_writeByte(void* event);
};

extern void (StaticDispatchReceiver_142b1a720::*AS3_ThunkFunc1_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_66() {
    AS3_ThunkFunc1_Method_2 = &StaticDispatchReceiver_142b1a720::fl_net_Socket_writeByte;
}
}   // namespace f4m_142b1a720

// @f4 0x142b1a740
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,33,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_net_socket.cpp:113
namespace f4m_142b1a750 {
struct StaticDispatchReceiver_142b1a750State {};
struct StaticDispatchReceiver_142b1a750Target {};
class StaticDispatchReceiver_142b1a750 : public StaticDispatchReceiver_142b1a750State, public StaticDispatchReceiver_142b1a750Target {
public:
    void fl_net_Socket_writeDouble(void* event);
};

extern void (StaticDispatchReceiver_142b1a750::*AS3_ThunkFunc1_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_67() {
    AS3_ThunkFunc1_Method_3 = &StaticDispatchReceiver_142b1a750::fl_net_Socket_writeDouble;
}
}   // namespace f4m_142b1a750

// @f4 0x142b1a770
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,34,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_net_socket.cpp:114
namespace f4m_142b1a780 {
struct StaticDispatchReceiver_142b1a780State {};
struct StaticDispatchReceiver_142b1a780Target {};
class StaticDispatchReceiver_142b1a780 : public StaticDispatchReceiver_142b1a780State, public StaticDispatchReceiver_142b1a780Target {
public:
    void fl_net_Socket_writeFloat(void* event);
};

extern void (StaticDispatchReceiver_142b1a780::*AS3_ThunkFunc1_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_68() {
    AS3_ThunkFunc1_Method_4 = &StaticDispatchReceiver_142b1a780::fl_net_Socket_writeFloat;
}
}   // namespace f4m_142b1a780

// @f4 0x142b1a7a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,35,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_net_socket.cpp:115
namespace f4m_142b1a7b0 {
struct StaticDispatchReceiver_142b1a7b0State {};
struct StaticDispatchReceiver_142b1a7b0Target {};
class StaticDispatchReceiver_142b1a7b0 : public StaticDispatchReceiver_142b1a7b0State, public StaticDispatchReceiver_142b1a7b0Target {
public:
    void fl_net_Socket_writeInt(void* event);
};

extern void (StaticDispatchReceiver_142b1a7b0::*AS3_ThunkFunc1_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_69() {
    AS3_ThunkFunc1_Method_5 = &StaticDispatchReceiver_142b1a7b0::fl_net_Socket_writeInt;
}
}   // namespace f4m_142b1a7b0

// @f4 0x142b1a7d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,37,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_net_socket.cpp:117
namespace f4m_142b1a7e0 {
struct StaticDispatchReceiver_142b1a7e0State {};
struct StaticDispatchReceiver_142b1a7e0Target {};
class StaticDispatchReceiver_142b1a7e0 : public StaticDispatchReceiver_142b1a7e0State, public StaticDispatchReceiver_142b1a7e0Target {
public:
    void fl_net_Socket_writeObject(void* event);
};

extern void (StaticDispatchReceiver_142b1a7e0::*AS3_ThunkFunc1_Method_27)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_70() {
    AS3_ThunkFunc1_Method_27 = &StaticDispatchReceiver_142b1a7e0::fl_net_Socket_writeObject;
}
}   // namespace f4m_142b1a7e0

// @f4 0x142b1a800
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,38,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_net_socket.cpp:118
namespace f4m_142b1a810 {
struct StaticDispatchReceiver_142b1a810State {};
struct StaticDispatchReceiver_142b1a810Target {};
class StaticDispatchReceiver_142b1a810 : public StaticDispatchReceiver_142b1a810State, public StaticDispatchReceiver_142b1a810Target {
public:
    void fl_net_Socket_writeShort(void* event);
};

extern void (StaticDispatchReceiver_142b1a810::*AS3_ThunkFunc1_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_71() {
    AS3_ThunkFunc1_Method_7 = &StaticDispatchReceiver_142b1a810::fl_net_Socket_writeShort;
}
}   // namespace f4m_142b1a810

// @f4 0x142b1a830
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,39,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_socket.cpp:119
namespace f4m_142b1a840 {
struct StaticDispatchReceiver_142b1a840State {};
struct StaticDispatchReceiver_142b1a840Target {};
class StaticDispatchReceiver_142b1a840 : public StaticDispatchReceiver_142b1a840State, public StaticDispatchReceiver_142b1a840Target {
public:
    void fl_net_Socket_writeUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver_142b1a840::*AS3_ThunkFunc1_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_72() {
    AS3_ThunkFunc1_Method_8 = &StaticDispatchReceiver_142b1a840::fl_net_Socket_writeUnsignedInt;
}
}   // namespace f4m_142b1a840

// @f4 0x142b1a860
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_socket.cpp:120
namespace f4m_142b1a870 {
struct StaticDispatchReceiver_142b1a870State {};
struct StaticDispatchReceiver_142b1a870Target {};
class StaticDispatchReceiver_142b1a870 : public StaticDispatchReceiver_142b1a870State, public StaticDispatchReceiver_142b1a870Target {
public:
    void fl_net_Socket_writeUTF(void* event);
};

extern void (StaticDispatchReceiver_142b1a870::*AS3_ThunkFunc1_Method_28)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_73() {
    AS3_ThunkFunc1_Method_28 = &StaticDispatchReceiver_142b1a870::fl_net_Socket_writeUTF;
}
}   // namespace f4m_142b1a870

// @f4 0x142b1a890
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,41,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_socket.cpp:121
namespace f4m_142b1a8a0 {
struct StaticDispatchReceiver_142b1a8a0State {};
struct StaticDispatchReceiver_142b1a8a0Target {};
class StaticDispatchReceiver_142b1a8a0 : public StaticDispatchReceiver_142b1a8a0State, public StaticDispatchReceiver_142b1a8a0Target {
public:
    void fl_net_Socket_writeUTFBytes(void* event);
};

extern void (StaticDispatchReceiver_142b1a8a0::*AS3_ThunkFunc1_Method_29)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_74() {
    AS3_ThunkFunc1_Method_29 = &StaticDispatchReceiver_142b1a8a0::fl_net_Socket_writeUTFBytes;
}
}   // namespace f4m_142b1a8a0

// @f4 0x142b1a8c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::Socket,12,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_net_socket.cpp:92
namespace f4m_142b1a8d0 {
struct StaticDispatchReceiver_142b1a8d0State {};
struct StaticDispatchReceiver_142b1a8d0Target {};
class StaticDispatchReceiver_142b1a8d0 : public StaticDispatchReceiver_142b1a8d0State, public StaticDispatchReceiver_142b1a8d0Target {
public:
    void fl_net_Socket_timeoutSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a8d0::*AS3_ThunkFunc1_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_75() {
    AS3_ThunkFunc1_Method_15 = &StaticDispatchReceiver_142b1a8d0::fl_net_Socket_timeoutSet;
}
}   // namespace f4m_142b1a8d0

// @f4 0x142b1a8f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *>::M   as3_obj_net_urlloader.cpp:42
namespace f4m_142b1a900 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLLoader_load();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_30)();

// stores a pointer to member
void init_Method_76()
{
    AS3_ThunkFunc1_Method_30 = &PmfOwner::fl_net_URLLoader_load;
}
}   // namespace f4m_142b1a900

// @f4 0x142b1a920
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_urlrequest.cpp:60
namespace f4m_142b1a930 {
struct StaticDispatchReceiver_142b1a930State {};
struct StaticDispatchReceiver_142b1a930Target {};
class StaticDispatchReceiver_142b1a930 : public StaticDispatchReceiver_142b1a930State, public StaticDispatchReceiver_142b1a930Target {
public:
    void fl_net_URLRequest_authenticateSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a930::*AS3_ThunkFunc1_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_77() {
    AS3_ThunkFunc1_Method_16 = &StaticDispatchReceiver_142b1a930::fl_net_URLRequest_authenticateSet;
}
}   // namespace f4m_142b1a930

// @f4 0x142b1a950
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_urlrequest.cpp:62
namespace f4m_142b1a960 {
struct StaticDispatchReceiver_142b1a960State {};
struct StaticDispatchReceiver_142b1a960Target {};
class StaticDispatchReceiver_142b1a960 : public StaticDispatchReceiver_142b1a960State, public StaticDispatchReceiver_142b1a960Target {
public:
    void fl_net_URLRequest_cacheResponseSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a960::*AS3_ThunkFunc1_Method_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_78() {
    AS3_ThunkFunc1_Method_17 = &StaticDispatchReceiver_142b1a960::fl_net_URLRequest_cacheResponseSet;
}
}   // namespace f4m_142b1a960

// @f4 0x142b1a980
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlrequest.cpp:64
namespace f4m_142b1a990 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_contentTypeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_31)();

// stores a pointer to member
void init_Method_79()
{
    AS3_ThunkFunc1_Method_31 = &PmfOwner::fl_net_URLRequest_contentTypeSet;
}
}   // namespace f4m_142b1a990

// @f4 0x142b1a9b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_net_urlrequest.cpp:66
namespace f4m_142b1a9c0 {
struct StaticDispatchReceiver_142b1a9c0State {};
struct StaticDispatchReceiver_142b1a9c0Target {};
class StaticDispatchReceiver_142b1a9c0 : public StaticDispatchReceiver_142b1a9c0State, public StaticDispatchReceiver_142b1a9c0Target {
public:
    void fl_net_URLRequest_dataSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a9c0::*AS3_ThunkFunc1_Method_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_80() {
    AS3_ThunkFunc1_Method_32 = &StaticDispatchReceiver_142b1a9c0::fl_net_URLRequest_dataSet;
}
}   // namespace f4m_142b1a9c0

// @f4 0x142b1a9e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlrequest.cpp:68
namespace f4m_142b1a9f0 {
struct StaticDispatchReceiver_142b1a9f0State {};
struct StaticDispatchReceiver_142b1a9f0Target {};
class StaticDispatchReceiver_142b1a9f0 : public StaticDispatchReceiver_142b1a9f0State, public StaticDispatchReceiver_142b1a9f0Target {
public:
    void fl_net_URLRequest_digestSet(void* event);
};

extern void (StaticDispatchReceiver_142b1a9f0::*AS3_ThunkFunc1_Method_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_81() {
    AS3_ThunkFunc1_Method_33 = &StaticDispatchReceiver_142b1a9f0::fl_net_URLRequest_digestSet;
}
}   // namespace f4m_142b1a9f0

// @f4 0x142b1aa10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::Method''   as3_obj_net_urlrequest.cpp:76
namespace f4m_142b1aa20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_requestHeadersSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_34)();

// stores a pointer to member
void init_Method_82()
{
    AS3_ThunkFunc1_Method_34 = &PmfOwner::fl_net_URLRequest_requestHeadersSet;
}
}   // namespace f4m_142b1aa20

// @f4 0x142b1aa40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,19,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlrequest.cpp:78
namespace f4m_142b1aa50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_urlSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_35)();

// stores a pointer to member
void init_Method_83()
{
    AS3_ThunkFunc1_Method_35 = &PmfOwner::fl_net_URLRequest_urlSet;
}
}   // namespace f4m_142b1aa50

// @f4 0x142b1aa70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,21,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_urlrequest.cpp:80
namespace f4m_142b1aa80 {
struct StaticDispatchReceiver_142b1aa80State {};
struct StaticDispatchReceiver_142b1aa80Target {};
class StaticDispatchReceiver_142b1aa80 : public StaticDispatchReceiver_142b1aa80State, public StaticDispatchReceiver_142b1aa80Target {
public:
    void fl_net_URLRequest_useCacheSet(void* event);
};

extern void (StaticDispatchReceiver_142b1aa80::*AS3_ThunkFunc1_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_84() {
    AS3_ThunkFunc1_Method_6 = &StaticDispatchReceiver_142b1aa80::fl_net_URLRequest_useCacheSet;
}
}   // namespace f4m_142b1aa80

// @f4 0x142b1aaa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,23,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlrequest.cpp:82
namespace f4m_142b1aab0 {
struct StaticDispatchReceiver_142b1aab0State {};
struct StaticDispatchReceiver_142b1aab0Target {};
class StaticDispatchReceiver_142b1aab0 : public StaticDispatchReceiver_142b1aab0State, public StaticDispatchReceiver_142b1aab0Target {
public:
    void fl_net_URLRequest_userAgentSet(void* event);
};

extern void (StaticDispatchReceiver_142b1aab0::*AS3_ThunkFunc1_Method_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_85() {
    AS3_ThunkFunc1_Method_36 = &StaticDispatchReceiver_142b1aab0::fl_net_URLRequest_userAgentSet;
}
}   // namespace f4m_142b1aab0

// @f4 0x142b1aad0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_urlrequest.cpp:70
namespace f4m_142b1aae0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_followRedirectsSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_18)();

// stores a pointer to member
void init_Method_86()
{
    AS3_ThunkFunc1_Method_18 = &PmfOwner::fl_net_URLRequest_followRedirectsSet;
}
}   // namespace f4m_142b1aae0

// @f4 0x142b1ab00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,13,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_net_urlrequest.cpp:72
namespace f4m_142b1ab10 {
struct StaticDispatchReceiver_142b1ab10State {};
struct StaticDispatchReceiver_142b1ab10Target {};
class StaticDispatchReceiver_142b1ab10 : public StaticDispatchReceiver_142b1ab10State, public StaticDispatchReceiver_142b1ab10Target {
public:
    void fl_net_URLRequest_manageCookiesSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ab10::*AS3_ThunkFunc1_Method_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_87() {
    AS3_ThunkFunc1_Method_19 = &StaticDispatchReceiver_142b1ab10::fl_net_URLRequest_manageCookiesSet;
}
}   // namespace f4m_142b1ab10

// @f4 0x142b1ab30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,15,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlrequest.cpp:74
namespace f4m_142b1ab40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLRequest_methodSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_37)();

// stores a pointer to member
void init_Method_88()
{
    AS3_ThunkFunc1_Method_37 = &PmfOwner::fl_net_URLRequest_methodSet;
}
}   // namespace f4m_142b1ab40

// @f4 0x142b1ab60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLVariables,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_urlvariables.cpp:34
namespace f4m_142b1ab70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_URLVariables_decode();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_38)();

// stores a pointer to member
void init_Method_89()
{
    AS3_ThunkFunc1_Method_38 = &PmfOwner::fl_net_URLVariables_decode;
}
}   // namespace f4m_142b1ab70

// @f4 0x142b1ab90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_net_netconnection.cpp:74
namespace f4m_142b1aba0 {
struct StaticDispatchReceiver_142b1aba0State {};
struct StaticDispatchReceiver_142b1aba0Target {};
class StaticDispatchReceiver_142b1aba0 : public StaticDispatchReceiver_142b1aba0State, public StaticDispatchReceiver_142b1aba0Target {
public:
    void fl_net_NetConnection_call(void* event);
};

extern void (StaticDispatchReceiver_142b1aba0::*AS3_ThunkFunc2_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_90() {
    AS3_ThunkFunc2_Method_3 = &StaticDispatchReceiver_142b1aba0::fl_net_NetConnection_call;
}
}   // namespace f4m_142b1aba0

// @f4 0x142b1abc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_net_netconnection.cpp:76
namespace f4m_142b1abd0 {
struct StaticDispatchReceiver_142b1abd0State {};
struct StaticDispatchReceiver_142b1abd0Target {};
class StaticDispatchReceiver_142b1abd0 : public StaticDispatchReceiver_142b1abd0State, public StaticDispatchReceiver_142b1abd0Target {
public:
    void fl_net_NetConnection_connect(void* event);
};

extern void (StaticDispatchReceiver_142b1abd0::*AS3_ThunkFunc2_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_91() {
    AS3_ThunkFunc2_Method_4 = &StaticDispatchReceiver_142b1abd0::fl_net_NetConnection_connect;
}
}   // namespace f4m_142b1abd0

// @f4 0x142b1abf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,10,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::NetConnectio   as3_obj_net_sharedobject.cpp:313
namespace f4m_142b1ac00 {
struct StaticDispatchReceiver_142b1ac00State {};
struct StaticDispatchReceiver_142b1ac00Target {};
class StaticDispatchReceiver_142b1ac00 : public StaticDispatchReceiver_142b1ac00State, public StaticDispatchReceiver_142b1ac00Target {
public:
    void fl_net_SharedObject_connect(void* event);
};

extern void (StaticDispatchReceiver_142b1ac00::*AS3_ThunkFunc2_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_92() {
    AS3_ThunkFunc2_Method_5 = &StaticDispatchReceiver_142b1ac00::fl_net_SharedObject_connect;
}
}   // namespace f4m_142b1ac00

// @f4 0x142b1ac20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_net_sharedobject.cpp:315
namespace f4m_142b1ac30 {
struct StaticDispatchReceiver_142b1ac30State {};
struct StaticDispatchReceiver_142b1ac30Target {};
class StaticDispatchReceiver_142b1ac30 : public StaticDispatchReceiver_142b1ac30State, public StaticDispatchReceiver_142b1ac30Target {
public:
    void fl_net_SharedObject_send(void* event);
};

extern void (StaticDispatchReceiver_142b1ac30::*AS3_ThunkFunc2_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_93() {
    AS3_ThunkFunc2_Method_2 = &StaticDispatchReceiver_142b1ac30::fl_net_SharedObject_send;
}
}   // namespace f4m_142b1ac30

// @f4 0x142b1ac50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3   as3_obj_net_sharedobject.cpp:317
namespace f4m_142b1ac60 {
struct StaticDispatchReceiver_142b1ac60State {};
struct StaticDispatchReceiver_142b1ac60Target {};
class StaticDispatchReceiver_142b1ac60 : public StaticDispatchReceiver_142b1ac60State, public StaticDispatchReceiver_142b1ac60Target {
public:
    void fl_net_SharedObject_setProperty(void* event);
};

extern void (StaticDispatchReceiver_142b1ac60::*AS3_ThunkFunc2_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_94() {
    AS3_ThunkFunc2_Method_6 = &StaticDispatchReceiver_142b1ac60::fl_net_SharedObject_setProperty;
}
}   // namespace f4m_142b1ac60

// @f4 0x142b1ac80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,22,Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::Method''   as3_obj_net_socket.cpp:102
namespace f4m_142b1ac90 {
struct StaticDispatchReceiver_142b1ac90State {};
struct StaticDispatchReceiver_142b1ac90Target {};
class StaticDispatchReceiver_142b1ac90 : public StaticDispatchReceiver_142b1ac90State, public StaticDispatchReceiver_142b1ac90Target {
public:
    void fl_net_Socket_readMultiByte(void* event);
};

extern void (StaticDispatchReceiver_142b1ac90::*AS3_ThunkFunc2_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_95() {
    AS3_ThunkFunc2_Method_7 = &StaticDispatchReceiver_142b1ac90::fl_net_Socket_readMultiByte;
}
}   // namespace f4m_142b1ac90

// @f4 0x142b1acb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,36,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString    as3_obj_net_socket.cpp:116
namespace f4m_142b1acc0 {
struct StaticDispatchReceiver_142b1acc0State {};
struct StaticDispatchReceiver_142b1acc0Target {};
class StaticDispatchReceiver_142b1acc0 : public StaticDispatchReceiver_142b1acc0State, public StaticDispatchReceiver_142b1acc0Target {
public:
    void fl_net_Socket_writeMultiByte(void* event);
};

extern void (StaticDispatchReceiver_142b1acc0::*AS3_ThunkFunc2_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_96() {
    AS3_ThunkFunc2_Method = &StaticDispatchReceiver_142b1acc0::fl_net_Socket_writeMultiByte;
}
}   // namespace f4m_142b1acc0

// @f4 0x142b1ace0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,long>::Method''   as3_obj_net_socket.cpp:94
namespace f4m_142b1acf0 {
struct StaticDispatchReceiver_142b1acf0State {};
struct StaticDispatchReceiver_142b1acf0Target {};
class StaticDispatchReceiver_142b1acf0 : public StaticDispatchReceiver_142b1acf0State, public StaticDispatchReceiver_142b1acf0Target {
public:
    void fl_net_Socket_connect(void* event);
};

extern void (StaticDispatchReceiver_142b1acf0::*AS3_ThunkFunc2_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_97() {
    AS3_ThunkFunc2_Method_8 = &StaticDispatchReceiver_142b1acf0::fl_net_Socket_connect;
}
}   // namespace f4m_142b1acf0

// @f4 0x142b1ad10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,11,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool,Scaleform::GF   as3_obj_net_netconnection.cpp:73
namespace f4m_142b1ad20 {
struct StaticDispatchReceiver_142b1ad20State {};
struct StaticDispatchReceiver_142b1ad20Target {};
class StaticDispatchReceiver_142b1ad20 : public StaticDispatchReceiver_142b1ad20State, public StaticDispatchReceiver_142b1ad20Target {
public:
    void fl_net_NetConnection_addHeader(void* event);
};

extern void (StaticDispatchReceiver_142b1ad20::*AS3_ThunkFunc3_Method_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_98() {
    AS3_ThunkFunc3_Method_3 = &StaticDispatchReceiver_142b1ad20::fl_net_NetConnection_addHeader;
}
}   // namespace f4m_142b1ad20

// @f4 0x142b1ad40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform   as3_obj_net_sharedobject.cpp:825
namespace f4m_142b1ad50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_net_SharedObject_getLocal();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_4)();

// stores a pointer to member
void init_Method_99()
{
    AS3_ThunkFunc3_Method_4 = &PmfOwner::fl_net_SharedObject_getLocal;
}
}   // namespace f4m_142b1ad50

// @f4 0x142b1ad70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::Socket,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsi   as3_obj_net_socket.cpp:98
namespace f4m_142b1ad80 {
struct StaticDispatchReceiver_142b1ad80State {};
struct StaticDispatchReceiver_142b1ad80Target {};
class StaticDispatchReceiver_142b1ad80 : public StaticDispatchReceiver_142b1ad80State, public StaticDispatchReceiver_142b1ad80Target {
public:
    void fl_net_Socket_readBytes(void* event);
};

extern void (StaticDispatchReceiver_142b1ad80::*AS3_ThunkFunc3_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_100() {
    AS3_ThunkFunc3_Method_2 = &StaticDispatchReceiver_142b1ad80::fl_net_Socket_readBytes;
}
}   // namespace f4m_142b1ad80

// @f4 0x142b1ada0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::Socket,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,unsi   as3_obj_net_socket.cpp:112
namespace f4m_142b1adb0 {
struct StaticDispatchReceiver_142b1adb0State {};
struct StaticDispatchReceiver_142b1adb0Target {};
class StaticDispatchReceiver_142b1adb0 : public StaticDispatchReceiver_142b1adb0State, public StaticDispatchReceiver_142b1adb0Target {
public:
    void fl_net_Socket_writeBytes(void* event);
};

extern void (StaticDispatchReceiver_142b1adb0::*AS3_ThunkFunc3_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_101() {
    AS3_ThunkFunc3_Method = &StaticDispatchReceiver_142b1adb0::fl_net_Socket_writeBytes;
}
}   // namespace f4m_142b1adb0

// @f4 0x142b1add0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform   as3_obj_net_sharedobject.cpp:826
namespace f4m_142b1ade0 {
// A class with two bases, so its member pointers carry an adjustment.
struct BaseA142b1ade0 {
    int a;
};
struct BaseB142b1ade0 {
    int b;
};
struct Handler142b1ade0 : BaseA142b1ade0, BaseB142b1ade0 {
    void fl_net_SharedObject_getRemote();
};

// The global member-function pointer.
extern void (Handler142b1ade0::*AS3_ThunkFunc4_Method)();

// Static initializer: point the global member-function pointer at fl_net_SharedObject_getRemote.
void init_Method_102()
{
    AS3_ThunkFunc4_Method = &Handler142b1ade0::fl_net_SharedObject_getRemote;
}
}   // namespace f4m_142b1ade0

// @f4 0x142b1ae00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Va   as3_obj_net_urlloader.cpp:40
namespace f4m_142b1ae10 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_net_URLLoader_addEventListener();
};

extern void (Handler::*AS3_ThunkFunc5_Method)();

void init_Method_103()
{
    AS3_ThunkFunc5_Method = &Handler::fl_net_URLLoader_addEventListener;
}
}   // namespace f4m_142b1ae10
