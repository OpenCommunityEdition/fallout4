#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1423bdcf0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,21,bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_1423bdd00 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t RefCount;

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
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length, unsigned long hashFlags);
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode)
    {
        if (++pNode->RefCount == 0)
            pNode->ReleaseNode();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3
{

namespace Instances
{
namespace fl_vec
{
class Vector_object;
}
namespace fl_geom
{
struct Matrix3DBase1 { uint64_t b1; };
struct Matrix3DBase2 { uint64_t b2; };
class Matrix3D : public Matrix3DBase1, public Matrix3DBase2 {};
}
}

class Value
{
public:
    struct VU
    {
        union
        {
            bool VBool;
            void* VObj;
        };
        uint64_t VHi;
    };

    void SetBool(bool b)
    {
        Flags = (Flags & 0xffffffe1u) | 1u;
        VU v;
        v.VBool = b;
        value = v;
    }

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;
};

class StringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length)
    {
        ASStringManager* pMgr = pASStringManager;
        return pMgr->CreateConstStringNode(pstr, length, 0);
    }

    uint8_t pad000[0x208];
    ASStringManager* pASStringManager;
};

class VM
{
public:
    StringManager& GetStringManager() { return StringManagerRef; }

    uint64_t unk00;
    uint64_t unk08;
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;
};

struct ThunkInfo
{
    uint64_t data[6];
};

template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 a1, ASStringNode* a2) : Arg1(a1)
    {
        Arg2 = a2;
        if (++a2->RefCount == 0)
            a2->ReleaseNode();
    }

    A1 Arg1;
    ASStringNode* Arg2;
};

template <class R>
class UnboxArgVBase
{
public:
    ~UnboxArgVBase()
    {
        if (!vm.HandleException)
            result.SetBool(ret);
    }

    VM& vm;
    Value& result;
    R ret;
};

template <class R, class A1, class A2>
class UnboxArgV2 : public UnboxArgVBase<R>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<A1, A2>& defs);

    A1 a1;
    ASString a2;
};

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DMethod)(bool&, Instances::fl_vec::Vector_object*, const ASString&);

}
}
}

extern Scaleform::GFx::AS3::Matrix3DMethod AS3_ThunkFunc2_Method;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class R, class A1, class A2>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bdd00
template <>
void ThunkFunc2<Instances::fl_geom::Matrix3D, 21, bool, Instances::fl_vec::Vector_object*, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* self = obj.value.VObj;
    struct Guard { ASStringNode* p; ~Guard() { p->Release(); } } guard = {
        vm.GetStringManager().CreateConstStringNode("eulerAngles", 11)
    };
    UnboxArgV2<bool, Instances::fl_vec::Vector_object*, const ASString&> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>(0, guard.p));
    if (!vm.HandleException)
    {
        (static_cast<Instances::fl_geom::Matrix3D*>(self)->*AS3_ThunkFunc2_Method)(args.ret, args.a1, args.a2);
    }
}

}
}
}
}   // namespace f4m_1423bdd00

// @f4 0x1423bde10
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,14,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Func   as3_marshalling.h:2636
namespace f4m_1423bde20 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double GFx_NumberUtil_NaN();
}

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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::GFx_NumberUtil_NaN()) {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetNumber(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo AS3_fl_geom_Vector3DTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Vector3D argument: argv[0] coerced to a Vector3D when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Vector3D*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::AS3_Impl_CoerceInternal(vm, AS3_fl_geom_Vector3DTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Vector3D*>(value.GetObject());
        }
    }

    Instances::fl_geom::Vector3D* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Vector3D::*AS3_ThunkFunc1_Method_3)(double& result, Instances::fl_geom::Vector3D* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Vector3D, 14, double, Instances::fl_geom::Vector3D*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Vector3D* object = static_cast<Instances::fl_geom::Vector3D*>(thisValue.GetObject());
    UnboxArgV1<double, Instances::fl_geom::Vector3D*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_3)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423bde20

// @f4 0x1423be0f0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,15,bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>::Func   as3_marshalling.h:2653
namespace f4m_1423be100 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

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
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    VU value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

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

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double GFx_NumberUtil_NaN();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return GFx_NumberUtil_NaN(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_geom { 
class Vector3D : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_Vector3DTI;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_geom::Vector3D>
{
    static const TypeInfo& Get() { return AS3_fl_geom_Vector3DTI; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_geom::Vector3D::*AS3_ThunkFunc2_Method_2)(bool& result, Instances::fl_geom::Vector3D* a0, bool a1);

// src: PC_PDB_2019 0x1423be100
template <>
void ThunkFunc2<Instances::fl_geom::Vector3D, 15, bool, Instances::fl_geom::Vector3D*, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_geom::Vector3D* obj = static_cast<Instances::fl_geom::Vector3D*>(_this.GetObject());
    UnboxArgR2<bool, Instances::fl_geom::Vector3D*, bool> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc2_Method_2)(args.r, args.a0, args.a1);
}
}   // namespace f4m_1423be100

// @f4 0x1423be480
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,17,bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>::Func   as3_marshalling.h:2671
namespace f4m_1423be490 {
extern double GFx_NumberUtil_NaN();
struct CheckResult_1423be490 { bool result; };
struct Value_1423be490;
struct VM_1423be490;
extern CheckResult_1423be490* AS3_Value_Convert2Number(const Value_1423be490* val, CheckResult_1423be490* cr, double& out);
extern bool AS3_Value_Convert2Boolean(const Value_1423be490* val);
extern void AS3_Impl_CoerceInternal(VM_1423be490* vm, const void* ti, Value_1423be490* dst, const Value_1423be490* src);
extern uint8_t AS3_fl_geom_Vector3DTI[];
extern void AS3_Value_ReleaseWeakRef(Value_1423be490* val);
extern void AS3_Value_ReleaseInternal(Value_1423be490* val);

struct VU_1423be490 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_1423be490() {}
__forceinline VU_1423be490(bool v) : vbool(v) {}
};

struct Value_1423be490 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423be490 value;
    __forceinline Value_1423be490() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423be490() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(bool v) {
        flags = (flags & ~0x1Fu) | 1u;
        value = VU_1423be490(v);
    }
};

struct VM_1423be490 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423be490 { uint64_t a; };
struct BaseB_1423be490 { uint64_t b; };
struct Target_1423be490 : BaseA_1423be490, BaseB_1423be490 {};

typedef void (Target_1423be490::*MethodPtr_1423be490)(bool&, void*, double, bool);
extern MethodPtr_1423be490 AS3_ThunkFunc3_Method_2;

struct UnboxBase_1423be490 {
    VM_1423be490* vm; Value_1423be490* result; bool r;
    __forceinline UnboxBase_1423be490(VM_1423be490& v, Value_1423be490& res) : vm(&v), result(&res), r(false) {}
    __forceinline ~UnboxBase_1423be490() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_1423be490 : UnboxBase_1423be490 {
    void* a1;

    __forceinline UnboxArgV1_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1)
        : UnboxBase_1423be490(v, res), a1(d1) {
        if (argc > 0) {
            Value_1423be490 tmp;
            AS3_Impl_CoerceInternal(&v, AS3_fl_geom_Vector3DTI, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_1423be490 : UnboxArgV1_1423be490 {
    double a2;

    __forceinline UnboxArgV2_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1, double d2)
        : UnboxArgV1_1423be490(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423be490 cr; AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423be490 : UnboxArgV2_1423be490 {
    bool a3;

    __forceinline UnboxArgV3_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1, double d2, bool d3)
        : UnboxArgV2_1423be490(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};

struct ThunkInfo_1423be490 {};

struct ThunkFunc3_1423be490 {
    static void Func(const ThunkInfo_1423be490& ti, VM_1423be490& vm, const Value_1423be490& _this, Value_1423be490& result, uint32_t argc, const Value_1423be490* argv);
};

// src: PC_PDB_2019 0x1423be490
void ThunkFunc3_1423be490::Func(const ThunkInfo_1423be490& ti, VM_1423be490& vm, const Value_1423be490& _this, Value_1423be490& result, uint32_t argc, const Value_1423be490* argv) {
    Target_1423be490* obj = (Target_1423be490*)_this.value.vptr.p1;
    UnboxArgV3_1423be490 args(vm, result, argc, argv, 0, GFx_NumberUtil_NaN(), false);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc3_Method_2)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423be490

// @f4 0x1423be860
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Point,0,double,Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Func   as3_marshalling.h:2653
namespace f4m_1423be870 {
// src: PC_PDB_2019 0x1423be870
// Scaleform AS3 thunk for Point class method 0 (two Point arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Point;
}
}
namespace Instances
{
namespace fl_geom
{
class Point;
}
}

typedef void (Classes::fl_geom::Point::*PointMethod1423be870)(double& result, Instances::fl_geom::Point* a0,
                                                               Instances::fl_geom::Point* a1);
extern PointMethod1423be870 AS3_ThunkFunc2_Method_3;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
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
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Point, 0, double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Point* self = reinterpret_cast<Classes::fl_geom::Point*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_3)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423be870

// @f4 0x1423bebf0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,15,bool,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423bec00 {
// src: PC_PDB_2019 0x1423bec00
// Scaleform AS3 thunk for Rectangle method 15 (Number and Number arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Instances
{
namespace fl_geom
{
class __multiple_inheritance Rectangle;
}
}

typedef void (Instances::fl_geom::Rectangle::*RectangleMethod1423bec00)(bool& result, double a0, double a1);
extern RectangleMethod1423bec00 AS3_ThunkFunc2_Method_4;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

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
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Number(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_geom::Rectangle, 15, bool, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_geom::Rectangle* self = reinterpret_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV2<bool, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_4)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423bec00

// @f4 0x1423bf1a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,16,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Func   as3_marshalling.h:2636
namespace f4m_1423bf1b0 {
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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo AS3_fl_geom_PointTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Point argument: argv[0] coerced to a Point when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Point*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::AS3_Impl_CoerceInternal(vm, AS3_fl_geom_PointTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Point*>(value.GetObject());
        }
    }

    Instances::fl_geom::Point* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*AS3_ThunkFunc1_Method_9)(bool& result, Instances::fl_geom::Point* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 16, bool, Instances::fl_geom::Point*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Point*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_9)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423bf1b0

// @f4 0x1423bf3f0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_1423bf400 {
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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo AS3_fl_geom_RectangleTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::AS3_Impl_CoerceInternal(vm, AS3_fl_geom_RectangleTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*AS3_ThunkFunc1_Method_10)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_10)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423bf400

// @f4 0x1423bfca0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,22,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_1423bfcb0 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo AS3_fl_geom_RectangleTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::AS3_Impl_CoerceInternal(vm, AS3_fl_geom_RectangleTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*AS3_ThunkFunc1_Method_14)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void AS3_ThunkFunc1_Func_7(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::AS3_ThunkFunc1_Func_7(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_14)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423bfcb0

// @f4 0x1423c12a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Vector3D,0,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Func   as3_marshalling.h:2653
namespace f4m_1423c12b0 {
// src: PC_PDB_2019 0x1423c12b0
// Scaleform AS3 thunk for Vector3D class method 0 (two Vector3D arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod1423c12b0)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod1423c12b0 AS3_ThunkFunc2_Method_6;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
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
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Vector3D, 0, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_6)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423c12b0

// @f4 0x1423c1570
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Vector3D,1,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Func   as3_marshalling.h:2653
namespace f4m_1423c1580 {
// src: PC_PDB_2019 0x1423c1580
// Scaleform AS3 thunk for Vector3D class method 1 (two Vector3D arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod1423c1580)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod1423c1580 AS3_ThunkFunc2_Method_7;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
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
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Vector3D, 1, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_7)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423c1580

// @f4 0x1423c2000
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::ASString const &>:   as3_marshalling.h:2636
namespace f4m_1423c2010 {
// src: PC_PDB_2019 0x1423c2010

namespace Scaleform {
namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    ASStringNode* pLower;       // 10
    uint32_t RefCount;          // 18

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }
    ASString(const ASString& src) : pNode(src.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }

    void SetNull();
};

class ASStringManager {
public:
    uint8_t pad00[0x68];
    ASStringNode NullStringNode; // 68

    ASStringNode* CreateConstStringNode(const char* pstr, size_t len, unsigned long strFlags);

    ASString CreateConstString(const char* pstr, size_t len) {
        ASString res(CreateConstStringNode(pstr, len, 0));
        return ASString(res);
    }
};

inline void ASString::SetNull() {
    ASStringNode* pnull = &pNode->pManager->NullStringNode;
    pnull->AddRef();
    pNode->Release();
    pNode = pnull;
}

namespace AS3 {

struct ThunkInfo;

class CheckResult {
public:
    bool Result;
    explicit CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;    // 00
    uint32_t pad04;    // 04
    uint64_t pad08;    // 08
    void* VObj;        // 10

    uint32_t GetKind() const { return Flags & 0x1F; }
    bool IsNull() const {
        uint32_t k = GetKind();
        return ((k >= 0xC && k <= 0xF) || k == 0xA) && VObj == 0;
    }

    CheckResult Convert2String(ASString& result) const;
};

struct StringManagerWrapper {
    uint8_t pad00[0x208];
    ASStringManager* pStringManager; // 208
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerWrapper* pStringManagerRef; // 10
    uint8_t pad18[0x90];
    bool HandleException;                    // A8

    ASStringManager& GetStringManager() const {
        return *pStringManagerRef->pStringManager;
    }
    bool IsException() const { return HandleException; }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace Instances {
namespace fl {
class Object {
public:
    uint8_t pad00[8];
};
} // namespace fl
namespace fl_vec {
class Vector_object;
} // namespace fl_vec
namespace fl_geom {
class Matrix3DBase {
public:
    uint8_t pad00[8];
};
class Matrix3D : public fl::Object, public Matrix3DBase {
};
} // namespace fl_geom
} // namespace Instances

template <class R, class A1>
struct UnboxArgV1 {
    VM* pVm;
    Value* pResult;
    R RetVal;
    ASString Arg1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& def1)
        : pVm(&vm), pResult(&result), RetVal(), Arg1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                Arg1.SetNull();
            } else {
                argv[0].Convert2String(Arg1);
            }
        }
    }

    ~UnboxArgV1();
};

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DDecomposeMethod)(
    SPtr<Instances::fl_vec::Vector_object>&, const ASString&);

extern Matrix3DDecomposeMethod AS3_ThunkFunc1_Method_27;

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

template <>
void ThunkFunc1<
    Instances::fl_geom::Matrix3D,
    10,
    SPtr<Instances::fl_vec::Vector_object>,
    const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Instances::fl_geom::Matrix3D* pThis = static_cast<Instances::fl_geom::Matrix3D*>(obj.VObj);
    ASString def = vm.GetStringManager().CreateConstString("eulerAngles", 11);
    UnboxArgV1<SPtr<Instances::fl_vec::Vector_object>, const ASString&> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*AS3_ThunkFunc1_Method_27)(args.RetVal, args.Arg1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423c2010

// @f4 0x1423c2d30
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,3,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Func   as3_marshalling.h:2636
namespace f4m_1423c2d40 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo AS3_fl_geom_PointTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::AS3_Impl_CoerceInternal(vm, AS3_fl_geom_PointTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*AS3_ThunkFunc1_Method_31)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void AS3_ThunkFunc1_Func_17(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::AS3_ThunkFunc1_Func_17(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_31)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423c2d40

// @f4 0x1423c64d0
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,   as3_marshalling.h:2342
namespace f4m_1423c64e0 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		class ASStringNode
		{
		public:
			const char* pData;          // 00
			ASStringManager* pManager;  // 08
			ASStringNode* pNextAlloc;   // 10
			unsigned int RefCount;      // 18
			unsigned int HashFlags;     // 1C
			unsigned int Size;          // 20

			void AddRef() { ++RefCount; }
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
			char pad00[0x68];
			ASStringNode NullStringNode;    // 68
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
			ASStringManager* GetManager() const { return pNode->pManager; }
			void SetNull()
			{
				ASStringNode* pNew = &GetManager()->NullStringNode;
				pNew->AddRef();
				pNode->Release();
				pNode = pNew;
			}
		};

		namespace AS3
		{
			struct TypeInfo;
			class VM;

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_object;
				}
			}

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
					kUndefined = 0,
					kObject = 10,
					kThunk = 9,
					kNumber = 12,
				};

				unsigned int Flags;     // 00
				void* pWeakProxy;       // 08
				void* pObj;             // 10
				void* pObj2;            // 18

				Value() : Flags(0), pWeakProxy(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > kThunk; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						ReleaseInternal();
				}
			private:
				void ReleaseWeakRef();
				void ReleaseInternal();
			public:

				bool IsNullOrUndefined() const
				{
					unsigned int k = (unsigned int)GetKind();
					return (k - 12 <= 3 || k == 10) && pObj == 0;
				}

				CheckResult Convert2String(ASString& result) const;
			};

			class VM
			{
			public:
				char pad00[0xa8];
				bool HandleException;   // A8

				bool IsException() const { return HandleException; }
			};

			namespace Impl
			{
				void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
			}

			namespace fl_vec
			{
			}

			template <class T1>
			struct DefArgs1
			{
				T1 d1;
			};

			template <class T1, class T2>
			struct DefArgs2 : DefArgs1<T1>
			{
				ASString d2;
			};
		}
	}
}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_objectTI;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			__forceinline void ReadArg(VM& vm, const Value& arg, Instances::fl_vec::Vector_object*& out)
			{
				Value v;
				Impl::CoerceInternal(vm, AS3_fl_vec_Vector_objectTI, v, arg);
				out = (Instances::fl_vec::Vector_object*)v.pObj;
			}

			__forceinline void ReadArg(VM& vm, const Value& arg, ASString& out)
			{
				if (arg.IsNullOrUndefined())
					out.SetNull();
				else
					arg.Convert2String(out);
			}

			template <class R>
			struct UnboxArgV0
			{
				VM& vm;
				Value& Result;
				R r;

				__forceinline UnboxArgV0(VM& avm, Value& result) : vm(avm), Result(result), r(false) {}
			};

			template <class R, class T1>
			struct UnboxArgV1 : UnboxArgV0<R>
			{
				T1 _1;

				__forceinline UnboxArgV1(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
					: UnboxArgV0<R>(avm, result), _1(da.d1)
				{
					if (argc > 0)
						ReadArg(avm, argv[0], _1);
				}
			};

			template <class R, class T1, class T2>
			struct UnboxArgV2 : UnboxArgV1<R, T1>
			{
				ASString _2;

				UnboxArgV2(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
			};
		}
	}
}

// src: PC_PDB_2019 0x1423c64e0
template <>
Scaleform::GFx::AS3::UnboxArgV2<bool, Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*, const Scaleform::GFx::ASString&>::UnboxArgV2(
	VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>& da)
	: UnboxArgV1<bool, Instances::fl_vec::Vector_object*>(avm, result, argc, argv, da), _2(da.d2)
{
	if (!avm.IsException() && argc > 1)
		ReadArg(avm, argv[1], _2);
}
}   // namespace f4m_1423c64e0

// @f4 0x1423cc630
// Scaleform::GFx::AS3::Instances::fl_geom::Point::add   as3_obj_geom_point.cpp:68
namespace f4m_1423cc640 {
// src: PC_PDB_2019 0x1423cc640 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowTypeError(const Error& e);   // VM::ThrowTypeError (src: PDB 1.10.155)

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, add)
                    class Point : public fl::Object
                    {
                    public:
                        void add(SPtr<Point>& result, Point* v);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    void Point::add(SPtr<Point>& result, Point* v)
                    {
                        // a missing operand is a type error; otherwise the VM builds a new point from the sum
                        if (!v)
                        {
                            return GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        Value args[] = {Value(x + v->x), Value(y + v->y)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cc640

// @f4 0x1423cd3e0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomRightGet   as3_obj_geom_rectangle.cpp:120
namespace f4m_1423cd3f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kNumber = 4, kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };
        typedef double Number;

        Value(Number v) : Flags(kNumber), Bonus(0) { value.VNumber = v; }
        ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        void Release()
        {
            if (IsRefCounted()) {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    AS3_Value_ReleaseInternal();
            }
        }

    private:
        void ReleaseWeakRef();
        void AS3_Value_ReleaseInternal();  // Value::ReleaseInternal

    public:
        union VU {
            Number VNumber;
            void* VPtr;
        };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        VU value;            // 10
        void* value2;        // 18
    };

    class Object;

    template <class T>
    class SPtr {
    public:
        T* pObject;
    };

    class CheckResult {
    public:
        bool Result;
    };

    class VM {
    public:
        template <class T>
        CheckResult constructBuiltinObject(SPtr<T>& obj, const char* name, unsigned argc, const Value* argv)
        {
            return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), name, argc, argv);
        }

    private:
        CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* name, unsigned argc, const Value* argv);
    };

    class Traits {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;  // 80
    };

    namespace Instances {
        namespace fl {
            // Reasoned layout: only the members this unit reads.
            class Object {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                char pad00[0x28];
                Traits* pTraits;  // 28
                char pad30[0x40 - 0x30];
            };
        }

        namespace fl_geom {
            class Point;

            // src: PC_PDB_2019 (class and member names, layout)
            class Rectangle : public fl::Object {
            public:
                void bottomRightGet(SPtr<Point>& result);

                Value::Number height;  // 40
                Value::Number width;   // 48
                Value::Number x;       // 50
                Value::Number y;       // 58
            };
        }
    }

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1423cd3f0
void Instances::fl_geom::Rectangle::bottomRightGet(SPtr<Point>& result)
{
    Value argv[] = {Value(x + width), Value(y + height)};
    GetVM().constructBuiltinObject(result, "flash.geom.Point", 2, argv);
}
}   // namespace f4m_1423cd3f0

// @f4 0x1423ce100
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::concat   as3_obj_geom_matrix.cpp:133
namespace f4m_1423ce110 {
// src: PC_PDB_2019 0x1423ce110 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template Matrix2x4, its data base, the default constructor, SetIdentity, the elements, Append)
    namespace Render
    {
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            inline Matrix2x4();
            inline Matrix2x4(const Matrix2x4& source);

            const T& Sx() const { return M[0][0]; }
            T& Sx() { return M[0][0]; }
            const T& Shx() const { return M[0][1]; }
            T& Shx() { return M[0][1]; }
            const T& Tx() const { return M[0][3]; }
            T& Tx() { return M[0][3]; }
            const T& Shy() const { return M[1][0]; }
            T& Shy() { return M[1][0]; }
            const T& Sy() const { return M[1][1]; }
            T& Sy() { return M[1][1]; }
            const T& Ty() const { return M[1][3]; }
            T& Ty() { return M[1][3]; }

            inline void SetMatrix(const Matrix2x4& source);
            void SetIdentity();

            Matrix2x4& Append(const Matrix2x4& other);
            Matrix2x4& Append_NonOpt(const Matrix2x4& m);
        };

        template <class T>
        inline Matrix2x4<T>::Matrix2x4()
        {
            SetIdentity();
        }

        template <class T>
        inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T>& source)
        {
            SetMatrix(source);
        }

        template <class T>
        inline void Matrix2x4<T>::SetMatrix(const Matrix2x4<T>& source)
        {
            M[0][0] = source.M[0][0];
            M[0][1] = source.M[0][1];
            M[0][2] = source.M[0][2];
            M[0][3] = source.M[0][3];
            M[1][0] = source.M[1][0];
            M[1][1] = source.M[1][1];
            M[1][2] = source.M[1][2];
            M[1][3] = source.M[1][3];
        }

        // Set the Matrix2x4 to identity.
        template <class T>
        void Matrix2x4<T>::SetIdentity()
        {
            M[0][0] = 1.0f;
            M[0][1] = 0.0f;
            M[0][2] = 0.0f;
            M[0][3] = 0.0f;
            M[1][0] = 0.0f;
            M[1][1] = 1.0f;
            M[1][2] = 0.0f;
            M[1][3] = 0.0f;
        }

        // Concatenate the current matrix and m.  When transforming points, the original transformation happens first, then m.
        template <class T>
        Matrix2x4<T>& Matrix2x4<T>::Append(const Matrix2x4<T>& other)
        {
            return Append_NonOpt(other);
        }

        template <class T>
        Matrix2x4<T>& Matrix2x4<T>::Append_NonOpt(const Matrix2x4<T>& m)
        {
            Matrix2x4 prior = *this;
            M[0][0] = m.M[0][0] * prior.M[0][0] + m.M[0][1] * prior.M[1][0];
            M[1][0] = m.M[1][0] * prior.M[0][0] + m.M[1][1] * prior.M[1][0];
            M[0][1] = m.M[0][0] * prior.M[0][1] + m.M[0][1] * prior.M[1][1];
            M[1][1] = m.M[1][0] * prior.M[0][1] + m.M[1][1] * prior.M[1][1];
            M[0][2] = 0;
            M[1][2] = 0;
            M[0][3] = m.M[0][0] * prior.M[0][3] + m.M[0][1] * prior.M[1][3] + m.M[0][3];
            M[1][3] = m.M[1][0] * prior.M[0][3] + m.M[1][1] * prior.M[1][3] + m.M[1][3];
            return *this;
        }
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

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
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Value;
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

            // src: PDB 1.10.155 (class, the error record, the error identifier, the throw method); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the null to object conversion error)
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // the map names this call ThrowUninitializedError (the PDB: ThrowTypeError); the shared map's name is what the
                // checker binds
                void ThrowUninitializedError(const Error& e);

            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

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

                namespace fl_geom
                {
                    typedef Render::Matrix2x4<double> Matrix2DDouble;

                    // src: PDB 1.10.155 (class, base, members a, b, c, d, tx and ty, GetMatrix, SetMatrix, concat)
                    class Matrix : public fl::Object
                    {
                    public:
                        void concat(const Value& result, Matrix* m);

                        void SetMatrix(const Matrix2DDouble& source);
                        Matrix2DDouble GetMatrix() const;

                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PC_PDB_2019 0x1423ca4d0 (function name)
                    // @f4-second-body 0x1423ca4d0
                    Matrix2DDouble Matrix::GetMatrix() const
                    {
                        Matrix2DDouble matrix;

                        matrix.Sx() = a;
                        matrix.Shy() = b;
                        matrix.Shx() = c;
                        matrix.Sy() = d;
                        matrix.Tx() = tx;
                        matrix.Ty() = ty;

                        return matrix;
                    }

                    void Matrix::SetMatrix(const Matrix2DDouble& source)
                    {
                        a = source.Sx();
                        b = source.Shy();
                        c = source.Shx();
                        d = source.Sy();
                        tx = source.Tx();
                        ty = source.Ty();
                    }

                    // written after the Scaleform GFx 4.3 source's structure: the given matrix is appended to this one, in place
                    void Matrix::concat(const Value& result, Matrix* m)
                    {
                        if (!m)
                        {
                            return (GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM())));
                        }
                        Matrix2DDouble current = GetMatrix();
                        current.Append(m->GetMatrix());
                        SetMatrix(current);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ce110

// @f4 0x1423ceb50
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::containsRect   as3_obj_geom_rectangle.cpp:249
namespace f4m_1423ceb60 {
namespace Scaleform { namespace GFx {

class ASStringManager;

class ASStringNode
{
public:
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
};

class ASString
{
public:
    ASStringNode* pNode;

    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class VM
{
public:
    enum ErrorID
    {
        NullReference = 1009
    };

    class Error
    {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& err);
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    union
    {
        RefCountCollector<Stat>* pRCC;
        uint64_t pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traits : public GASRefCountBase
{
public:
    uint64_t firstOwnSlotInd;
    uint64_t firstOwnSlotNum;
    uint64_t fixedMemSize;
    uint64_t memSize;
    uint64_t flags;
    void* pVTable;
    void* pParent;
    void* pClass;
    void* pConstructor;
    void* pSlots;
    void* pScopeStack;
    VM* pVM;

    VM& GetVM() const
    {
        return *pVM;
    }
};

template <class T>
struct SPtr
{
    T* pObject;
};

class Object : public GASRefCountBase
{
public:
    SPtr<Traits> pTraits;
    struct DynamicAttributes
    {
        void* pTable;
    } DynAttrs;
    class UserDataHolder;
    UserDataHolder* pUserDataHolder;

    VM& GetVM() const
    {
        return pTraits.pObject->GetVM();
    }
};

class Instance : public Object
{
};

namespace Instances {

namespace fl {
class Object : public Instance
{
};
}

namespace fl_geom {

class Rectangle : public fl::Object
{
public:
    double height;
    double width;
    double x;
    double y;

    void containsRect(bool& result, Rectangle* rect);
};

// src: PC_PDB_2019 0x1423ceb60
void Rectangle::containsRect(bool& result, Rectangle* rect)
{
    if (!rect)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::NullReference, vm));
        return;
    }

    if (rect->height == 0.0 && rect->width == 0.0)
    {
        if (rect->x > x && rect->y > y)
        {
            result = true;
        }
        else
        {
            result = false;
        }
        return;
    }

    double rectX = rect->x;
    double rectY = rect->y;
    double curY = y;
    result = (x + width >= rectX + rect->width &&
              curY + height >= rect->height + rectY &&
              rectX >= x &&
              rectY >= curY);
}

}
}
}
}
}
}   // namespace f4m_1423ceb60

// @f4 0x1423cf020
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::decompose   as3_obj_geom_matrix3d.cpp:535
namespace f4m_1423cf030 {
// A garbage-collected object.  src: modding community (Scaleform GFx AS3 RefCountBaseGC)
struct GCObject {
    uint8_t unk00[0x18];
    int32_t refCount;
};

void GFx_ASStringNode_ReleaseNode(GCObject* object);

// A value holding a counted reference.
struct TraitValue {
    ~TraitValue() {
        GCObject* held = object;
        if (--held->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(held);
        }
    }

    uint64_t kind;
    GCObject* object;
};

struct ResultPointer {
    ResultPointer() : object(0) {}

    void* object;
};

struct VMContext {
    uint8_t unk00[0x80];
    void* machine;
};

struct ClassHolder {
    uint8_t unk00[0x28];
    VMContext* context;

    ResultPointer fl_geom_Matrix3D_decompose();
};

TraitValue VM_Error_ctor(uint32_t id, void* machine);
void AS3_VM_ThrowError(void* machine, const TraitValue& value);

// Throws error 1001 in the context's VM and returns an empty result.
ResultPointer ClassHolder::fl_geom_Matrix3D_decompose() {
    ResultPointer result;
    void* machine = context->machine;
    AS3_VM_ThrowError(machine, VM_Error_ctor(0x3e9, machine));
    return result;
}
}   // namespace f4m_1423cf030

// @f4 0x1423cf180
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::deltaTransformPoint   as3_obj_geom_matrix.cpp:177
namespace f4m_1423cf190 {
// src: PC_PDB_2019 0x1423cf190 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Point : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (base, members, deltaTransformPoint)
                    class Matrix : public fl::Object
                    {
                    public:
                        void deltaTransformPoint(SPtr<Point>& result, Point* point);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::deltaTransformPoint(SPtr<Point>& result, Point* point)
                    {
                        // a missing point is a type error; otherwise the point is mapped by the matrix without the translation
                        if (!point)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        double pointX = point->x;
                        double pointY = point->y;
                        Value args[] = {Value(a * pointX + c * pointY), Value(b * pointX + d * pointY)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cf190

// @f4 0x1423cf7b0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::equals   as3_obj_geom_vector3d.cpp:249
namespace f4m_1423cf7c0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullArgumentError = 0x3f1
    };

    class Error {
    public:
        ErrorID ID;
        unsigned int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& e);
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

struct Vector3D {
    char pad00[0x28];
    Traits* pTraits;
    char pad30[0x10];
    double x;
    double y;
    double z;
    double w;

    void equals(bool& result, const Vector3D* toCompare, bool allFour);
};

void Vector3D::equals(bool& result, const Vector3D* toCompare, bool allFour) {
    if (!toCompare) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    result = (x == toCompare->x && y == toCompare->y && z == toCompare->z);
    if (allFour) {
        result = result && (w == toCompare->w);
    }
}

}
}
}
}   // namespace f4m_1423cf7c0

// @f4 0x1423cfef0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::incrementBy   as3_obj_geom_vector3d.cpp:261
namespace f4m_1423cff00 {
struct Counted {
    uint8_t unk00[0x18];
    int32_t refCount;
};
void GFx_ASStringNode_ReleaseNode(Counted* object);

struct Ref {
    __forceinline ~Ref() {
        Counted* o = object;
        if (--o->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(o);
        }
    }
    uint64_t unk00;
    Counted* object;
};

struct World;
Ref VM_Error_ctor(uint32_t id, World* world);
void AS3_VM_ThrowTypeError(World* world, const Ref& ref);

struct Owner {
    uint8_t unk00[0x80];
    World* world;
};

struct Body {
    void fl_geom_Vector3D_incrementBy(void* unused, const Body* other);

    uint8_t unk00[0x28];
    Owner* owner;
    uint8_t unk30[0x10];
    double x;
    double y;
    double z;
};

// Adds other's offset, or resets through the world when there is none.
void Body::fl_geom_Vector3D_incrementBy(void* unused, const Body* other) {
    if (!other) {
        World* world = owner->world;
        AS3_VM_ThrowTypeError(world, VM_Error_ctor(0x3f1, world));
    } else {
        x = other->x + x;
        y = other->y + y;
        z = other->z + z;
    }
}
}   // namespace f4m_1423cff00

// @f4 0x1423d00c0
// Scaleform::GFx::AS3::Classes::fl_geom::Point::interpolate   as3_obj_geom_point.cpp:237
namespace f4m_1423d00d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class Value;
namespace Classes { namespace fl_geom { class Point; } }
extern const char DAT_142eb3c50[];
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f };
    enum { kNumber = 4 };

    Value(double n) throw() : Flags(kNumber)
    {
        Bonus.pWeak = 0;
        value.NumberValue = n;
    }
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
    union { double NumberValue; void* VObj; } value;
    void* extra;
};

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    bool Result;
};

class VM
{
public:
    friend class Classes::fl_geom::Point;
private:
    CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
};

class ClassTraits
{
public:
    char pad00[0x80];
    VM* pVM;                            // 0x80
    VM& GetVM() { return *pVM; }
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    char pad00[0x40];
    double x;                           // 0x40
    double y;                           // 0x48
};
} }

class Class
{
public:
    char pad00[0x28];
    ClassTraits* pTraits;               // 0x28
};

namespace Classes { namespace fl_geom {

class Point : public Class
{
public:
    void interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f);
};

// src: PC_PDB_2019 0x1423d00d0
void Point::interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f)
{
    Value args[2] = { Value((pt1->x - pt2->x) * f + pt2->x), Value((pt1->y - pt2->y) * f + pt2->y) };
    pTraits->GetVM().constructBuiltinObject((SPtr<Object>&)result, DAT_142eb3c50, 2, args);
}

} }

} } }
}   // namespace f4m_1423d00d0

// @f4 0x1423d0460
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::intersects   as3_obj_geom_rectangle.cpp:345
namespace f4m_1423d0470 {
// src: PC_PDB_2019 0x1423d0470 (Scaleform/GFx/AS3/Obj/Geom/AS3_Obj_Geom_All.cpp)
// Rectangle::intersects: throws a null-pointer error for a missing argument; otherwise true when both rectangles
// are non-empty and overlap (edges touching counts).

namespace Scaleform {
namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// src: PC_PDB_2019 (AS3::VM, the members used here)
class VM
{
public:
    enum ErrorID
    {
        eNullPointerError = 1009
    };

    // src: Scaleform SDK (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;              // 00
        ASString Message;    // 08
    };

    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits {

// src: Scaleform SDK (InstanceTraits::Traits, the VM reference)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVtable;             // 00
    void* pRCCRaw;             // 08
    void* pPrev;               // 10
    void* pNext;               // 18
    unsigned RefCount;         // 20
    void* pParent;             // 28
    void* pConstructor;        // 30
    void* pScope;              // 38
    void* pFile;               // 40
    void* pName;               // 48
    void* pNamespace;          // 50
    void* pSlots;              // 58
    void* pMethods;            // 60
    void* pVTable;             // 68
    void* pFirstOwnSlot;       // 70
    void* pMemSize;            // 78
    VM* pVM;                   // 80
};

} // namespace InstanceTraits

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object, the traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVtable;                     // 00
    void* pRCCRaw;                     // 08
    void* pPrev;                       // 10
    void* pNext;                       // 18
    unsigned RefCount;                 // 20
    InstanceTraits::Traits* pTraits;   // 28
    void* pDynAttrs;                   // 30
    void* pDynAttrsTail;               // 38
};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 (Instances::fl_geom::Rectangle)
class Rectangle : public fl::Object
{
public:
    void intersects(bool& result, Rectangle* toIntersect);

    double height;   // 40
    double width;    // 48
    double x;        // 50
    double y;        // 58
};

// src: PC_PDB_2019 0x1423d0470
void Rectangle::intersects(bool& result, Rectangle* toIntersect)
{
    if (!toIntersect)
        return GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));

    if (toIntersect->width <= 0 || toIntersect->height <= 0 || width <= 0 || height <= 0)
    {
        result = false;
        return;
    }
    if (y + height >= toIntersect->y && toIntersect->y + toIntersect->height >= y &&
        toIntersect->x + toIntersect->width >= x && x + width >= toIntersect->x)
        result = true;
    else
        result = false;
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423d0470

// @f4 0x1423d3d80
// Scaleform::GFx::AS3::Instances::fl_geom::Point::subtract   as3_obj_geom_point.cpp:125
namespace f4m_1423d3d90 {
// src: PC_PDB_2019 0x1423d3d90 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowTypeError(const Error& e);   // VM::ThrowTypeError (src: PDB 1.10.155)

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, subtract)
                    class Point : public fl::Object
                    {
                    public:
                        void subtract(SPtr<Point>& result, Point* v);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    void Point::subtract(SPtr<Point>& result, Point* v)
                    {
                        // a missing operand is a type error; otherwise the VM builds a new point from the difference
                        if (!v)
                        {
                            return GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        Value args[] = {Value(x - v->x), Value(y - v->y)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d3d90

// @f4 0x1423d54d0
// Scaleform::GFx::AS3::Instances::fl_geom::Point::toString   as3_obj_geom_point.cpp:137
namespace f4m_1423d54e0 {
// src: PC_PDB_2019 0x1423d54e0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode): a shared string's node, freed when its count
        // falls to zero
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, constructor)
        class ASStringNodeHolder
        {
        public:
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (base, constructors, destructor, operator+=, operator+, Append): a counted reference to a
        // string node
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator+=(const ASString& text) { Append(text); }
            ASString operator+(const ASString& text) const;
            void Append(const ASString& text);
        };

        // src: PDB 1.10.155 (CreateConstString, CreateConstStringNode and their parameters)
        class ASStringManager
        {
        public:
            ASString CreateConstString(const char* text)
            {
                return ASString(CreateConstStringNode(text, strlen(text), 0));
            }

            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);
        };

        namespace AS3
        {
            enum BuiltinType : int;
        }

        template <class Kind, int Count>
        class ASStringBuiltinManagerT;

        // src: PDB 1.10.155 (members, CreateConstString): the built-in names, then the manager that makes every other
        // string
        template <>
        class ASStringBuiltinManagerT<AS3::BuiltinType, 65>
        {
        public:
            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

        private:
            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, Release
            // and the helpers it calls): an ActionScript value; its value union as the PDB declares it, of which only
            // the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    VStruct VS;
                };

                Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager, AsString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                ASString AsString(const Value& value);

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

            private:
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, toString)
                    class Point : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                    };

                    // ActionScript's Point.toString: appends "(x=<x>, y=<y>)" to the result, each coordinate written as
                    // ActionScript writes a number.
                    void Point::toString(ASString& result)
                    {
                        result += GetStringManager().CreateConstString("(x=") + GetVM().AsString(Value(x)) +
                                  GetStringManager().CreateConstString(", ") + GetStringManager().CreateConstString("y=") +
                                  GetVM().AsString(Value(y)) + GetStringManager().CreateConstString(")");
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d54e0

// @f4 0x1423d5c70
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::toString   as3_obj_geom_vector3d.cpp:349
namespace f4m_1423d5c80 {
// src: PC_PDB_2019 0x1423d5c80 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, base classes,
// template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (struct, T, ExchangeAdd_NoSync)
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(target, amount); }
    };

    // src: PDB 1.10.155 (class, C2T_union with its members, ExchangeAdd_NoSync): the value passes through a union of
    // the class and the raw type
    template <class Counted>
    class AtomicOps
    {
        union C2T_union
        {
            Counted c;
            AtomicOpsRaw_4ByteImpl::T t;
        };

    public:
        static Counted ExchangeAdd_NoSync(volatile Counted* target, Counted amount)
        {
            C2T_union u;
            u.c = amount;
            u.t = AtomicOpsRaw_4ByteImpl::ExchangeAdd_NoSync(target, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (members with their union, DataDesc with its members, Release, GetLengthFlagBit and GetSize,
    // HeapType with its enumerators, the constructors, the destructor, GetData, the conversion to a C string, ToCStr,
    // GetSize, operator+): a counted UTF-8 string; the low bits of the data pointer hold the heap type
    class String
    {
    public:
        struct DataDesc
        {
            // the last user frees the data
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of Size says whether the length equals the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        String(const char*);
        String(const char*, unsigned __int64);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        String operator+(const char*) const;
        String operator+(const String&) const;

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, ToCStr, GetSize)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned __int64 GetSize() const { return pNode->Size; }

        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, the destructor, Append, operator+=)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            void Append(const char*, unsigned __int64);
            void Append(const char* text) { Append(text, strlen(text)); }
            void operator+=(const char* text) { Append(text); }
        };
    }

    // a C string and an ActionScript string, joined
    inline String operator+(const char* left, const GFx::ASString& right)
    {
        return String(left) + String(right.ToCStr(), right.GetSize());
    }

    inline String operator+(const String& left, const GFx::ASString& right)
    {
        return left + String(right.ToCStr(), right.GetSize());
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class WeakProxy;
            class VM;

            // src: PDB 1.10.155 (class, members, the kinds and masks used here, Extra with its member and constructor, V1U,
            // V2U, VStruct and VU with their members, the constructor from a number, the destructor, Release and the
            // helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value(double number) : Flags(kNumber)
                {
                    value.VNumber = number;
                }
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AsString)
            class VM
            {
            public:
                ASString AsString(const Value&);
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, the dereference)
            template <class Element>
            class SPtr
            {
            public:
                Element& operator*() const { return *pObject; }

            private:
                Element* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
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

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, toString)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    // Appends the vector as "(x=..., y=..., z=...)", each coordinate as ActionScript prints a Number.
                    void Vector3D::toString(ASString& result)
                    {
                        VM& machine = GetVM();

                        result += "(x=" + machine.AsString(Value(x)) +
                                  ", y=" +
                                  machine.AsString(Value(y)) +
                                  ", z=" +
                                  machine.AsString(Value(z)) +
                                  ")";
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d5c80

// @f4 0x1423d5fe0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topLeftGet   as3_obj_geom_rectangle.cpp:200
namespace f4m_1423d5ff0 {
// The object that receives the point lookup: the call is made on its +0x80
// member.  src: reasoned name
struct CallTarget {
    uint8_t pad000[0x80];
    void* m_pObject;        // 0x80
};

// The source of the two coordinates.  src: reasoned name
struct PointSource {
    uint8_t pad000[0x28];
    CallTarget* m_pCall;    // 0x28
    uint8_t pad030[0x20];
    double m_fX;            // 0x50
    double m_fY;            // 0x58
};

// A script value: the type tag, a pointer word and the numeric payload.
// src: reasoned name
struct GFxValue;

extern "C" void AS3_Value_ReleaseInternal(GFxValue* value);
extern "C" void AS3_Value_ReleaseWeakRef(GFxValue* value);

struct GFxValue {
    int32_t m_type;         // 0x00
    uint32_t m_pad4;        // 0x04
    uint64_t m_field8;      // 0x08
    double m_number;        // 0x10
    uint64_t m_pad18;       // 0x18

    void SetNumber(double value)
    {
        m_type = 4;
        m_field8 = 0;
        m_number = value;
    }

    ~GFxValue() throw()
    {
        if ((m_type & 0x1f) > 9) {
            unsigned char managed = (unsigned char)((unsigned int)m_type >> 9);
            if (managed & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

// The script method name.  src: STRING "flash.geom.Point"
extern "C" char DAT_142eb3c50[];

extern "C" void AS3_VM_constructBuiltinObject(void* object, void* out, void* argument, const char* name,
                              int count, GFxValue* values);

// Looks the point up on the script object and leaves the result in the caller's
// out value.  src: reasoned name
void fl_geom_Rectangle_topLeftGet(PointSource* self, void* argument)
{
    GFxValue values[2];
    values[0].SetNumber(self->m_fX);
    values[1].SetNumber(self->m_fY);

    void* out;
    AS3_VM_constructBuiltinObject(self->m_pCall->m_pObject, &out, argument, DAT_142eb3c50, 2, values);
}
}   // namespace f4m_1423d5ff0
