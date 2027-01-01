#pragma once
#include "scaleform/gfx/as3/as3_index.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class StringDataPtr; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ConstPool; class Multiname; class NamespaceInfo; class NamespaceSetInfo; class StringView; }}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Abc {

enum AbcKind {
    AbcKind_unused,
    AbcKind_Utf8,
    AbcKind_Int = 3,
    AbcKind_UInt,
    AbcKind_PrivateNs,
    AbcKind_Double,
    AbcKind_Qname,
    AbcKind_Namespace,
    AbcKind_Multiname,
    AbcKind_False,
    AbcKind_True,
    AbcKind_Null,
    AbcKind_QnameA,
    AbcKind_MultinameA,
    AbcKind_RTQname,
    AbcKind_RTQnameA,
    AbcKind_RTQnameL,
    AbcKind_RTQnameLA,
    AbcKind_NamespaceSet = 21,
    AbcKind_PackageNamespace,
    AbcKind_PackageInternalNs,
    AbcKind_ProtectedNamespace,
    AbcKind_ExplicitNamespace,
    AbcKind_StaticProtectedNs,
    AbcKind_MultinameL,
    AbcKind_MultinameLA,
    AbcKind_TypeName,
};

class NamespaceInfo {
public:
    NamespaceInfo(Scaleform::GFx::AS3::Abc::NamespaceKind kind, const Scaleform::StringDataPtr & nameURI) : Kind(kind), NameURI(nameURI) { }
    NamespaceInfo() : Kind(Scaleform::GFx::AS3::Abc::NS_Undefined) {}
    bool HasKind() const;
    Scaleform::GFx::AS3::Abc::NamespaceKind GetKind() const { return Kind; }
    bool IsUserDefined() const { return (Kind & 0xFFFFFFFB) == 0; }
    bool IsPublic() const { return (Kind & 0xFFFFFFFB) == 0; }
    const Scaleform::StringDataPtr & GetNameURI() const { return NameURI; }
private:
    bool IsValidKind() const;
    Scaleform::GFx::AS3::Abc::NamespaceKind Kind;  // 0x0
    Scaleform::StringDataPtr NameURI;  // 0x8
};

class NamespaceSetInfo {
public:
    const unsigned char * GetData() const { return Data; }
    unsigned __int64 GetSize() const;
private:
    const unsigned char * Data;  // 0x0
};

enum MultinameKindBits {
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime,
    MN_NS_Multi,
    MN_NameLate = 4,
    MN_Attr = 8,
};

enum MultinameKind {
    MN_QName,
    MN_QNameA = 8,
    MN_RTQName = 1,
    MN_RTQNameA = 9,
    MN_RTQNameL = 5,
    MN_RTQNameLA = 13,
    MN_Multiname = 2,
    MN_MultinameA = 10,
    MN_MultinameL = 6,
    MN_MultinameLA = 14,
    MN_Typename = 16,
    MN_Invalid = 32,
};

class Multiname {
public:
    Scaleform::GFx::AS3::Abc::MultinameKind GetKind() const { return Scaleform::GFx::AS3::Abc::MultinameKind(Kind); }
    bool isValidKind() const;
    Scaleform::GFx::AS3::Abc::MultinameKindBits getNamespaceBits() const { return Scaleform::GFx::AS3::Abc::MultinameKindBits(Kind & 3); }
    bool IsNameLate() const { return (Kind & MN_NameLate) != 0; }
    bool IsAttr() const;
    bool IsQName() const { return getNamespaceBits() == MN_NS_Qualified || getNamespaceBits() == MN_NS_Runtime; }
    bool IsRunTime() const { return (Kind & 3) == 1; }
    bool IsCompileTime() const { return getNamespaceBits() != MN_NS_Runtime || IsNameLate(); }
    bool IsMultiname() const { return (Kind & 3) == 2; }
    bool IsTypename() const;
    long GetNameInd() const { return NameIndex; }
    Scaleform::StringDataPtr GetName(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    const Scaleform::GFx::AS3::Abc::NamespaceInfo & GetNamespace(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    long GetNamespaceInd() const { return Ind; }
    const Scaleform::GFx::AS3::Abc::NamespaceSetInfo & GetNamespaceSetInfo(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    long GetNamespaceSetInd() const { return Ind; }
    const Scaleform::GFx::AS3::Abc::Multiname & GetNextMultiname(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    long GetNextMultinameIndex() const { return NextIndex; }
    bool IsAnyType() const { return Kind == Scaleform::GFx::AS3::Abc::MN_QName && NameIndex == 0 && Ind == 0; }
    bool IsAnyNamespace() const { return Ind == 0; }
    static const Scaleform::GFx::AS3::Abc::Multiname & GetAnyType() { return AnyType; }
    bool IsBoolean(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsInt(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsUInt(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsNumber(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsString(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsFixedNumType(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsNumericType(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
    bool IsPrimitiveType(const Scaleform::GFx::AS3::Abc::ConstPool &) const;
private:
    void setKind(Scaleform::GFx::AS3::Abc::MultinameKind kind) { Kind = kind; }
    static const Scaleform::GFx::AS3::Abc::Multiname AnyType;
public:
    long Ind;  // 0x0
    long NextIndex;  // 0x4
    long NameIndex;  // 0x8
    Scaleform::GFx::AS3::Abc::MultinameKind Kind;  // 0xc
};

class StringView {
public:
    StringView(const unsigned char * data) : Data(data) { }
    StringView() : Data(&Empty) {}
    Scaleform::StringDataPtr ToStringDataPtr() const;
    operator Scaleform::StringDataPtr() const;
private:
    static const unsigned char Empty;
    const unsigned char * Data;  // 0x0
};

class ConstPool : public Scaleform::NewOverrideBase<339> {
public:
    typedef Scaleform::ArrayLH_POD<long, 339, Scaleform::ArrayDefaultPolicy> IntType;
    typedef Scaleform::ArrayLH_POD<unsigned long, 339, Scaleform::ArrayDefaultPolicy> UIntType;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::Multiname, 339, Scaleform::ArrayDefaultPolicy> MultinamesType;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::StringView, 339, Scaleform::ArrayDefaultPolicy> StringsType;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339, Scaleform::ArrayDefaultPolicy> NamespaceType;
    typedef Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339, Scaleform::ArrayDefaultPolicy> NamespaceSetType;
    ConstPool();
    const Scaleform::GFx::AS3::Abc::ConstPool & GetSelf() const;
    Scaleform::GFx::AS3::Abc::ConstPool & GetSelf();
    long GetInt(unsigned __int64 ind) const { return ConstInt[ind]; }
    unsigned __int64 GetIntCount() const;
    unsigned long GetUInt(unsigned __int64 ind) const { return ConstUInt[ind]; }
    unsigned __int64 GetUIntCount() const;
    double GetDouble(unsigned __int64) const;
    unsigned __int64 GetDoubleCount() const;
    Scaleform::StringDataPtr GetString(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return ConstStr[ind.Get()].ToStringDataPtr(); }
    unsigned __int64 GetStringCount() const;
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::StringView, 339, Scaleform::ArrayDefaultPolicy> & GetStrings() const;
    const Scaleform::GFx::AS3::Abc::NamespaceInfo & GetNamespace(unsigned __int64 ind) const {
        return ind == 0 ? any_namespace : ConstNamespace[ind];
    }

    unsigned __int64 GetNamespaceCount() const;
    const Scaleform::GFx::AS3::Abc::NamespaceSetInfo & GetNamespaceSet(unsigned __int64 ind) const { return const_ns_set[ind]; }
    unsigned __int64 GetNamespaceSetCount() const;
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::Multiname, 339, Scaleform::ArrayDefaultPolicy> & GetMultinames() const;
    const Scaleform::GFx::AS3::Abc::Multiname & GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }
    unsigned __int64 GetMultinameCount() const;
    const Scaleform::GFx::AS3::Abc::NamespaceInfo & GetAnyNamespace() const { return any_namespace; }
    void Clear() {
        ConstInt.Clear();
        ConstUInt.Clear();
        ConstStr.Clear();
        ConstNamespace.Clear();
        const_ns_set.Clear();
        const_multiname.Clear();
    }

private:
    Scaleform::GFx::AS3::Abc::ConstPool & operator=(const Scaleform::GFx::AS3::Abc::ConstPool &);
    unsigned long DoubleCount;  // 0x0
    const unsigned char * Doubles;  // 0x8
    Scaleform::ArrayLH_POD<long, 339, Scaleform::ArrayDefaultPolicy> ConstInt;  // 0x10
    Scaleform::ArrayLH_POD<unsigned long, 339, Scaleform::ArrayDefaultPolicy> ConstUInt;  // 0x28
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::StringView, 339, Scaleform::ArrayDefaultPolicy> ConstStr;  // 0x40
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::NamespaceInfo, 339, Scaleform::ArrayDefaultPolicy> ConstNamespace;  // 0x58
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339, Scaleform::ArrayDefaultPolicy> const_ns_set;  // 0x70
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Abc::Multiname, 339, Scaleform::ArrayDefaultPolicy> const_multiname;  // 0x88
    const Scaleform::GFx::AS3::Abc::NamespaceInfo any_namespace;  // 0xa0
};

inline Scaleform::StringDataPtr Multiname::GetName(const ConstPool &cp) const { return cp.GetString(AbsoluteIndex(NameIndex)); }

inline const NamespaceInfo &Multiname::GetNamespace(const ConstPool &cp) const { return cp.GetNamespace(Ind); }

inline const NamespaceSetInfo &Multiname::GetNamespaceSetInfo(const ConstPool &cp) const { return cp.GetNamespaceSet(Ind); }

inline const Multiname &Multiname::GetNextMultiname(const ConstPool &cp) const { return cp.GetMultiname(NextIndex); }

}  // namespace Abc

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
