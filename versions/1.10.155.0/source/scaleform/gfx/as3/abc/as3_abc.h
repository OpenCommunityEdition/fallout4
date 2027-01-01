#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_constpool.h"
#include "scaleform/gfx/as3/as3_index.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class StringDataPtr; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayLH_POD; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ClassInfo; class ClassTable; class Code; class ConstPool; class File; class HasCode; class HasTraits; class Instance; class MbiInd; class MetadataInfo; class MetadataTable; class MethodBodyInfo; class MethodBodyTable; class MethodInfo; class MethodTable; class MiInd; class Multiname; class NamespaceInfo; class NamespaceSetInfo; class Reader; class ScriptInfo; class ScriptTable; class StaticInfo; class TraitInfo; class TraitTable; class ValueDetail; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Abc {

// The numbers of an ABC file: TNumber is the unit of the code, unsigned char in the file and UPInt once the VM has unpacked it.
template <typename TNumber> int Read8(const TNumber *code, UPInt &cp);
template <typename TNumber> int Read16(const TNumber *code, UPInt &cp);
template <typename TNumber> int ReadS24(const TNumber *code, UPInt &cp);
template <typename TNumber> int ReadU30(const TNumber *code, UPInt &cp);
template <typename TNumber> double ReadDouble(const TNumber *code, UPInt &cp);

template <typename TNumber>
inline int Read8(const TNumber *&code) {
    return static_cast<int>(*code++);
}

template <typename TNumber> int Read16(const TNumber *&code);

template <typename TNumber>
inline int ReadS24(const TNumber *&code) {
    return static_cast<int>(*code++);
}

template <typename TNumber>
inline int ReadU30(const TNumber *&code) {
    return static_cast<int>(*code++);
}

template <typename TNumber>
inline unsigned long ReadU32(const TNumber *&code) {
    return ReadU30(code);
}

template <typename TNumber>
inline long ReadS32(const TNumber *&code) {
    return ReadU30(code);
}

template <typename TNumber>
inline UPInt ReadUPInt(const TNumber *&code) {
    return *code++;
}

template <typename TNumber> double ReadDouble(const TNumber *&code);

template <>
inline int Read8(const unsigned char *code, UPInt &cp) {
    return code[cp++];
}

template <>
inline int Read8(const unsigned char *&code) {
    return *code++;
}

template <> int Read16(const unsigned char *code, UPInt &cp);
template <> int ReadS24(const unsigned char *code, UPInt &cp);
template <> int ReadU30(const unsigned char *code, UPInt &cp);
template <> double ReadDouble(const unsigned char *code, UPInt &cp);
template <> int Read16(const unsigned char *&code);
template <> int ReadS24(const unsigned char *&code);
template <> int ReadU30(const unsigned char *&code);
template <> double ReadDouble(const unsigned char *&code);

class MethodInfo;
class ValueDetail;

inline bool Read8(const unsigned char *&code, unsigned char &v) {
    v = static_cast<unsigned char>(Read8(code));
    return true;
}

inline bool Read(const unsigned char *&code, unsigned long &v) {
    v = ReadU30(code);
    return true;
}

inline bool Read(const unsigned char *&code, long &v) {
    v = ReadU30(code);
    return true;
}

bool Read(const unsigned char *&code, ValueDetail &v);
bool Read(const unsigned char *&code, MethodInfo &v);

enum ValueKind {
    CONSTANT_Undefined,
    CONSTANT_Utf8,
    CONSTANT_Int = 3,
    CONSTANT_UInt,
    CONSTANT_Double = 6,
    CONSTANT_Namespace = 8,
    CONSTANT_True = 11,
    CONSTANT_False = 10,
    CONSTANT_Null = 12,
    CONSTANT_PackageNamespace = 22,
    CONSTANT_PackageInternalNs,
    CONSTANT_ProtectedNamespace,
    CONSTANT_ExplicitNamespace,
    CONSTANT_StaticProtectedNs,
    CONSTANT_PrivateNs = 5,
};

class ValueDetail {
public:
    ValueDetail(long v, Scaleform::GFx::AS3::Abc::ValueKind k) : Kind(static_cast<unsigned char>(k)), ValueIndex(v) { }
    ValueDetail() : Kind(0), ValueIndex(-1) {}
    long GetIndex() const { return ValueIndex; }
    Scaleform::GFx::AS3::Abc::ValueKind GetKind() const { return static_cast<Scaleform::GFx::AS3::Abc::ValueKind>(Kind); }
private:
    unsigned char Kind;  // 0x0
    long ValueIndex;  // 0x4
};

struct ConstValue {
    unsigned short GetIndex() const { return ValueIndex; }
    Scaleform::GFx::AS3::Abc::ValueKind GetKind() const { return static_cast<Scaleform::GFx::AS3::Abc::ValueKind>(Kind); }
    unsigned short Kind;  // 0x0
    unsigned short ValueIndex;  // 0x2
};

class MethodInfo : public Scaleform::NewOverrideBase<338> {
public:
    enum Flag {
        fNEED_ARGUMENTS = 1,
        fNEED_ACTIVATION,
        fNEED_REST = 4,
        fHAS_OPTIONAL = 8,
        fSET_DXNS = 64,
        fHAS_PARAM_NAMES = 128,
    };
    MethodInfo() : RetTypeInd(-1), MethodBodyInfoInd(-1) {}
    bool NeedArguments() const { return Flags & 1; }
    static bool NeedArguments(unsigned char ch) { return ch & 1; }
    bool NeedActivation() const;
    static bool NeedActivation(unsigned char);
    bool NeedRest() const { return (Flags >> 2) & 1; }
    static bool NeedRest(unsigned char ch) { return (ch >> 2) & 1; }
    bool HasOptionalParams() const { return (Flags >> 3) & 1; }
    static bool HasOptionalParams(unsigned char ch) { return (ch >> 3) & 1; }
    bool NeedToSetDXNS() const { return (Flags >> 6) & 1; }
    static bool NeedToSetDXNS(unsigned char ch) { return (ch >> 6) & 1; }
    bool HasParamNames() const { return Flags >> 7 != 0; }
    static bool HasParamNames(unsigned char flags) { return (flags & fHAS_PARAM_NAMES) != 0; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetReturnType(const Scaleform::GFx::AS3::Abc::ConstPool & cp) const {
        return cp.GetMultiname(RetTypeInd);
    }

    Scaleform::StringDataPtr GetParamName(const Scaleform::GFx::AS3::Abc::ConstPool &, unsigned __int64) const;
    unsigned __int64 GetOptionalParamCount() const { return OptionalParams.GetSize(); }
    const Scaleform::GFx::AS3::Abc::ValueDetail & GetOptionalParam(unsigned __int64 ind) const { return OptionalParams[ind]; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetParamType(const Scaleform::GFx::AS3::Abc::ConstPool & cp, unsigned __int64 ind) const {
        return cp.GetMultiname(ParamTypes[ind]);
    }

    unsigned __int64 GetParamCount() const { return ParamTypes.GetSize(); }
    Scaleform::GFx::AS3::Abc::MbiInd GetMethodBodyInfoInd() const { return Scaleform::GFx::AS3::Abc::MbiInd(MethodBodyInfoInd); }
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & GetMethodBodyInfo(const Scaleform::GFx::AS3::Abc::MethodBodyTable &) const;
private:
    void SetMethodBodyInfoInd(Scaleform::GFx::AS3::Abc::MbiInd methodBodyInfoInd) { MethodBodyInfoInd = methodBodyInfoInd.Get(); }
public:
    unsigned char Flags;  // 0x0
    long RetTypeInd;  // 0x4
    long MethodBodyInfoInd;  // 0x8
    Scaleform::ArrayLH_POD<unsigned int, 338, Scaleform::ArrayDefaultPolicy> ParamTypes;  // 0x10
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338, Scaleform::ArrayDefaultPolicy> OptionalParams;  // 0x28
    Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> ParamNames;  // 0x40
};

class MethodTable : public Scaleform::NewOverrideBase<338> {
public:
    ~MethodTable() {
        for (UPInt i = 0; i < Info.GetSize(); ++i)
            delete Info[i];
    }

    unsigned __int64 GetSize() const;
    const Scaleform::GFx::AS3::Abc::MethodInfo & Get(Scaleform::GFx::AS3::Abc::MiInd ind) const { return *Info[ind.Get()]; }
    void Clear() { Info.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *, 338, Scaleform::ArrayDefaultPolicy> Info;  // 0x0
};

class MetadataInfo : public Scaleform::NewOverrideBase<338> {
public:
    class Item {
    public:
        Item() : KeyInd(0), ValueInd(0) {}
        long GetKeyInd() const { return KeyInd; }
        long GetValueInd() const { return ValueInd; }
    private:
        long KeyInd;  // 0x0
        long ValueInd;  // 0x4
    };
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338, Scaleform::ArrayDefaultPolicy> ItemsT;
    Scaleform::StringDataPtr GetName() const { return Scaleform::StringDataPtr(Name.ToCStr(), Name.GetSize()); }
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338, Scaleform::ArrayDefaultPolicy> & GetItems() const {
        return Items;
    }
private:
    Scaleform::StringDataPtr Name;  // 0x0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338, Scaleform::ArrayDefaultPolicy> Items;  // 0x10
};

class MetadataTable : public Scaleform::NewOverrideBase<338> {
public:
    ~MetadataTable() {
        for (UPInt i = 0; i < Info.GetSize(); ++i)
            delete Info[i];
    }

    unsigned __int64 GetSize() const;
    const Scaleform::GFx::AS3::Abc::MetadataInfo & Get(unsigned __int64 ind) const { return *Info[ind]; }
    void Clear() { Info.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *, 338, Scaleform::ArrayDefaultPolicy> Info;  // 0x0
};

class TraitInfo : public Scaleform::NewOverrideBase<338> {
public:
    enum Type {
        tSlot,
        tMethod,
        tGetter,
        tSetter,
        tClass,
        tFunction,
        tConst,
    };
    enum Kind {
        kFinal = 1,
        kOverride,
        kMetadata = 4,
    };
    class MetaInfo : public Scaleform::NewOverrideBase<338> {
    public:
        MetaInfo() {}
        unsigned __int64 GetSize() const { return info.GetSize(); }
        const Scaleform::GFx::AS3::Abc::MetadataInfo & Get(const Scaleform::GFx::AS3::Abc::MetadataTable &, Scaleform::GFx::AS3::AbsoluteIndex) const;
    private:
        Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> info;  // 0x0
    };
    TraitInfo() : name_ind(-1), SlotId(-1), Ind(-1) {}
    Scaleform::GFx::AS3::Abc::TraitInfo::Type GetType() const { return Scaleform::GFx::AS3::Abc::TraitInfo::Type(kind & 0xF); }
    bool IsData() const {
        switch (GetType()) {
        case tSlot:
        case tClass:
        case tFunction:
        case tConst:
            return true;
        default:
            return false;
        }
    }

    bool IsCode() const;
    bool IsSlotOrConst() const { const Type type = GetType();
        return type == tSlot || type == tConst; }
    bool HasMethodInd() const {
        int iValue = kind & 0xF;
        return iValue >= 1 && iValue <= 3;
    }
    bool HasSlotID() const {
        switch (GetType()) {
        case tSlot:
        case tClass:
        case tFunction:
        case tConst:
            return true;
        default:
            return false;
        }
    }

    long GetSlotID() const { return SlotId; }
    Scaleform::GFx::AS3::Abc::MiInd GetMethodInd() const { return Scaleform::GFx::AS3::Abc::MiInd(Ind); }
    const Scaleform::GFx::AS3::Abc::Multiname & GetTypeName(const Scaleform::GFx::AS3::Abc::File &) const;
    bool HasDefaultValue() const { return default_value.GetIndex() > 0; }
    const Scaleform::GFx::AS3::Abc::ValueDetail & GetDefaultValue() const { return default_value; }
private:
    static bool HasMetaData(unsigned char ch) { return (ch >> 2) & 1; }
public:
    bool HasMetaData() const { return (kind >> 6) & 1; }
    const Scaleform::GFx::AS3::Abc::TraitInfo::MetaInfo & GetMetaInfo() const { return meta_info; }
    unsigned char GetKind() const { return kind >> 4; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetName(const Scaleform::GFx::AS3::Abc::ConstPool & cp) const {
        return cp.GetMultiname(name_ind);
    }

private:
    static bool IsFinal(unsigned char);
    static bool IsOverride(unsigned char);
    unsigned char kind;  // 0x0
    long name_ind;  // 0x4
    long SlotId;  // 0x8
    long Ind;  // 0xc
    Scaleform::GFx::AS3::Abc::ValueDetail default_value;  // 0x10
    Scaleform::GFx::AS3::Abc::TraitInfo::MetaInfo meta_info;  // 0x18
};

class TraitTable : public Scaleform::NewOverrideBase<338> {
public:
    ~TraitTable() {
        for (UPInt i = 0; i < TraitInfos.GetSize(); ++i)
            delete TraitInfos[i];
    }

    unsigned __int64 GetSize() const;
    const Scaleform::GFx::AS3::Abc::TraitInfo & Get(unsigned __int64 ind) const { return *TraitInfos[ind]; }
    void Clear() { TraitInfos.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *, 338, Scaleform::ArrayDefaultPolicy> TraitInfos;  // 0x0
};

class HasTraits : public Scaleform::NewOverrideBase<338> {
public:
    typedef Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> ObjectTraits;
    HasTraits(const Scaleform::GFx::AS3::Abc::HasTraits &);
    HasTraits() {}
    unsigned __int64 GetTraitsCount() const { return obj_traits.GetSize(); }
    const Scaleform::GFx::AS3::Abc::TraitInfo & GetTraitInfo(const Scaleform::GFx::AS3::Abc::TraitTable & tt, Scaleform::GFx::AS3::AbsoluteIndex ind) const {
        return tt.Get(obj_traits[ind.Get()]);
    }

    int GetObjectTraitsInd(Scaleform::GFx::AS3::AbsoluteIndex) const;
private:
    Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> & GetObjectTraits() { return obj_traits; }
    Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> obj_traits;  // 0x0
};

class HasCode : public Scaleform::GFx::AS3::Abc::HasTraits {
public:
    HasCode() : method_info_ind(-1) {}
    Scaleform::GFx::AS3::Abc::MiInd GetMethodInfoInd() const { return Scaleform::GFx::AS3::Abc::MiInd(method_info_ind); }
    const Scaleform::GFx::AS3::Abc::MethodInfo & GetMethodInfo(const Scaleform::GFx::AS3::Abc::MethodTable & mt) const {
        return mt.Get(MiInd(method_info_ind));
    }

private:
    long method_info_ind;  // 0x18
};

class Instance : public Scaleform::GFx::AS3::Abc::HasCode {
public:
    enum Flag {
        fSealed = 1,
        fFinal,
        fInterface = 4,
        fProtectedNs = 8,
    };
    class Interfaces : public Scaleform::NewOverrideBase<338> {
    public:
        unsigned __int64 GetSize() const { return info.GetSize(); }
        const Scaleform::GFx::AS3::Abc::Multiname & GetName(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::GFx::AS3::AbsoluteIndex) const;
    private:
        Scaleform::ArrayLH_POD<int, 338, Scaleform::ArrayDefaultPolicy> info;  // 0x0
    };
    Instance() : name_ind(-1), super_name_ind(-1), protected_namespace_ind(-1) {}
    bool HasSuperClass() const { return super_name_ind != 0; }
    long GetNameInd() const { return name_ind; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetName(const Scaleform::GFx::AS3::Abc::ConstPool & cp) const {
        return cp.GetMultiname(name_ind);
    }

    const Scaleform::GFx::AS3::Abc::Multiname & GetSuperClassName(const Scaleform::GFx::AS3::Abc::ConstPool & cp) const {
        return cp.GetMultiname(super_name_ind);
    }

    const Scaleform::GFx::AS3::Abc::NamespaceInfo & GetProtectedNamespace(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    const Scaleform::GFx::AS3::Abc::Instance::Interfaces & GetInterfaces() const { return implemented_interfaces; }
    bool IsSealed() const { return flags & 1; }
    bool IsFinal() const { return (flags >> 1) & 1; }
    bool IsInterface() const { return (flags >> 2) & 1; }
    bool HasProtectedNamespace() const { return (flags >> 3) & 1; }
private:
    unsigned char flags;  // 0x20
    long name_ind;  // 0x24
    long super_name_ind;  // 0x28
    long protected_namespace_ind;  // 0x2c
    Scaleform::GFx::AS3::Abc::Instance::Interfaces implemented_interfaces;  // 0x30
};

class StaticInfo : public Scaleform::GFx::AS3::Abc::HasCode {
};

class ClassInfo : public Scaleform::NewOverrideBase<338> {
public:
    bool HasSuperClass() const { return inst_info.HasSuperClass(); }
    long GetNameInd() const { return inst_info.GetNameInd(); }
    const Scaleform::GFx::AS3::Abc::Multiname & GetName(const Scaleform::GFx::AS3::Abc::ConstPool & cp) const {
        return inst_info.GetName(cp);
    }

    const Scaleform::GFx::AS3::Abc::Multiname & GetSuperClassName(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
private:
    Scaleform::GFx::AS3::Abc::Instance & GetInstanceInfo() { return inst_info; }
public:
    const Scaleform::GFx::AS3::Abc::Instance & GetInstanceInfo() const { return inst_info; }
private:
    Scaleform::GFx::AS3::Abc::StaticInfo & GetStaticInfo() { return stat_info; }
public:
    const Scaleform::GFx::AS3::Abc::StaticInfo & GetStaticInfo() const { return stat_info; }
private:
    Scaleform::GFx::AS3::Abc::Instance inst_info;  // 0x0
    Scaleform::GFx::AS3::Abc::StaticInfo stat_info;  // 0x48
};

class ClassTable : public Scaleform::NewOverrideBase<338> {
public:
    ~ClassTable() {
        for (UPInt i = 0; i < Info.GetSize(); ++i)
            delete Info[i];
    }

    unsigned __int64 GetSize() const { return Info.GetSize(); }
    const Scaleform::GFx::AS3::Abc::ClassInfo & Get(unsigned __int64 ind) const { return *Info[ind]; }
    void Clear() { Info.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *, 338, Scaleform::ArrayDefaultPolicy> Info;  // 0x0
};

class ScriptInfo : public Scaleform::GFx::AS3::Abc::HasCode {
};

class ScriptTable : public Scaleform::NewOverrideBase<338> {
public:
    ~ScriptTable() {
        for (UPInt i = 0; i < Info.GetSize(); ++i)
            delete Info[i];
    }

    unsigned __int64 GetSize() const { return Info.GetSize(); }
    const Scaleform::GFx::AS3::Abc::ScriptInfo & Get(unsigned __int64 ind) const { return *Info[ind]; }
    void Clear() { Info.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *, 338, Scaleform::ArrayDefaultPolicy> Info;  // 0x0
};

class Code : public Scaleform::NewOverrideBase<338> {
public:
    enum OpCode {
        op_nop = 2,
        op_throw,
        op_getsuper,
        op_setsuper,
        op_dxns,
        op_dxnslate,
        op_kill,
        op_label,
        op_inclocal_ti,
        op_declocal_ti,
        op_ifnlt,
        op_ifnle,
        op_ifngt,
        op_ifnge,
        op_jump,
        op_iftrue,
        op_iffalse,
        op_ifeq,
        op_ifne,
        op_iflt,
        op_ifle,
        op_ifgt,
        op_ifge,
        op_ifstricteq,
        op_ifstrictne,
        op_lookupswitch,
        op_pushwith,
        op_popscope,
        op_nextname,
        op_hasnext,
        op_pushnull,
        op_pushundefined,
        op_not_tb,
        op_nextvalue,
        op_pushbyte,
        op_pushshort,
        op_pushtrue,
        op_pushfalse,
        op_pushnan,
        op_pop,
        op_dup,
        op_swap,
        op_pushstring,
        op_pushint,
        op_pushuint,
        op_pushdouble,
        op_pushscope,
        op_pushnamespace,
        op_hasnext2,
        op_iftrue_tb,
        op_iffalse_tb,
        op_increment_tu,
        op_decrement_tu,
        op_inclocal_tu,
        op_declocal_tu,
        op_lf64,
        op_si8,
        op_si16,
        op_si32,
        op_sf32,
        op_sf64,
        op_negate_ti,
        op_newfunction,
        op_call,
        op_construct,
        op_callmethod,
        op_callstatic,
        op_callsuper,
        op_callproperty,
        op_returnvoid,
        op_returnvalue,
        op_constructsuper,
        op_constructprop,
        op_callproplex = 76,
        op_callsupervoid = 78,
        op_callpropvoid,
        op_sxi1,
        op_sxi8,
        op_sxi16,
        op_applytype,
        op_negate_td,
        op_newobject,
        op_newarray,
        op_newactivation,
        op_newclass,
        op_getdescendants,
        op_newcatch,
        op_findpropstrict = 93,
        op_findproperty,
        op_getlex = 96,
        op_setproperty,
        op_getlocal,
        op_setlocal,
        op_getglobalscope,
        op_getscopeobject,
        op_getproperty,
        op_getouterscope,
        op_initproperty,
        op_dup_nrc,
        op_deleteproperty,
        op_pop_nrc,
        op_getslot,
        op_setslot,
        op_getglobalslot,
        op_setglobalslot,
        op_convert_s,
        op_esc_xelem,
        op_esc_xattr,
        op_convert_i,
        op_convert_u,
        op_convert_d,
        op_convert_b,
        op_convert_o,
        op_checkfilter,
        op_add_ti,
        op_subtract_ti,
        op_multiply_ti,
        op_add_td,
        op_subtract_td,
        op_multiply_td,
        op_divide_td,
        op_coerce,
        op_coerce_a = 130,
        op_coerce_s = 133,
        op_astype,
        op_astypelate,
        op_ifnlt_ti = 138,
        op_ifnle_ti,
        op_ifngt_ti,
        op_ifnge_ti,
        op_ifeq_ti,
        op_ifge_ti,
        op_negate,
        op_increment,
        op_inclocal,
        op_decrement,
        op_declocal,
        op_typeof,
        op_not,
        op_bitnot,
        op_increment_ti,
        op_decrement_ti,
        op_add_d = 155,
        op_ifgt_ti,
        op_ifle_ti,
        op_iflt_ti,
        op_ifne_ti,
        op_add,
        op_subtract,
        op_multiply,
        op_divide,
        op_modulo,
        op_lshift,
        op_rshift,
        op_urshift,
        op_bitand,
        op_bitor,
        op_bitxor,
        op_equals,
        op_strictequals,
        op_lessthan,
        op_lessequals,
        op_greaterthan,
        op_greaterequals,
        op_instanceof,
        op_istype,
        op_istypelate,
        op_in,
        op_getabsobject,
        op_getabsslot,
        op_setabsslot,
        op_initabsslot,
        op_callsupermethod,
        op_callgetter,
        op_callsupergetter,
        op_ifgt_td,
        op_ifle_td,
        op_iflt_td,
        op_ifne_td,
        op_increment_i,
        op_decrement_i,
        op_inclocal_i,
        op_declocal_i,
        op_negate_i,
        op_add_i,
        op_subtract_i,
        op_multiply_i,
        op_ifnlt_td,
        op_ifnle_td,
        op_ifngt_td,
        op_ifnge_td,
        op_ifeq_td,
        op_ifge_td,
        op_callobject,
        op_getlocal0 = 208,
        op_getlocal1,
        op_getlocal2,
        op_getlocal3,
        op_setlocal0,
        op_setlocal1,
        op_setlocal2,
        op_setlocal3,
        op_debug = 239,
        op_debugline,
        op_debugfile,
        op_0xF2,
    };
    struct OpCodeInfo {
        signed char operandCount : 4;  // 0x0
        unsigned char canThrow : 1;  // 0x0
        unsigned char pop : 2;  // 0x0
        unsigned char push : 2;  // 0x1
        unsigned char pop_args : 1;  // 0x1
        unsigned char pop_mn : 1;  // 0x1
    };
    virtual ~Code() {}
    Code() {}
    Scaleform::GFx::AS3::Abc::StringView GetCode() const { return code; }
    static const Scaleform::GFx::AS3::Abc::Code::OpCodeInfo & GetOpCodeInfo(const Scaleform::GFx::AS3::Abc::Code::OpCode code) {
        return opcode_info[code];
    }

    void Clear() {}
private:
    static const Scaleform::GFx::AS3::Abc::Code::OpCodeInfo opcode_info[256];
    Scaleform::GFx::AS3::Abc::StringView code;  // 0x8
};

class MethodBodyInfo : public Scaleform::GFx::AS3::Abc::HasTraits {
public:
    class ExceptionInfo {
    public:
        ExceptionInfo(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
        ExceptionInfo();
        unsigned long GetFrom() const { return from; }
        unsigned long GetTo() const { return to; }
        unsigned long GetTargetPos() const { return target; }
        unsigned long GetExceptionTypeInd() const { return exc_type_ind; }
        unsigned long GetVariableNameInd() const { return var_name_ind; }
    private:
        unsigned long from;  // 0x0
        unsigned long to;  // 0x4
        unsigned long target;  // 0x8
        unsigned long exc_type_ind;  // 0xc
        unsigned long var_name_ind;  // 0x10
    };
    class Exception : public Scaleform::NewOverrideBase<338> {
    public:
        unsigned __int64 GetSize() const { return info.GetSize(); }
        const Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo & Get(unsigned __int64 ind) const { return info[ind]; }
        bool FindExceptionInfo(unsigned __int64, unsigned __int64 &) const;
    private:
        Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338, Scaleform::ArrayDefaultPolicy> info;  // 0x0
    };
    MethodBodyInfo();
    ~MethodBodyInfo();
    Scaleform::GFx::AS3::Abc::MiInd GetMethodInfoInd() const { return Scaleform::GFx::AS3::Abc::MiInd(method_info_ind); }
    const Scaleform::GFx::AS3::Abc::MethodInfo & GetMethodInfo(const Scaleform::GFx::AS3::Abc::MethodTable & mt) const {
        return mt.Get(MiInd(method_info_ind));
    }

    const Scaleform::GFx::AS3::Abc::Code & GetCode() const { return code; }
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception & GetException() const;
    long GetMaxStackSize() const { return max_stack; }
    long GetMaxLocalRegisterIndex() const { return local_reg_count; }
    long GetMinScopeDepth() const;
    long GetMaxScopeDepth() const;
private:
    void ClearCode() {}
    long method_info_ind;  // 0x18
    long max_stack;  // 0x1c
    long local_reg_count;  // 0x20
    long init_scope_depth;  // 0x24
    long max_scope_depth;  // 0x28
    Scaleform::GFx::AS3::Abc::Code code;  // 0x30
    Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception exception;  // 0x40
};

class MethodBodyTable : public Scaleform::NewOverrideBase<338> {
public:
    ~MethodBodyTable();
    unsigned __int64 GetSize() const { return Info.GetSize(); }
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & Get(Scaleform::GFx::AS3::Abc::MbiInd ind) const { return *Info[ind.Get()]; }
    void Clear() { Info.Clear(); }
private:
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *, 338, Scaleform::ArrayDefaultPolicy> Info;  // 0x0
};

class File : public Scaleform::NewOverrideBase<338>, public Scaleform::RefCountImpl {
    File(const Scaleform::GFx::AS3::Abc::File &);
public:
    File() : DataSize(0) { }
    virtual ~File();
    unsigned long GetDataSize() const;
    void SetDataSize(unsigned long dataSize) { DataSize = dataSize; }
    unsigned short GetMinorVersion() const;
    unsigned short GetMajorVersion() const;
    const Scaleform::GFx::AS3::Abc::ConstPool & GetConstPool() const { return Const_Pool; }
    const Scaleform::GFx::AS3::Abc::MethodTable & GetMethods() const { return Methods; }
    const Scaleform::GFx::AS3::Abc::MetadataTable & GetMetadata() const { return Metadata; }
    const Scaleform::GFx::AS3::Abc::TraitTable & GetTraits() const { return Traits; }
    const Scaleform::GFx::AS3::Abc::ClassTable & GetClasses() const { return AS3_Classes; }
    const Scaleform::GFx::AS3::Abc::ScriptTable & GetScripts() const { return Scripts; }
    const Scaleform::GFx::AS3::Abc::MethodBodyTable & GetMethodBodyTable() const { return MethodBodies; }
    void Clear();
    const Scaleform::String & GetSource() const { return Source; }
    const Scaleform::String & GetName() const { return Source; }
    void SetSource(const Scaleform::String & str) { Source = str; }
private:
    Scaleform::GFx::AS3::Abc::File & operator=(const Scaleform::GFx::AS3::Abc::File &);
    unsigned long DataSize;  // 0x10
    Scaleform::String Source;  // 0x18
    unsigned short MinorVersion;  // 0x20
    unsigned short MajorVersion;  // 0x22
    Scaleform::GFx::AS3::Abc::ConstPool Const_Pool;  // 0x28
    Scaleform::GFx::AS3::Abc::MethodTable Methods;  // 0xe0
    Scaleform::GFx::AS3::Abc::MetadataTable Metadata;  // 0xf8
    Scaleform::GFx::AS3::Abc::TraitTable Traits;  // 0x110
    Scaleform::GFx::AS3::Abc::ClassTable AS3_Classes;  // 0x128
    Scaleform::GFx::AS3::Abc::ScriptTable Scripts;  // 0x140
    Scaleform::GFx::AS3::Abc::MethodBodyTable MethodBodies;  // 0x158
};

class Reader : public Scaleform::NewOverrideBase<338> {
public:
    Reader(const unsigned char * cp, unsigned __int64 size) : Size(size), CP(cp) { }
    void SetCP(unsigned char *);
    bool Read8(char &);
    bool Read8(unsigned char & v) { return Abc::Read8(CP, v); }
    bool Read16(short &);

    bool Read16(unsigned short & v) {
        v = static_cast<unsigned short>(Abc::Read16(CP));
        return true;
    }

    bool Read(Scaleform::GFx::AS3::Abc::File &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::MethodTable &, Scaleform::GFx::AS3::Abc::MethodBodyTable &);
    bool Read(Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception &);
    bool Read(Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::MethodBodyInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::Code &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::ScriptTable &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::ScriptInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::ClassTable &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::StaticInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::Instance::Interfaces &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::Instance &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::HasCode &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::GFx::AS3::Abc::HasTraits &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitTable &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitInfo::MetaInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::TraitInfo &);
    bool Read(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::GFx::AS3::Abc::MetadataTable &);
    bool Read(Scaleform::GFx::AS3::Abc::MetadataInfo::Item &);
    bool Read(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::GFx::AS3::Abc::MetadataInfo &);
    bool Read(Scaleform::GFx::AS3::Abc::MethodTable &);
    bool Read(Scaleform::GFx::AS3::Abc::MethodInfo & v) { return Abc::Read(CP, v); }
    bool Read(Scaleform::GFx::AS3::Abc::ValueDetail &);
    bool Read(Scaleform::GFx::AS3::Abc::ConstPool &);
    bool Read(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::GFx::AS3::Abc::Multiname &);
    bool Read(Scaleform::GFx::AS3::Abc::NamespaceSetInfo &);
    bool Read(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::GFx::AS3::Abc::NamespaceInfo &);
    bool Read(const Scaleform::GFx::AS3::Abc::ConstPool &, Scaleform::StringDataPtr &, const Scaleform::StringDataPtr &);
    bool Read(char &);
    bool Read(unsigned char &);
    bool Read(short &);
    bool Read(unsigned short &);
    bool Read(long & v) { return Abc::Read(CP, v); }
    bool Read(unsigned long & v) { return Abc::Read(CP, v); }
    bool ReadTraits(Scaleform::GFx::AS3::Abc::TraitTable &, Scaleform::ArrayLH_POD<long, 338, Scaleform::ArrayDefaultPolicy> &);
private:
    Scaleform::GFx::AS3::Abc::Reader & operator=(const Scaleform::GFx::AS3::Abc::Reader &);
    const unsigned __int64 Size;  // 0x0
    const unsigned char * CP;  // 0x8
};

inline const MethodBodyInfo &MethodInfo::GetMethodBodyInfo(const MethodBodyTable &mbt) const {
    return mbt.Get(GetMethodBodyInfoInd());
}

inline const MetadataInfo &TraitInfo::MetaInfo::Get(const MetadataTable &mt, AbsoluteIndex ind) const {
    return mt.Get(info[ind.Get()]);
}

inline const Multiname &Instance::Interfaces::GetName(const ConstPool &cp, AbsoluteIndex ind) const {
    return cp.GetMultiname(info[ind.Get()]);
}

inline const Multiname &TraitInfo::GetTypeName(const File &file) const {
    if (IsSlotOrConst())
        return file.GetConstPool().GetMultiname(Ind);
    return file.GetClasses().Get(Ind).GetName(file.GetConstPool());
}

}  // namespace Abc

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
