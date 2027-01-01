#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class StringBuffer; }
namespace Scaleform { namespace GFx { class ASString; class ASStringManager; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class CheckResult; class Class; class GASRefCountBase; class Object; class STPtr; class StringManager; class Traits; class VM; class VObject; class VSBase; class Value; class WeakProxy; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <class T> struct BoxArgV1; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class MiInd; struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { class Function; class FunctionBase; class ThunkFunction; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class CheckResult {
public:
    CheckResult(const Scaleform::GFx::AS3::CheckResult &);
    CheckResult(bool);
    ~CheckResult();
    void DoNotCheck() const;
    operator bool() const;
    bool operator==(bool) const;
    bool operator!() const;
private:
    Scaleform::GFx::AS3::CheckResult & operator=(const Scaleform::GFx::AS3::CheckResult &);
public:
    Scaleform::GFx::AS3::CheckResult & operator=(bool);
private:
    bool Result;  // 0x0
};

enum TCodeType {
    CT_Method,
    CT_Get,
    CT_Set,
};

struct ThunkInfo {
    typedef void (*TThunkFunc)(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::Abc::NamespaceKind GetNsKind() const;
    Scaleform::GFx::AS3::TCodeType GetCodeType() const;
    unsigned __int64 GetMinArgNum() const;
    unsigned __int64 GetMaxArgNum() const;
    unsigned __int64 GetDefArgNum() const;
    bool HasEllipsis() const;
    const Scaleform::GFx::AS3::TypeInfo * GetResultType() const;
    static void EmptyFunc(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void (*Method)(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);  // 0x0
    const Scaleform::GFx::AS3::TypeInfo ** ArgType;  // 0x8
    const char * Name;  // 0x10
    const char * NamespaceName;  // 0x18
    unsigned __int64 NsKind : 4;  // 0x20
    unsigned __int64 CodeType_ : 2;  // 0x20
    unsigned __int64 MinArgNum_ : 3;  // 0x20
    unsigned __int64 MaxArgNum_ : 12;  // 0x20
    unsigned __int64 Ellipsis_ : 1;  // 0x20
    unsigned __int64 DefArgNum_ : 10;  // 0x20
    const Scaleform::GFx::AS3::Abc::ConstValue * DefArgValue;  // 0x28
};

enum StrongRefType {
    StrongRefValue,
};

class Value {
public:
    enum NotRefCountedType {
        NotRefCounted,
    };
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
    enum Hint {
        hintNone,
        hintNumber,
        hintString,
    };
    enum TraceNullType {
        NotNull,
        Null,
        NullOrNot,
    };
    enum ObjectTag {
        otInvalid = -1,
        otObject,
        otClass = 2,
        otFunction = 4,
        otNamespace = 6,
        ObjectTagMask = 6,
    };
    struct HashFunctor {
        static unsigned __int64 SDBM_Hash(const void *, unsigned __int64, unsigned __int64);
        unsigned __int64 operator()(const Scaleform::GFx::AS3::Value &) const;
    };
    union Extra {
        Extra(Scaleform::GFx::AS3::WeakProxy *);
        Extra();
        Scaleform::GFx::AS3::WeakProxy * pWeakProxy;  // 0x0
    };
    union V1U {
        union {
            bool VBool;  // 0x0
            long VInt;  // 0x0
            unsigned long VUInt;  // 0x0
            Scaleform::GFx::ASStringNode * VStr;  // 0x0
            Scaleform::GFx::AS3::Object * VObj;  // 0x0
            Scaleform::GFx::AS3::Class * VClass;  // 0x0
            Scaleform::GFx::AS3::Instances::Function * VFunct;  // 0x0
            const Scaleform::GFx::AS3::ThunkInfo * VThunk;  // 0x0
            Scaleform::GFx::AS3::Instances::ThunkFunction * VThunkFunct;  // 0x0
            Scaleform::GFx::AS3::Instances::fl::Namespace * VNs;  // 0x0
            Scaleform::GFx::AS3::InstanceTraits::Traits * ITr;  // 0x0
            Scaleform::GFx::AS3::ClassTraits::Traits * CTr;  // 0x0
        };
    };
    union V2U {
        union {
            Scaleform::GFx::AS3::Object * VObj;  // 0x0
            const Scaleform::GFx::AS3::Traits * pTraits;  // 0x0
        };
    };
    struct VStruct {
        Scaleform::GFx::AS3::Value::V1U _1;  // 0x0
        Scaleform::GFx::AS3::Value::V2U _2;  // 0x8
    };
    union VU {
        VU(long, const Scaleform::GFx::AS3::Traits &);
        VU(Scaleform::GFx::AS3::Object *, long);
        VU(Scaleform::GFx::AS3::Object *, const Scaleform::GFx::AS3::ThunkInfo &);
        VU(Scaleform::GFx::AS3::ClassTraits::Traits &);
        VU(Scaleform::GFx::AS3::InstanceTraits::Traits &);
        VU(Scaleform::GFx::AS3::Instances::fl::Namespace *);
        VU(Scaleform::GFx::AS3::Instances::ThunkFunction *);
        VU(const Scaleform::GFx::AS3::ThunkInfo &);
        VU(Scaleform::GFx::AS3::Instances::Function *);
        VU(Scaleform::GFx::AS3::Class *);
        VU(Scaleform::GFx::AS3::Object *);
        VU(Scaleform::GFx::ASStringNode *);
        VU(double);
        VU(float);
        VU(unsigned long);
        VU(long);
        VU(bool);
        VU();
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        Scaleform::GFx::AS3::Instances::Function * GetFunct() const;
        const Scaleform::GFx::AS3::ThunkInfo & GetThunkFunct() const;
        const Scaleform::GFx::AS3::Traits & GetTraits() const;
        union {
            double VNumber;  // 0x0
            Scaleform::GFx::AS3::Value::VStruct VS;  // 0x0
        };
    };
    typedef double Number;
    Value(Scaleform::GFx::AS3::Object *, const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::PickType);
    Value(Scaleform::GFx::AS3::Value &, Scaleform::PickType);
    Value(Scaleform::GFx::AS3::ClassTraits::Traits &, Scaleform::GFx::AS3::Value::TraceNullType);
    Value(Scaleform::GFx::AS3::InstanceTraits::Traits &, Scaleform::GFx::AS3::Value::TraceNullType);
    Value(Scaleform::GFx::AS3::Object *, long, bool);
    Value(Scaleform::GFx::AS3::Object *, const Scaleform::GFx::AS3::ThunkInfo &);
    Value(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    Value(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    Value(Scaleform::GFx::AS3::Instances::Function *);
    Value(Scaleform::GFx::AS3::Class *);
    Value(Scaleform::GFx::AS3::Object *);
    Value(Scaleform::GFx::ASStringNode *);
    Value(const Scaleform::GFx::ASString &);
    Value(const Scaleform::GFx::AS3::ThunkInfo &);
    Value(double);
    Value(float);
    Value(unsigned long);
    Value(unsigned __int64);
    Value(long);
    Value(bool);
    Value(long, const Scaleform::GFx::AS3::Traits &, Scaleform::GFx::AS3::Value::KindType);
    Value(Scaleform::GFx::AS3::Abc::MiInd, const Scaleform::GFx::AS3::Traits &);
    Value();
    Value(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::StrongRefType);
    Value(Scaleform::GFx::AS3::VSBase &);
    Value(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value::NotRefCountedType);
    Value(const Scaleform::GFx::AS3::Value &);
    ~Value();
    void Assign(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    void Assign(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    void Assign(Scaleform::GFx::AS3::Instances::Function *);
    void Assign(Scaleform::GFx::AS3::Class *);
    void Assign(Scaleform::GFx::AS3::Object *);
    void Assign(Scaleform::GFx::ASStringNode *);
    void Assign(const Scaleform::GFx::ASString &);
    void Assign(const Scaleform::GFx::AS3::ThunkInfo &);
    void Assign(double);
    void Assign(unsigned long);
    void Assign(long);
    void Assign(bool);
    void Assign(const Scaleform::GFx::AS3::Value &);
    void AssignUnsafe(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    void AssignUnsafe(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    void AssignUnsafe(Scaleform::GFx::AS3::Instances::Function *);
    void AssignUnsafe(Scaleform::GFx::AS3::Class *);
    void AssignUnsafe(Scaleform::GFx::AS3::Object *);
    void AssignUnsafe(Scaleform::GFx::ASStringNode *);
    void AssignUnsafe(const Scaleform::GFx::ASString &);
    void AssignUnsafe(const Scaleform::GFx::AS3::ThunkInfo &);
    void AssignUnsafe(double);
    void AssignUnsafe(unsigned long);
    void AssignUnsafe(long);
    void AssignUnsafe(bool);
    void AssignUnsafe(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::AS3::Instances::Function *);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::AS3::Class *);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::AS3::Object *);
    Scaleform::GFx::AS3::Value & operator=(Scaleform::GFx::ASStringNode *);
    Scaleform::GFx::AS3::Value & operator=(const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value & operator=(const Scaleform::GFx::AS3::ThunkInfo &);
    Scaleform::GFx::AS3::Value & operator=(double);
    Scaleform::GFx::AS3::Value & operator=(unsigned long);
    Scaleform::GFx::AS3::Value & operator=(long);
    Scaleform::GFx::AS3::Value & operator=(bool);
    Scaleform::GFx::AS3::Value & operator=(const Scaleform::GFx::AS3::Value &);
    void Pick(Scaleform::GFx::AS3::VSBase &);
    void Pick(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    void Pick(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    void Pick(Scaleform::GFx::AS3::Instances::FunctionBase *);
    void Pick(Scaleform::GFx::AS3::Instances::Function *);
    void Pick(Scaleform::GFx::AS3::Class *);
    void Pick(Scaleform::GFx::AS3::Object *);
    void Pick(Scaleform::GFx::AS3::Value &);
    void PickUnsafe(Scaleform::GFx::AS3::VSBase &);
    void PickUnsafe(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    void PickUnsafe(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    void PickUnsafe(Scaleform::GFx::AS3::Instances::FunctionBase *);
    void PickUnsafe(Scaleform::GFx::AS3::Instances::Function *);
    void PickUnsafe(Scaleform::GFx::AS3::Class *);
    void PickUnsafe(Scaleform::GFx::AS3::Object *);
    void PickUnsafe(Scaleform::GFx::AS3::Value &);
    void SetUndefined();
    void SetUndefinedUnsafe();
    void SetNull();
    void SetNullUnsafe();
    void SetBool(bool);
    void SetBoolUnsafe(bool);
    void SetSInt32(long);
    void SetSInt32Unsafe(long);
    void SetUPInt(unsigned __int64);
    void SetUPIntUnsafe(unsigned __int64);
    void SetUInt32(unsigned long);
    void SetUInt32Unsafe(unsigned long);
    void SetNumber(double);
    void SetNumberUnsafe(double);
    void SetWith(bool);
    void SetWeakRef(bool);
    void SetArtificialClass(bool);
    void SetSuperCall(bool);
    void Swap(Scaleform::GFx::AS3::Value &);
    void SetTraceNullType(Scaleform::GFx::AS3::Value::TraceNullType);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    const Scaleform::GFx::AS3::ThunkInfo & GetThunkFunct() const;
    bool AsBool() const;
    bool & AsBool();
    long AsInt() const;
    long & AsInt();
    unsigned long AsUInt() const;
    unsigned long & AsUInt();
    double AsNumber() const;
    double & AsNumber();
    Scaleform::GFx::ASStringNode * AsStringNode() const;
    Scaleform::GFx::ASString AsString() const;
    Scaleform::GFx::AS3::Object * GetObjectA() const;
    Scaleform::GFx::AS3::GASRefCountBase * GetGASRefCountBase() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace * GetNamespace() const;
    Scaleform::GFx::AS3::Object * GetClosure() const;
    Scaleform::GFx::AS3::GASRefCountBase ** AsGASRefCountBasePtrPtr() const;
    Scaleform::GFx::AS3::GASRefCountBase ** AsClosurePtrPtr() const;
    const Scaleform::GFx::AS3::Class & AsClass() const;
    Scaleform::GFx::AS3::Class & AsClass();
    const Scaleform::GFx::AS3::Instances::Function & AsFunction() const;
    Scaleform::GFx::AS3::Instances::Function & AsFunction();
    const Scaleform::GFx::AS3::ThunkInfo & AsThunk() const;
    const Scaleform::GFx::AS3::Instances::ThunkFunction & AsThunkFunction() const;
    const Scaleform::GFx::AS3::Instances::fl::Namespace & AsNamespace() const;
    const Scaleform::GFx::AS3::Traits & GetTraits() const;
    static const Scaleform::GFx::AS3::Value & GetUndefined();
    static const Scaleform::GFx::AS3::Value & GetNull();
    bool IsWeakRef() const;
    bool IsValidWeakRef() const;
    bool MakeWeakRef();
    bool MakeStrongRef();
    Scaleform::GFx::AS3::Value::KindType GetKind() const;
    Scaleform::GFx::AS3::Value::ObjectTag GetObjectTag() const;
    Scaleform::GFx::ASStringNode * GetStringNode() const;
    Scaleform::GFx::AS3::Abc::MiInd GetMethodInfoInd() const;
    long GetVTableInd() const;
    Scaleform::GFx::AS3::Value::TraceNullType GetTraceNullType() const;
    bool GetWith() const;
    bool IsArtificialClass() const;
    bool IsSuperCall() const;
    bool IsTraceNull() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits() const;
    Scaleform::GFx::AS3::ClassTraits::Traits & GetClassTraits() const;
    bool IsTraceNullOrUndefined() const;
    Scaleform::GFx::AS3::CheckResult Convert2PrimitiveValueUnsafe(Scaleform::GFx::ASStringManager &, Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value::Hint) const;
    Scaleform::GFx::AS3::CheckResult Convert2PrimitiveValueUnsafeHintNumber(Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::CheckResult ToPrimitiveValue(Scaleform::GFx::ASStringManager &);
    Scaleform::GFx::AS3::CheckResult ToPrimitiveValueHintNumber();
    bool Convert2Boolean() const;
    void ToBooleanValue();
    Scaleform::GFx::AS3::CheckResult Convert2NumberInline(double &) const;
    Scaleform::GFx::AS3::CheckResult Convert2Number(double &) const;
    Scaleform::GFx::AS3::CheckResult ToNumberValueInline();
    Scaleform::GFx::AS3::CheckResult ToNumberValue();
    Scaleform::GFx::AS3::CheckResult Convert2Int32(long &) const;
    Scaleform::GFx::AS3::CheckResult ToInt32Value();
    Scaleform::GFx::AS3::CheckResult Convert2UInt32(unsigned long &) const;
    Scaleform::GFx::AS3::CheckResult ToUInt32Value();
    Scaleform::GFx::AS3::CheckResult Convert2String(Scaleform::StringBuffer &) const;
    Scaleform::GFx::AS3::CheckResult Convert2String(Scaleform::GFx::ASString &) const;
    Scaleform::GFx::AS3::CheckResult ToStringValue(Scaleform::GFx::AS3::StringManager &);
    void Clean();
    bool IsNull() const;
    bool IsInt() const;
    static bool IsInt(const Scaleform::GFx::AS3::Value::KindType);
    bool IsIntStrict() const;
    static bool IsIntStrict(const Scaleform::GFx::AS3::Value::KindType);
    bool IsBool() const;
    static bool IsBool(const Scaleform::GFx::AS3::Value::KindType);
    bool IsUInt() const;
    static bool IsUInt(const Scaleform::GFx::AS3::Value::KindType);
    bool IsUIntStrict() const;
    static bool IsUIntStrict(const Scaleform::GFx::AS3::Value::KindType);
    bool IsNumber() const;
    static bool IsNumber(const Scaleform::GFx::AS3::Value::KindType);
    bool IsString() const;
    static bool IsString(const Scaleform::GFx::AS3::Value::KindType);
    bool IsUndefined() const;
    static bool IsUndefined(const Scaleform::GFx::AS3::Value::KindType);
    bool IsNullOrUndefined() const;
    bool IsFunction() const;
    static bool IsFunction(const Scaleform::GFx::AS3::Value::KindType);
    bool IsObjectStrict() const;
    static bool IsObjectStrict(const Scaleform::GFx::AS3::Value::KindType);
    bool IsClass() const;
    static bool IsClass(const Scaleform::GFx::AS3::Value::KindType);
    bool IsObject() const;
    static bool IsObject(const Scaleform::GFx::AS3::Value::KindType);
    bool IsThunk() const;
    static bool IsThunk(const Scaleform::GFx::AS3::Value::KindType);
    bool HasThunk() const;
    static bool HasThunk(const Scaleform::GFx::AS3::Value::KindType);
    bool IsThunkFunction() const;
    static bool IsThunkFunction(const Scaleform::GFx::AS3::Value::KindType);
    bool IsNamespace() const;
    static bool IsNamespace(const Scaleform::GFx::AS3::Value::KindType);
    bool IsThunkClosure() const;
    static bool IsThunkClosure(const Scaleform::GFx::AS3::Value::KindType);
    bool IsMethodInd() const;
    static bool IsMethodInd(const Scaleform::GFx::AS3::Value::KindType);
    bool IsVTableInd() const;
    static bool IsVTableInd(const Scaleform::GFx::AS3::Value::KindType);
    bool IsVTableIndClosure() const;
    static bool IsVTableIndClosure(const Scaleform::GFx::AS3::Value::KindType);
    bool IsClosure() const;
    static bool IsClosure(const Scaleform::GFx::AS3::Value::KindType);
    bool IsCallable() const;
    static bool IsCallable(const Scaleform::GFx::AS3::Value::KindType);
    bool IsNumeric() const;
    static bool IsNumeric(const Scaleform::GFx::AS3::Value::KindType);
    bool IsPrimitive() const;
    static bool IsPrimitive(const Scaleform::GFx::AS3::Value::KindType);
    bool IsRefCounted() const;
    static bool IsRefCounted(const Scaleform::GFx::AS3::Value::KindType);
    bool IsGarbageCollectable() const;
    bool IsTraits() const;
    static bool IsTraits(const Scaleform::GFx::AS3::Value::KindType);
    bool IsClassTraits() const;
    static bool IsClassTraits(const Scaleform::GFx::AS3::Value::KindType);
    bool IsInstanceTraits() const;
    static bool IsInstanceTraits(const Scaleform::GFx::AS3::Value::KindType);
    bool IsNaN() const;
    bool IsPOSITIVE_INFINITY() const;
    bool IsNEGATIVE_INFINITY() const;
    bool IsNaNOrInfinity() const;
    bool IsPOSITIVE_ZERO() const;
    bool IsNEGATIVE_ZERO() const;
    bool IsNaN_OR_NP_ZERO() const;
    bool operator==(const Scaleform::GFx::AS3::Value &) const;
    bool operator!=(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::Value operator()(Scaleform::GFx::AS3::VM &) const;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> constructor(Scaleform::GFx::AS3::VM &) const;
private:
    void AddRefString() const;
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefMethodClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void AddRef() const;
    void Release();
    Scaleform::GFx::AS3::GASRefCountBase * GetWeakBase() const;
    static unsigned long GetFlags(Scaleform::GFx::AS3::Value::KindType);
    void SetFlags(unsigned long);
    void SetKind(Scaleform::GFx::AS3::Value::KindType);
    Scaleform::GFx::AS3::CheckResult Convert2NumberInternal(double &, Scaleform::GFx::AS3::Value::KindType) const;
    unsigned long Flags;  // 0x0
    Scaleform::GFx::AS3::Value::Extra Bonus;  // 0x8
    Scaleform::GFx::AS3::Value::VU value;  // 0x10
};

class VObject : public Scaleform::GFx::AS3::Value {
public:
    VObject(Scaleform::GFx::AS3::Object *, long, bool);
    VObject(Scaleform::GFx::AS3::Object *, const Scaleform::GFx::AS3::ThunkInfo &);
    VObject(Scaleform::GFx::AS3::Instances::fl::Namespace *);
    VObject(Scaleform::GFx::AS3::Instances::ThunkFunction *);
    VObject(Scaleform::GFx::AS3::Instances::Function *);
    VObject(Scaleform::GFx::AS3::Class *);
    VObject(Scaleform::GFx::AS3::Object *);
    VObject(Scaleform::GFx::ASStringNode *);
    VObject(const Scaleform::GFx::ASString &);
    VObject(const Scaleform::GFx::AS3::ThunkInfo &);
    VObject(double);
    VObject(unsigned long);
    VObject(unsigned __int64);
    VObject(long);
    VObject(bool);
    VObject(long, const Scaleform::GFx::AS3::Traits &, Scaleform::GFx::AS3::Value::KindType);
    VObject(Scaleform::GFx::AS3::Abc::MiInd, const Scaleform::GFx::AS3::Traits &);
    VObject();
    VObject(const Scaleform::GFx::AS3::VObject &, Scaleform::GFx::AS3::StrongRefType);
    VObject(Scaleform::GFx::AS3::VSBase &);
    VObject(const Scaleform::GFx::AS3::VObject &, Scaleform::GFx::AS3::Value::NotRefCountedType);
    VObject(const Scaleform::GFx::AS3::VObject &);
};

class STPtr {
public:
    typedef Scaleform::GFx::AS3::GASRefCountBase ObjType;
    typedef Scaleform::GFx::AS3::STPtr SelfType;
    STPtr(const Scaleform::GFx::AS3::STPtr &);
    STPtr(const Scaleform::GFx::AS3::Value &);
    STPtr();
    ~STPtr();
    Scaleform::GFx::AS3::STPtr & operator=(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::STPtr & operator=(const Scaleform::GFx::AS3::STPtr &);
    Scaleform::GFx::AS3::STPtr & SetValue(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::STPtr & Set(const Scaleform::GFx::AS3::STPtr &);
    void GetValue(Scaleform::GFx::AS3::Value &);
    void GetValueUnsafe(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::GASRefCountBase * GetPtr() const;
    operator Scaleform::GFx::AS3::GASRefCountBase *() const;
private:
    Scaleform::GFx::AS3::GASRefCountBase * GetAddrNoTag() const;
    Scaleform::GFx::AS3::GASRefCountBase * GetRawAddr() const;
    static Scaleform::GFx::AS3::GASRefCountBase * MakeAddr(const Scaleform::GFx::AS3::Value &);
    void AddRef() const;
    void Release() const;
    Scaleform::GFx::AS3::GASRefCountBase * pObject;  // 0x0
};

enum Boolean3 {
    undefined3,
    true3,
    false3,
};

template <class T>
struct BoxArgV1 {
    // TODO BoxArgV1: void BoxArgV1(DEPENDENT, Scaleform::GFx::AS3::StringManager &)
    Scaleform::GFx::AS3::BoxArgV1<T> & operator=(const Scaleform::GFx::AS3::BoxArgV1<T> &);
    const Scaleform::GFx::AS3::Value V;
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
