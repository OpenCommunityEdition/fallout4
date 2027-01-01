#pragma once
#include "scaleform/gfx/as3/as3_index.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASStringNodeHashFunc; class AbsoluteIndex; class CheckResult; class Object; class SlotContainerType; class SlotInfo; class VM; class VMAbcFile; class VTable; class Value; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class TraitInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class SlotInfo {
    friend class Traits;

public:
    enum Attribute {
        aNone,
        aReadOnly,
        aDontEnum,
        aDontDelete = 4,
        aInternal = 8,
        aCppBinding = 16,
    };
    enum ValTarget {
        valGet,
        valExecute,
    };
    enum BindingType {
        BT_Unknown,
        BT_ValueArray,
        BT_Value,
        BT_ObjectAS,
        BT_ObjectCpp,
        BT_Boolean,
        BT_Int,
        BT_UInt,
        BT_Number,
        BT_String,
        BT_ConstChar,
        BT_Code,
        BT_Get,
        BT_Set,
        BT_GetSet,
    };
    typedef Scaleform::GFx::AS3::RefCountCollector<328> Collector;
private:
    SlotInfo(Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::TraitInfo &, int);
public:
    SlotInfo(const Scaleform::GFx::AS3::SlotInfo &);
    SlotInfo(Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::ClassTraits::Traits *, int);
    SlotInfo();
    ~SlotInfo();
    Scaleform::GFx::AS3::SlotInfo & operator=(const Scaleform::GFx::AS3::SlotInfo &);
    bool IsBound2Value() const;
    bool IsReadonly() const { return ReadOnly != 0; }
    bool IsDontEnum() const { return DontEnum != 0; }
    void SetDontEnum(bool);
    bool IsDontDelete() const;
    bool IsInternal() const;
    bool IsCppBinding() const { return CppBinding != 0; }
    bool IsCode() const { return BindType > BT_ConstChar; }
    bool IsMethod() const { return BindType == 11; }
    bool IsGetter() const { 
        switch (BindType) {
        case BT_Get:
        case BT_GetSet:
            return true;
        default:
            return false;
        }
    }
    bool IsSetter() const { return BindType > BT_Get; }
    bool IsConst() const;
    bool IsClass() const;
    bool IsClassOrConst() const;
    static bool IsValidCodeBT(Scaleform::GFx::AS3::SlotInfo::BindingType bt) { return bt == BT_Unknown || bt >= BT_Code; }
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::VTable *, Scaleform::GFx::AS3::SlotInfo::ValTarget) const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object *) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::VTable *) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object * const) const;
    const Scaleform::GFx::AS3::ClassTraits::Traits * GetDataType(Scaleform::GFx::AS3::VM &) const;
    bool IsAnyType() const;
    bool IsClassType() const;
    const Scaleform::GFx::AS3::Abc::TraitInfo * GetTraitInfoPtr() const { return TI; }
    const Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const { return File; }
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::Object &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    void Bind(Scaleform::GFx::AS3::SlotInfo::BindingType bt, Scaleform::GFx::AS3::AbsoluteIndex ind) {
        BindType = bt;
        ValueInd = ind.Get();
    }

public:
    const Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const { return *pNs; }
    Scaleform::GFx::AS3::SlotInfo::BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
    long GetValueInd() const { return ValueInd; }
    Scaleform::GFx::AS3::AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
private:
    void setNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void DestroyPrimitiveMember(Scaleform::GFx::AS3::Object &) const;
    void ConstructPrimitiveMember(Scaleform::GFx::AS3::Object &) const;
    void SetBindingType(Scaleform::GFx::AS3::SlotInfo::BindingType bt) { BindType = bt; }
    void SetValueInd(Scaleform::GFx::AS3::AbsoluteIndex ind) { ValueInd = ind.Get(); }
    void SetFlagsFromInt(int flags) {
        ReadOnly = (flags & aReadOnly) != 0;
        DontEnum = (flags & aDontEnum) != 0;
        DontDelete = (flags & aDontDelete) != 0;
        Internal = (flags & aInternal) != 0;
        CppBinding = (flags & aCppBinding) != 0;
    }

    long ReadOnly : 2;  // 0x0
    long DontEnum : 2;  // 0x0
    long DontDelete : 2;  // 0x0
    long Internal : 2;  // 0x0
    long CppBinding : 2;  // 0x0
    long BindType : 5;  // 0x0
    long ValueInd : 17;  // 0x0
    long Padding01;  // 0x4
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace> pNs;  // 0x8
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::ClassTraits::Traits> CTraits;  // 0x10
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;  // 0x18
    const Scaleform::GFx::AS3::Abc::TraitInfo * TI;  // 0x20
};

class ASStringNodeHashFunc {
public:
    unsigned __int64 operator()(const Scaleform::GFx::ASStringNode *apASStringNode) const { return apASStringNode->HashFlags; }
};

class SlotContainerType {
public:
    struct Pair {
        Pair(const Scaleform::GFx::AS3::SlotInfo & value, const Scaleform::Ptr<Scaleform::GFx::ASStringNode> & key) : Key(key), Prev(-1), Value(value) {
        }

        Pair();
        Scaleform::Ptr<Scaleform::GFx::ASStringNode> Key;  // 0x0
        __int64 Prev;  // 0x8
        Scaleform::GFx::AS3::SlotInfo Value;  // 0x10
    };
    typedef Scaleform::GFx::AS3::SlotContainerType SelfType;
    typedef Scaleform::GFx::AS3::SlotInfo ValueType;
    typedef Scaleform::HashUncachedLH<Scaleform::GFx::ASStringNode *, __int64, Scaleform::GFx::AS3::ASStringNodeHashFunc, 333> SetType;
    typedef Scaleform::GFx::AS3::RefCountCollector<328> Collector;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::SlotContainerType::Pair, 332, Scaleform::ArrayDefaultPolicy> VArrayType;
    SlotContainerType();
    const Scaleform::GFx::AS3::SlotInfo & operator[](Scaleform::GFx::AS3::AbsoluteIndex ind) const { return VArray[ind.Get()].Value; }
    Scaleform::GFx::AS3::SlotInfo & operator[](Scaleform::GFx::AS3::AbsoluteIndex ind) { return VArray[ind.Get()].Value; }
    unsigned __int64 GetSize() const { return VArray.GetSize(); }
    Scaleform::GFx::AS3::AbsoluteIndex FindFirst(const Scaleform::GFx::ASString &) const;
    __int64 GetPrevInd(__int64 ind) const { return VArray[ind].Prev; }
    Scaleform::GFx::AS3::AbsoluteIndex Find(const Scaleform::GFx::ASString &) const;
    const __int64 * FindValues(const Scaleform::GFx::ASString & name) const { return KVHashSet.Get(name.GetNode()); }
    const Scaleform::GFx::AS3::SlotInfo & Get(const Scaleform::GFx::ASString &) const;
    Scaleform::GFx::ASStringNode * GetKey(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return VArray[ind.Get()].Key; }
    void SetKey(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::AbsoluteIndex Add(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &);
    Scaleform::GFx::AS3::AbsoluteIndex FindAdd(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &);
    bool IsEmpty() const { return VArray.GetSize() == 0; }
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    unsigned __int64 Size;  // 0x0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SlotContainerType::Pair, 332, Scaleform::ArrayDefaultPolicy> VArray;  // 0x8
    Scaleform::HashUncachedLH<Scaleform::GFx::ASStringNode *, __int64, Scaleform::GFx::AS3::ASStringNodeHashFunc, 333> KVHashSet;  // 0x20
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
