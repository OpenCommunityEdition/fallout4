#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_asutils.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_hash.h"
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
    CheckResult(const CheckResult &other) : Result(other.Result) { }
    CheckResult(bool v) : Result(v) { }
    ~CheckResult() { }
    void DoNotCheck() const { }
    operator bool() const { return Result; }
    bool operator==(bool v) const { return Result == v; }
    bool operator!() const { return Result == false; }
private:
    CheckResult &operator=(const CheckResult &);
public:
    CheckResult &operator=(bool v) {
        Result = v;
        return *this;
    }
private:
    bool Result;
};

// The names of the namespaces of built-in members
extern const char *const NS_AS3;
extern const char *const NS_flash_proxy;
extern const char *const NS_Vector;
extern const char *const NS_XML;

// The number of arguments of a method that takes any number of them
#define SF_AS3_VARARGNUM 0xFFF

enum TCodeType {
    CT_Method,
    CT_Get,
    CT_Set,
};

struct ThunkInfo {
    typedef void (*TThunkFunc)(const ThunkInfo &, VM &, const Value &, Value &, unsigned, const Value *);
    Abc::NamespaceKind GetNsKind() const { return Abc::NamespaceKind(NsKind); }
    TCodeType GetCodeType() const { return TCodeType(CodeType_); }
    UPInt GetMinArgNum() const { return MinArgNum_; }
    UPInt GetMaxArgNum() const { return MaxArgNum_; }
    UPInt GetDefArgNum() const { return DefArgNum_; }
    bool HasEllipsis() const { return Ellipsis_ == 1; }
    const TypeInfo *GetResultType() const { return *ArgType; }
    static void EmptyFunc(const ThunkInfo &, VM &, const Value &, Value &, unsigned, const Value *);
    void (*Method)(const ThunkInfo &, VM &, const Value &, Value &, unsigned, const Value *);
    const TypeInfo **ArgType;
    const char *Name;
    const char *NamespaceName;
    UPInt NsKind : 4;
    UPInt CodeType_ : 2;
    UPInt MinArgNum_ : 3;
    UPInt MaxArgNum_ : 12;
    UPInt Ellipsis_ : 1;
    UPInt DefArgNum_ : 10;
    const Abc::ConstValue *DefArgValue;
};

enum StrongRefType {
    StrongRefValue,
};

bool StrictEqual(const Value &l, const Value &r);
ASString AsString(const Value &v, StringManager &sm);

class Value {
    friend class VSBase;
    friend class VM;

    friend class STPtr;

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
        static UPInt SDBM_Hash(const void *, UPInt, UPInt);
        UPInt operator()(const Value &) const;
    };
    union Extra {
        Extra(WeakProxy *proxy) : pWeakProxy(proxy) { }
        Extra() : pWeakProxy(0) { }
        WeakProxy *pWeakProxy;
    };
    union V1U {
        union {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode *VStr;
            Object *VObj;
            Class *VClass;
            Instances::Function *VFunct;
            const ThunkInfo *VThunk;
            Instances::ThunkFunction *VThunkFunct;
            Instances::fl::Namespace *VNs;
            InstanceTraits::Traits *ITr;
            ClassTraits::Traits *CTr;
        };
    };
    union V2U {
        union {
            Object *VObj;
            const Traits *pTraits;
        };
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        VU(long v, const Traits &tr) {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }

        VU(Object *_this, long v) {
            VS._2.VObj = _this;
            VS._1.VInt = v;
        }

        VU(Object *_this, const ThunkInfo &v) {
            VS._2.VObj = _this;
            VS._1.VThunk = &v;
        }

        VU(ClassTraits::Traits &v) { VS._1.CTr = &v; }
        VU(InstanceTraits::Traits &v) { VS._1.ITr = &v; }
        VU(Instances::fl::Namespace *v) { VS._1.VNs = v; }
        VU(Instances::ThunkFunction *v) { VS._1.VThunkFunct = v; }
        VU(const ThunkInfo &v) { VS._1.VThunk = &v; }
        VU(Instances::Function *v) { VS._1.VFunct = v; }
        VU(Class *v) { VS._1.VClass = v; }
        VU(Object *v) { VS._1.VObj = v; }
        VU(ASStringNode *v) { VS._1.VStr = v; }
        VU(double v) { VNumber = v; }
        VU(float v) { VNumber = v; }
        VU(unsigned long v) { VS._1.VUInt = v; }
        VU(long v) { VS._1.VInt = v; }
        VU(bool v) { VS._1.VBool = v; }
        VU() { }
        operator bool &() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator long &() { return VS._1.VInt; }
        operator long() const { return VS._1.VInt; }
        operator unsigned long &() { return VS._1.VUInt; }
        operator unsigned long() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator double &() { return VNumber; }
        operator double() const { return VNumber; }
        operator ASStringNode *() const { return VS._1.VStr; }
        operator Object *() const { return VS._1.VObj; }
        operator Class *() const { return VS._1.VClass; }
        operator Instances::Function *() const { return VS._1.VFunct; }
        operator const ThunkInfo &() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction *() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace *() const { return VS._1.VNs; }
        Instances::Function *GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo &GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits &GetTraits() const { return *VS._2.pTraits; }
        union {
            double VNumber;
            Value::VStruct VS;
        };
    };
    typedef double Number;

private:
    enum {
        kindMask = 0x1F,
        valueTypeMask = 0x60,
        valueTypeOffset = 5,
        withMask = 0x100,
        weakRefMask = 0x200,
        artClassMask = 0x400,
        superCallMask = 0x800
    };

public:
    Value(Object *_this, const ThunkInfo &v, PickType) : Flags(kThunkClosure), value(_this, v) { }
    Value(Value &other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.SetFlags(kUndefined); }
    Value(ClassTraits::Traits &v, TraceNullType type = NullOrNot) : Flags(kClassTraits), value(v) {
        SetTraceNullType(type);
        SetWith(false);
    }
    Value(InstanceTraits::Traits &v, TraceNullType type = NullOrNot) : Flags(kInstanceTraits), value(v) {
        SetTraceNullType(type);
        SetWith(false);
    }
    Value(Object *_this, long v, bool superCall = false) : Flags(kVTableIndClosure), value(_this, v) {
        AddRefClosure();
        SetSuperCall(superCall);
    }
    Value(Object *_this, const ThunkInfo &v) : Flags(kThunkClosure), value(_this, v) { AddRefClosure(); }
    Value(Instances::fl::Namespace *);
    Value(Instances::ThunkFunction *);
    Value(Instances::Function *);
    Value(Class *);
    Value(Object *);
    Value(ASStringNode *);
    Value(const ASString &);
    Value(const ThunkInfo &v) : Flags(kThunk), value(v) { }
    Value(double v) : Flags(kNumber), value(v) { }
    Value(float v) : Flags(kNumber), value(v) { }
    Value(unsigned long v) : Flags(kUInt), value(v) { }
    Value(UPInt v) : Flags(kUInt), value((unsigned long)v) { }
    Value(long v) : Flags(kInt), value(v) { }
    Value(bool v) : Flags(kBoolean), value(v) { }
    Value(long v, const Traits &tr, KindType kind = kVTableInd) : Flags(kind), value(v, tr) { }
    Value(Abc::MiInd v, const Traits &tr) : Flags(kMethodInd), value(v.Get(), tr) { }
    Value() : Flags(kUndefined) { }
    Value(const Value &, StrongRefType);
    Value(VSBase &);
    Value(const Value &other, NotRefCountedType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { }
    Value(const Value &other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
    ~Value() { Release(); }
    void Assign(Instances::fl::Namespace *);
    void Assign(Instances::ThunkFunction *);
    void Assign(Instances::Function *);
    void Assign(Class *);
    void Assign(Object *);
    void Assign(ASStringNode *);
    void Assign(const ASString &);
    void Assign(const ThunkInfo &v) {
        Release();
        AssignUnsafe(v);
    }
    void Assign(double v) {
        Release();
        AssignUnsafe(v);
    }
    void Assign(unsigned long v) {
        Release();
        AssignUnsafe(v);
    }
    void Assign(long v) {
        Release();
        AssignUnsafe(v);
    }
    void Assign(bool v) {
        Release();
        AssignUnsafe(v);
    }
    void Assign(const Value &);
    void AssignUnsafe(Instances::fl::Namespace *);
    void AssignUnsafe(Instances::ThunkFunction *);
    void AssignUnsafe(Instances::Function *);
    void AssignUnsafe(Class *);
    void AssignUnsafe(Object *);
    void AssignUnsafe(ASStringNode *);
    void AssignUnsafe(const ASString &);
    void AssignUnsafe(const ThunkInfo &v) {
        SetKind(kThunk);
        value = v;
    }
    void AssignUnsafe(double v) {
        SetKind(kNumber);
        value = v;
    }
    void AssignUnsafe(unsigned long v) {
        SetKind(kUInt);
        value = v;
    }
    void AssignUnsafe(long v) {
        SetKind(kInt);
        value = v;
    }
    void AssignUnsafe(bool v) {
        SetKind(kBoolean);
        value = v;
    }
    void AssignUnsafe(const Value &);
    Value &operator=(Instances::fl::Namespace *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(Instances::ThunkFunction *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(Instances::Function *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(Class *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(Object *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(ASStringNode *v) {
        Assign(v);
        return *this;
    }
    Value &operator=(const ASString &v) {
        Assign(v);
        return *this;
    }
    Value &operator=(const ThunkInfo &v) {
        Assign(v);
        return *this;
    }
    Value &operator=(double v) {
        Assign(v);
        return *this;
    }
    Value &operator=(unsigned long v) {
        Assign(v);
        return *this;
    }
    Value &operator=(long v) {
        Assign(v);
        return *this;
    }
    Value &operator=(bool v) {
        Assign(v);
        return *this;
    }
    Value &operator=(const Value &v) {
        Assign(v);
        return *this;
    }
    void Pick(VSBase &);
    void Pick(Instances::fl::Namespace *);
    void Pick(Instances::ThunkFunction *);
    void Pick(Instances::FunctionBase *);
    void Pick(Instances::Function *);
    void Pick(Class *);
    void Pick(Object *);
    void Pick(Value &);
    void PickUnsafe(VSBase &);
    void PickUnsafe(Instances::fl::Namespace *);
    void PickUnsafe(Instances::ThunkFunction *);
    void PickUnsafe(Instances::FunctionBase *);
    void PickUnsafe(Instances::Function *);
    void PickUnsafe(Class *);
    void PickUnsafe(Object *);
    void PickUnsafe(Value &);
    template <class T> Value(const SPtr<T> &v) : Flags(kUndefined) { AssignUnsafe(v.GetPtr()); }
    template <class T> Value(SPtr<T> &v, PickType) : Flags(kUndefined) { PickUnsafe(v); }
    template <class T> Value(Pickable<T> v) : Flags(kUndefined) { PickUnsafe(v); }

    template <class U, class HashF>
    Value(const HashNode<Value, U, HashF> &node) : Flags(node.First.Flags), Bonus(node.First.Bonus), value(node.First.value) {
        node.First.AddRef();
    }

    template <class T> void Assign(const SPtr<T> &v) { Assign(v.GetPtr()); }
    template <class T> void AssignUnsafe(const SPtr<T> &v) { AssignUnsafe(v.GetPtr()); }

    template <class T> Value &operator=(const SPtr<T> &v) {
        Assign(v.GetPtr());
        return *this;
    }

    template <class T> void PickUnsafe(SPtr<T> &v) {
        PickUnsafe(v.GetPtr());
        v.GetRawRef() = 0;
    }

    template <class T> void Pick(Pickable<T> v) { Pick(v.GetPtr()); }
    template <class T> void PickUnsafe(Pickable<T> v) { PickUnsafe(v.GetPtr()); }

    template <class T> Value &operator=(Pickable<T> v) {
        Pick(v.GetPtr());
        return *this;
    }

    void SetUndefined() {
        Release();
        SetUndefinedUnsafe();
    }
    void SetUndefinedUnsafe() { Flags &= ~0x1F; }
    void SetNull() {
        Release();
        SetNullUnsafe();
    }
    void SetNullUnsafe() {
        SetKind(kObject);
        value = (Object *)0;
    }
    void SetBool(bool v) {
        Release();
        SetBoolUnsafe(v);
    }
    void SetBoolUnsafe(bool v) {
        SetKind(kBoolean);
        value = v;
    }
    void SetSInt32(long v) {
        Release();
        SetSInt32Unsafe(v);
    }
    void SetSInt32Unsafe(long v) {
        SetKind(kInt);
        value = v;
    }
    void SetUPInt(UPInt v) {
        Release();
        SetUPIntUnsafe(v);
    }
    void SetUPIntUnsafe(UPInt v) {
        SetKind(kUInt);
        value = (unsigned long)v;
    }
    void SetUInt32(unsigned long v) {
        Release();
        SetUInt32Unsafe(v);
    }
    void SetUInt32Unsafe(unsigned long v) {
        SetKind(kUInt);
        value = v;
    }
    void SetNumber(double v) {
        Release();
        SetNumberUnsafe(v);
    }
    void SetNumberUnsafe(double v) {
        SetKind(kNumber);
        value = v;
    }
    void SetWith(bool v) {
        Flags &= ~withMask;
        Flags |= -long(v) & withMask;
    }
    void SetWeakRef(bool v) {
        Flags &= ~weakRefMask;
        Flags |= -long(v) & weakRefMask;
    }
    void SetArtificialClass(bool v) {
        Flags &= ~artClassMask;
        Flags |= -long(v) & artClassMask;
    }
    void SetSuperCall(bool v) {
        Flags &= ~superCallMask;
        Flags |= -long(v) & superCallMask;
    }
    void Swap(Value &);
    void SetTraceNullType(TraceNullType v) {
        Flags &= ~valueTypeMask;
        Flags |= v << valueTypeOffset;
    }
    operator ASStringNode *() const { return value.VS._1.VStr; }
    operator ASString() const { return value.VS._1.VStr; }
    operator bool &() { return value.VS._1.VBool; }
    operator bool() const { return value.VS._1.VBool; }
    operator long &() { return value.VS._1.VInt; }
    operator long() const { return value.VS._1.VInt; }
    operator unsigned long &() { return value.VS._1.VUInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator double &() { return value.VNumber; }
    operator double() const { return value.VNumber; }
    operator SPtr<Object>() const;
    operator Object &() const { return *value.VS._1.VObj; }
    operator Class &() const { return *value.VS._1.VClass; }
    operator Instances::Function &() const { return *value.VS._1.VFunct; }
    operator const ThunkInfo &() const { return *value.VS._1.VThunk; }
    operator Instances::ThunkFunction &() const { return *value.VS._1.VThunkFunct; }
    operator Instances::fl::Namespace &() const { return *value.VS._1.VNs; }
    const ThunkInfo &GetThunkFunct() const { return *value.VS._1.VThunk; }
    bool AsBool() const { return value.VS._1.VBool; }
    bool &AsBool() { return value.VS._1.VBool; }
    long AsInt() const { return value.VS._1.VInt; }
    long &AsInt() { return value.VS._1.VInt; }
    unsigned long AsUInt() const { return value.VS._1.VInt; }
    unsigned long &AsUInt() { return value.VS._1.VUInt; }
    double AsNumber() const { return value.VNumber; }
    double &AsNumber() { return value.VNumber; }
    ASStringNode *AsStringNode() const { return value.VS._1.VStr; }
    ASString AsString() const { return value.VS._1.VStr; }
    Object *GetObjectA() const { return value.VS._1.VObj; }
    GASRefCountBase *GetGASRefCountBase() const { return (GASRefCountBase *)value.VS._1.VObj; }
    Instances::fl::Namespace *GetNamespace() const { return value.VS._1.VNs; }
    Object *GetClosure() const { return value.VS._2.VObj; }
    GASRefCountBase **AsGASRefCountBasePtrPtr() const;
    GASRefCountBase **AsClosurePtrPtr() const;
    const Class &AsClass() const { return *value.VS._1.VClass; }
    Class &AsClass() { return *value.VS._1.VClass; }
    const Instances::Function &AsFunction() const { return *value.VS._1.VFunct; }
    Instances::Function &AsFunction() { return *value.VS._1.VFunct; }
    const ThunkInfo &AsThunk() const { return *value.VS._1.VThunk; }
    const Instances::ThunkFunction &AsThunkFunction() const { return *value.VS._1.VThunkFunct; }
    const Instances::fl::Namespace &AsNamespace() const { return *value.VS._1.VNs; }
    const Traits &GetTraits() const { return *value.VS._2.pTraits; }
    static const Value &GetUndefined();
    static const Value &GetNull();
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    bool IsValidWeakRef() const;
    bool MakeWeakRef();
    bool MakeStrongRef();
    KindType GetKind() const { return KindType(Flags & kindMask); }
    Value::ObjectTag GetObjectTag() const;
    ASStringNode *GetStringNode() const { return value.VS._1.VStr; }
    Abc::MiInd GetMethodInfoInd() const { return Abc::MiInd(value.VS._1.VInt); }
    long GetVTableInd() const { return value.VS._1.VInt; }
    TraceNullType GetTraceNullType() const { return TraceNullType((Flags & valueTypeMask) >> valueTypeOffset); }
    bool GetWith() const { return (Flags >> 8) & 1; }
    bool IsArtificialClass() const { return (Flags >> 10) & 1; }
    bool IsSuperCall() const { return (Flags >> 11) & 1; }
    bool IsTraceNull() const { return GetTraceNullType() == Null; }
    InstanceTraits::Traits &GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits &GetClassTraits() const { return *value.VS._1.CTr; }
    bool IsTraceNullOrUndefined() const { return IsNullOrUndefined() || IsTraceNull(); }
    CheckResult Convert2PrimitiveValueUnsafe(ASStringManager &, Value &, Value::Hint) const;
    CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value &) const;
    CheckResult ToPrimitiveValue(ASStringManager &sm) {
        Value v;
        if (!Convert2PrimitiveValueUnsafe(sm, v, hintNone))
            return false;
        Swap(v);
        return true;
    }
    CheckResult ToPrimitiveValueHintNumber();
    bool Convert2Boolean() const;
    void ToBooleanValue() { SetBool(Convert2Boolean()); }
    CheckResult Convert2NumberInline(double &result) const {
        const KindType kind = GetKind();
        switch (kind) {
        case kUndefined:
            result = NumberUtil::NaN();
            break;
        case kBoolean:
            result = AsBool() ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            result = AsInt();
            break;
        case kUInt:
            result = AsUInt();
            break;
        case kNumber:
            result = AsNumber();
            break;
        default:
            return Convert2NumberInternal(result, kind);
        }
        return true;
    }
    CheckResult Convert2Number(double &) const;
    CheckResult ToNumberValueInline() {
        CheckResult result(true);
        double v;
        const KindType kind = GetKind();
        switch (kind) {
        case kUndefined:
            v = NumberUtil::NaN();
            break;
        case kBoolean:
            v = AsBool() ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            v = AsInt();
            break;
        case kUInt:
            v = AsUInt();
            break;
        case kNumber:
            v = AsNumber();
            break;
        default:
            if (!Convert2NumberInternal(v, kind)) {
                result = false;
                return result;
            }
            break;
        }
        SetNumber(v);
        return result;
    }
    CheckResult ToNumberValue();
    CheckResult Convert2Int32(long &) const;
    CheckResult ToInt32Value();
    CheckResult Convert2UInt32(unsigned long &) const;
    CheckResult ToUInt32Value();
    CheckResult Convert2String(StringBuffer &) const;
    CheckResult Convert2String(ASString &) const;
    CheckResult ToStringValue(StringManager &);
    void Clean() {
        Release();
        SetFlags(kUndefined);
    }
    bool IsNull() const { return (IsObject() || IsString()) && !value.VS._1.VObj; }
    bool IsInt() const { return IsInt(GetKind()); }
    static bool IsInt(const KindType kind) { return kind >= kInt && kind <= kUInt; }
    bool IsIntStrict() const { return IsIntStrict(GetKind()); }
    static bool IsIntStrict(const KindType kind) { return kind == kInt; }
    bool IsBool() const { return IsBool(GetKind()); }
    static bool IsBool(const KindType kind) { return kind == kBoolean; }
    bool IsUInt() const { return IsUInt(GetKind()); }
    static bool IsUInt(const KindType kind) { return kind >= kInt && kind <= kUInt; }
    bool IsUIntStrict() const { return IsUIntStrict(GetKind()); }
    static bool IsUIntStrict(const KindType kind) { return kind == kUInt; }
    bool IsNumber() const { return IsNumber(GetKind()); }
    static bool IsNumber(const KindType kind) { return kind == kNumber; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsString(const KindType kind) { return kind == kString; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsFunction() const { return IsFunction(GetKind()); }
    static bool IsFunction(const KindType kind) { return kind == kFunction; }
    bool IsObjectStrict() const { return IsObjectStrict(GetKind()); }
    static bool IsObjectStrict(const KindType kind) { return kind == kObject; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsClass(const KindType kind) { return kind == kClass; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsObject(const KindType kind) { return kind >= kObject && kind <= kThunkFunction; }
    bool IsThunk() const { return IsThunk(GetKind()); }
    static bool IsThunk(const KindType kind) { return kind == kThunk; }
    bool HasThunk() const { return HasThunk(GetKind()); }
    static bool HasThunk(const KindType kind) { return kind == kThunk || kind == kThunkClosure; }
    bool IsThunkFunction() const { return IsThunkFunction(GetKind()); }
    static bool IsThunkFunction(const KindType kind) { return kind == kThunkFunction; }
    bool IsNamespace() const { return IsNamespace(GetKind()); }
    static bool IsNamespace(const KindType kind) { return kind == kNamespace; }
    bool IsThunkClosure() const { return IsThunkClosure(GetKind()); }
    static bool IsThunkClosure(const KindType kind) { return kind == kThunkClosure; }
    bool IsMethodInd() const { return IsMethodInd(GetKind()); }
    static bool IsMethodInd(const KindType kind) { return kind == kMethodInd; }
    bool IsVTableInd() const { return IsVTableInd(GetKind()); }
    static bool IsVTableInd(const KindType kind) { return kind == kVTableInd; }
    bool IsVTableIndClosure() const { return IsVTableIndClosure(GetKind()); }
    static bool IsVTableIndClosure(const KindType kind) { return kind == kVTableIndClosure; }
    bool IsClosure() const { return IsClosure(GetKind()); }
    static bool IsClosure(const KindType kind) { return kind > kThunkFunction; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsCallable(const KindType kind) { return kind > kNamespace || (kind > kNumber && kind < kInstanceTraits); }
    bool IsNumeric() const { return IsNumeric(GetKind()); }
    static bool IsNumeric(const KindType kind) { return kind >= kInt && kind <= kNumber; }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }
    static bool IsPrimitive(const KindType kind) { return kind < kThunk || kind == kString; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsGarbageCollectable() const { return GetKind() > kString; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    static bool IsTraits(const KindType kind) { return kind >= kInstanceTraits && kind <= kClassTraits; }
    bool IsClassTraits() const { return IsClassTraits(GetKind()); }
    static bool IsClassTraits(const KindType kind) { return kind == kClassTraits; }
    bool IsInstanceTraits() const { return IsInstanceTraits(GetKind()); }
    static bool IsInstanceTraits(const KindType kind) { return kind == kInstanceTraits; }
    bool IsNaN() const { return NumberUtil::IsNaN(value.VNumber); }
    bool IsPOSITIVE_INFINITY() const { return NumberUtil::IsPOSITIVE_INFINITY(value.VNumber); }
    bool IsNEGATIVE_INFINITY() const { return NumberUtil::IsNEGATIVE_INFINITY(value.VNumber); }
    bool IsNaNOrInfinity() const { return NumberUtil::IsNaNOrInfinity(value.VNumber); }
    bool IsPOSITIVE_ZERO() const { return NumberUtil::IsPOSITIVE_ZERO(value.VNumber); }
    bool IsNEGATIVE_ZERO() const { return NumberUtil::IsNEGATIVE_ZERO(value.VNumber); }
    bool IsNaN_OR_NP_ZERO() const { return IsNaN() || IsPOSITIVE_ZERO() || IsNEGATIVE_ZERO(); }
    bool operator==(const Value &other) const { return StrictEqual(*this, other); }
    bool operator!=(const Value &other) const { return !StrictEqual(*this, other); }
    Value operator()(VM &) const;
    SPtr<Class> constructor(VM &) const;
private:
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefMethodClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    GASRefCountBase *GetWeakBase() const;
    static unsigned long GetFlags(KindType kind) { return kind; }
    void SetFlags(unsigned long v) { Flags = v; }
    void SetKind(KindType kind) {
        Flags = (Flags & ~kindMask) | kind;
    }
    CheckResult Convert2NumberInternal(double &, Value::KindType) const;
    unsigned long Flags;
    Value::Extra Bonus;
    Value::VU value;
};

class VObject : public Value {
public:
    VObject(Object *v1, long v2, bool v3) : Value(v1, v2, v3) { }
    VObject(Object *v1, const ThunkInfo &v2) : Value(v1, v2) { }
    VObject(Instances::fl::Namespace *v) : Value(v) { }
    VObject(Instances::ThunkFunction *v) : Value(v) { }
    VObject(Instances::Function *v) : Value(v) { }
    VObject(Class *v) : Value(v) { }
    VObject(Object *v) : Value(v) { }
    VObject(ASStringNode *v) : Value(v) { }
    VObject(const ASString &v) : Value(v) { }
    VObject(const ThunkInfo &v) : Value(v) { }
    VObject(double v) : Value(v) { }
    VObject(unsigned long v) : Value(v) { }
    VObject(UPInt v) : Value(v) { }
    VObject(long v) : Value(v) { }
    VObject(bool v) : Value(v) { }
    VObject(long v1, const Traits &v2, Value::KindType v3) : Value(v1, v2, v3) { }
    VObject(Abc::MiInd v1, const Traits &v2) : Value(v1, v2) { }
    VObject() { }
    VObject(const VObject &v1, StrongRefType v2) : Value(v1, v2) { }
    VObject(VSBase &v) : Value(v) { }
    VObject(const VObject &v1, Value::NotRefCountedType v2) : Value(v1, v2) { }
    VObject(const VObject &v) : Value(v) { }
};

inline Value::ObjectTag GetObjectTag(UPInt v) {
    return Value::ObjectTag(v & Value::ObjectTagMask);
}

// A pointer to an object or a class, a function, a namespace: which of them is in bits 1 and 2. Bit 0 has the meaning it has in SPtr.
class STPtr {
public:
    typedef GASRefCountBase ObjType;
    typedef STPtr SelfType;
    STPtr(const STPtr &other) : pObject(other.pObject) { AddRef(); }
    STPtr(const Value &v) : pObject(MakeAddr(v)) { AddRef(); }
    STPtr() : pObject(0) { }
    ~STPtr() { Release(); }
    STPtr &operator=(const Value &v) { return SetValue(v); }
    STPtr &operator=(const STPtr &other) { return Set(other); }
    STPtr &SetValue(const Value &);
    STPtr &Set(const STPtr &);
    void GetValue(Value &);
    void GetValueUnsafe(Value &);
    GASRefCountBase *GetPtr() const { return GetRawAddr(); }
    template <int StatType>
    void ForEachChild_GC(RefCountCollector<StatType> *prcc, typename RefCountBaseGC<StatType>::GcOp op) const {
        if (pObject) {
            const Value::ObjectTag tag = GetObjectTag(UPInt(pObject));
            const RefCountBaseGC<StatType> *ptr = GetAddrNoTag();
            op(prcc, &ptr);
            pObject = reinterpret_cast<GASRefCountBase *>(SPInt(ptr) | tag);
        }
    }

    operator GASRefCountBase *() const { return GetRawAddr(); }
private:
    GASRefCountBase *GetAddrNoTag() const {
        return reinterpret_cast<GASRefCountBase *>(UPInt(pObject) & ~UPInt(Value::ObjectTagMask));
    }
    GASRefCountBase *GetRawAddr() const {
        return reinterpret_cast<GASRefCountBase *>(UPInt(pObject) & ~UPInt(Value::ObjectTagMask | 1));
    }
    static GASRefCountBase *MakeAddr(const Value &);
    void AddRef() const;
    void Release() const;
    mutable GASRefCountBase *pObject;
};

enum Boolean3 {
    undefined3,
    true3,
    false3,
};

inline double MakeValueNumber(double v) {
    return v;
}

inline bool IsNamespaceObject(const Value &v) {
    return v.IsNamespace();
}

bool IsQNameObject(const Value &v);
bool IsXMLObject(const Value &v);
bool IsXMLObject(Object *obj);
bool IsXMLListObject(const Value &v);
bool IsXMLListObject(Object *obj);

// Writes a number as ECMAScript does. Returns the length of the text.
UPInt SF_ECMA_dtostr(char *buffer, int size, double value);

CheckResult AbstractLessThan(Boolean3 &result, const Value &l, const Value &r);
CheckResult AbstractEqual(bool &result, const Value &l, const Value &r);

inline CheckResult LessThan(bool &result, const Value &l, const Value &r) {
    Boolean3 tmp = undefined3;
    const CheckResult ok = AbstractLessThan(tmp, l, r);
    result = tmp == true3;
    return ok;
}

inline CheckResult GreaterThan(bool &result, const Value &l, const Value &r) {
    Boolean3 tmp = undefined3;
    const CheckResult ok = AbstractLessThan(tmp, r, l);
    result = tmp == true3;
    return ok;
}

inline CheckResult LessThanOrEqual(bool &result, const Value &l, const Value &r) {
    Boolean3 tmp = undefined3;
    const CheckResult ok = AbstractLessThan(tmp, r, l);
    result = tmp == false3;
    return ok;
}

inline CheckResult GreaterThanOrEqual(bool &result, const Value &l, const Value &r) {
    Boolean3 tmp = undefined3;
    const CheckResult ok = AbstractLessThan(tmp, l, r);
    result = tmp == false3;
    return ok;
}

inline Value::TraceNullType CanBeNull(const Value &l, const Value &r) {
    return l.GetTraceNullType() == r.GetTraceNullType() ? l.GetTraceNullType() : Value::NullOrNot;
}

void ForEachChild_GC_Internal(RefCountCollector<328> *prcc, const Value &v, RefCountBaseGC<328>::GcOp op);

inline void ForEachChild_GC(RefCountCollector<328> *prcc, const Value &v, RefCountBaseGC<328>::GcOp op) {
    if (v.IsGarbageCollectable() && !v.IsWeakRef())
        ForEachChild_GC_Internal(prcc, v, op);
}

template <class T>
struct BoxArgV1 {
    const Value V;

    BoxArgV1(T v, StringManager &) : V(v) { }
    BoxArgV1<T> &operator=(const BoxArgV1<T> &);
};

}  // namespace AS3

template <>
inline void ASString::operator=(const AS3::Value &v) {
    if (v.IsNull())
        SetNull();
    else
        v.Convert2String(*this).DoNotCheck();
}

}  // namespace GFx

namespace Alg {

template <>
inline void Swap(GFx::AS3::Value &a, GFx::AS3::Value &b) {
    a.Swap(b);
}

}  // namespace Alg

}  // namespace Scaleform
