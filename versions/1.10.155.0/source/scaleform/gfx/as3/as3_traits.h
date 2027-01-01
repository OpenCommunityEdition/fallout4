#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_index.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T> class Pickable; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASStringNodePtrHashFunc; class CheckResult; class Class; class GC; class GlobalSlotIndex; class Multiname; class Object; class RelativeIndex; class Slots; class StringManager; class Traits; class VM; class VMAbcFile; class VMAppDomain; class VTable; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class HasTraits; class Multiname; class TraitInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class ClassClass; class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObjectCPP; class GlobalObjectScript; class Namespace; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class ASStringNodePtrHashFunc {
public:
    unsigned __int64 operator()(const Scaleform::Ptr<Scaleform::GFx::ASStringNode> & node) const { return node->HashFlags; }
};

class Slots {
    friend class Traits;

public:
    class CIterator {
        friend class Slots;
        CIterator(const Scaleform::GFx::AS3::Slots & parent, Scaleform::GFx::AS3::AbsoluteIndex ind) : Ind(ind), Parent(&parent) { }
    public:
        CIterator(const Scaleform::GFx::AS3::Slots::CIterator &);
        bool operator==(const Scaleform::GFx::AS3::Slots::CIterator &) const;
        bool operator!=(const Scaleform::GFx::AS3::Slots::CIterator &) const;
        Scaleform::GFx::AS3::Slots::CIterator operator++(int);
        Scaleform::GFx::AS3::Slots::CIterator & operator++() {
            if (Ind < Parent->GetSlotInfoNum())
                ++Ind;
            return *this;
        }

        Scaleform::GFx::AS3::Slots::CIterator operator--(int);
        Scaleform::GFx::AS3::Slots::CIterator & operator--() {
            if (Ind.IsValid())
                --Ind;
            return *this;
        }

        bool operator<(const Scaleform::GFx::AS3::Slots::CIterator &);
        bool operator>(const Scaleform::GFx::AS3::Slots::CIterator & other) {
            return Parent == other.Parent && Ind > other.Ind;
        }

        bool IsEnd() const { return Ind.Get() >= Parent->GetSlotInfoNum(); }
        const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo() const { return Parent->GetSlotInfo(Ind); }
        Scaleform::GFx::ASStringNode * GetSlotName() const { return Parent->GetSlotNameNode(Ind); }
    private:
        Scaleform::GFx::AS3::AbsoluteIndex Ind;  // 0x0
        const Scaleform::GFx::AS3::Slots * Parent;  // 0x8
    };
    struct Pair {
        Pair(const Scaleform::GFx::AS3::SlotInfo & value, const Scaleform::Ptr<Scaleform::GFx::ASStringNode> & key) : Key(key), Prev(-1), Value(value) {
        }

        Pair();
        Scaleform::Ptr<Scaleform::GFx::ASStringNode> Key;  // 0x0
        __int64 Prev;  // 0x8
        Scaleform::GFx::AS3::SlotInfo Value;  // 0x10
    };
    typedef Scaleform::GFx::AS3::SlotInfo ValueType;
    typedef Scaleform::HashUncachedLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, 333> SetType;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Slots::Pair, 332, Scaleform::ArrayDefaultPolicy> VArrayType;
    Scaleform::GFx::AS3::Slots::CIterator Begin() const { return CIterator(*this, AbsoluteIndex(0)); }
    Scaleform::GFx::AS3::Slots::CIterator End() const;
    Scaleform::GFx::AS3::Slots::CIterator RBegin() const { return CIterator(*this, AbsoluteIndex(GetSlotInfoNum() - 1)); }
    Scaleform::GFx::AS3::Slots::CIterator REnd() const { return CIterator(*this, AbsoluteIndex(-1)); }
    Slots() : FirstOwnSlotNum(0), Parent(NULL) { }
    void Inherit(const Scaleform::GFx::AS3::Slots &);
    unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
    const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex ind) const {
        return ind < FirstOwnSlotNum ? Parent->GetSlotInfo(ind) : VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    Scaleform::GFx::ASStringNode * GetSlotNameNode(Scaleform::GFx::AS3::AbsoluteIndex ind) const {
        return ind < FirstOwnSlotNum ? Parent->GetSlotNameNode(ind) : VArray[ind.Get() - FirstOwnSlotNum].Key.GetPtr();
    }

    Scaleform::GFx::ASString GetSlotName(Scaleform::GFx::AS3::AbsoluteIndex ind) const { return GetSlotNameNode(ind); }
    Scaleform::GFx::AS3::AbsoluteIndex AddSlotInfo(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::SlotInfo & si) {
        return Add(name, si);
    }

    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::Instances::fl::Namespace & ns) const {
        const AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : NULL;
    }

    const unsigned long * FindSlotValues(const Scaleform::GFx::ASString & name) const { return Set.Get(Ptr<ASStringNode>(name.GetNode())); }
    __int64 GetPrevSlotIndex(__int64 ind) const {
        const Slots *pslots = this;
        while (ind < pslots->FirstOwnSlotNum)
            pslots = pslots->Parent;
        return pslots->VArray[ind - pslots->FirstOwnSlotNum].Prev;
    }

    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> * prcc, void (*op)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const {
        const UPInt size = VArray.GetSize();
        for (UPInt i = 0; i < size; ++i)
            VArray[i].Value.ForEachChild_GC(prcc, op);
    }

protected:
    Scaleform::GFx::AS3::AbsoluteIndex FindSlotInfoIndex(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    Scaleform::GFx::AS3::SlotInfo & GetOwnSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex ind) {
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    void SetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &);
    Scaleform::GFx::AS3::SlotInfo & FindAddOwnSlotInfo(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &, Scaleform::GFx::AS3::AbsoluteIndex &);
    void SetKey(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::AbsoluteIndex Add(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &);
private:
    unsigned __int64 FirstOwnSlotNum;  // 0x0
    const Scaleform::GFx::AS3::Slots * Parent;  // 0x8
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Slots::Pair, 332, Scaleform::ArrayDefaultPolicy> VArray;  // 0x10
    Scaleform::HashUncachedLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, 333> Set;  // 0x28
};

struct MemberInfo {
    const char * Name;  // 0x0
    const char * NamespaceName;  // 0x8
    unsigned int Offset : 16;  // 0x10
    Scaleform::GFx::AS3::Abc::NamespaceKind NsKind : 4;  // 0x10
    Scaleform::GFx::AS3::SlotInfo::BindingType BT : 5;  // 0x10
    unsigned int Const : 1;  // 0x10
};

class Traits : public Scaleform::GFx::AS3::GASRefCountBase, public Scaleform::GFx::AS3::Slots {
    friend class Scaleform::GFx::AS3::ClassTraits::ClassClass;
    friend class Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP;

private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset,
        IsInterfaceOffset,
        HasTailOffset,
        IsAbcObjectOffset,
        IsClassOffset,
        IsFinalOffset,
        TmpBitOffset
    };

public:
    enum QNameFormat {
        qnfWithColons,
        qnfWithDot,
    };
    typedef Scaleform::GFx::AS3::Traits Self;
    virtual bool IsGlobal() const;
    virtual Scaleform::GFx::ASString GetName() const = 0;
    virtual Scaleform::GFx::ASString GetQualifiedName(Scaleform::GFx::AS3::Traits::QNameFormat) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual Scaleform::GFx::AS3::VMAbcFile * GetFilePtr() const;
    virtual Scaleform::GFx::AS3::CheckResult SetupSlotValues(Scaleform::GFx::AS3::Object &) const;
    virtual Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript * GetGlobalObjectScript() const;
protected:
    virtual void InitOnDemand() const;
private:
    Traits(Scaleform::GFx::AS3::VM &);
public:
    Traits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Traits *, bool, bool);
    virtual ~Traits();
    bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }
    Scaleform::GFx::AS3::Class & GetConstructor();
    const Scaleform::GFx::AS3::Class & GetConstructor() const;
    const Scaleform::GFx::AS3::Traits * GetParent() const { return pParent.GetPtr(); }
    bool IsParentOf(const Scaleform::GFx::AS3::Traits &) const;
    Scaleform::GFx::AS3::Class & GetClass() {
        if (!HasConstructorSetup())
            InitOnDemand();
        return *pConstructor;
    }

    const Scaleform::GFx::AS3::Class & GetClass() const {
         if (!HasConstructorSetup())
            InitOnDemand();
        return *pConstructor;
    }

    Scaleform::GFx::AS3::BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    unsigned int GetMemSize() const { return MemSize; }
    bool IsDynamic() const { return (Flags & (1 << ObjectTypeOffset)) != 0; }
    bool IsSealed() const;
    bool IsArrayLike() const { return (Flags & (1 << ArrayLikeOffset)) != 0; }
    bool IsClassTraits() const { return (Flags & (1 << IsClassOffset)) != 0; }
    bool IsInstanceTraits() const { return (Flags & (1 << IsClassOffset)) == 0; }
    bool IsInterface() const { return (Flags & (1 << IsInterfaceOffset)) != 0; }
    bool HasTail() const;
    bool IsAbcObject() const { return (Flags & (1 << IsAbcObjectOffset)) != 0; }
    bool IsUserDefined() const { return IsAbcObject(); }
    bool IsFinal() const { return (Flags & (1 << IsFinalOffset)) != 0; }
    bool IsTmpBit() const { return (Flags & (1 << TmpBitOffset)) != 0; }
    void SetTmpBit(bool v) const { 
        Flags &= ~(1 << TmpBitOffset);
        Flags |= -__int64(v) & (1 << TmpBitOffset);
    }
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetPublicNamespace() const;
    Scaleform::GFx::AS3::VM & GetVM() const { return *pVM; }
    Scaleform::GFx::AS3::VTable & GetVT() const;
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    Scaleform::GFx::AS3::StringManager & GetStringManager() const;
    Scaleform::GFx::AS3::GC & GetGC() const;
    Scaleform::GFx::AS3::Traits & GetSelf();
    unsigned __int64 GetFixedValueSlotNumber() const { return FixedValueSlotNumber; }
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetStoredScopeStack() const {
        return InitScope;
    }
    Scaleform::GFx::ASString GetASString(const Scaleform::String &) const;
    Scaleform::GFx::ASString GetASString(const char *, unsigned __int64) const;
    Scaleform::GFx::ASString GetASString(const char *) const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::Value & value, Scaleform::GFx::AS3::AbsoluteIndex index, Scaleform::GFx::AS3::Object * const obj) const {
        return GetSlotInfo(index).GetSlotValueUnsafe(value, obj);
    }

    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::Object * const) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::AS3::Value & value, Scaleform::GFx::AS3::Object * const obj) {
        return GetSlotInfo(index).SetSlotValue(GetVM(), value, obj);
    }

    Scaleform::GFx::AS3::CheckResult SetSlotValue(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object * const);
    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::Multiname &) const;

    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::AS3::Multiname &) const;

    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::Instances::fl::Namespace & ns) const {
        return Slots::FindSlotInfo(name, ns);
    }

    const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex index) const { return Slots::GetSlotInfo(index); }
protected:
    Scaleform::GFx::AS3::SlotInfo & GetOwnSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex index) {
        return VArray[index.Get() - FirstOwnSlotNum].Value;
    }

    void SetSlot(Scaleform::GFx::AS3::AbsoluteIndex ind, const Scaleform::GFx::ASString & name, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace> ns, Scaleform::GFx::AS3::VMAbcFile & file, const Scaleform::GFx::AS3::Abc::TraitInfo & ti, bool isReadOnly) {
        VArray[ind.Get() - FirstOwnSlotNum].Value = SlotInfo(ns, file, ti, SlotInfo::aDontEnum | (isReadOnly ? SlotInfo::aReadOnly : 0));
        SetKey(ind, name);
    }

    void AddSlotCPP(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::ClassTraits::Traits *, Scaleform::GFx::AS3::SlotInfo::BindingType, Scaleform::GFx::AS3::AbsoluteIndex, bool);
public:
    void AddSlot(const Scaleform::GFx::AS3::MemberInfo &);
protected:
    void AddSlot(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::SlotInfo::BindingType, Scaleform::GFx::AS3::AbsoluteIndex, bool);
    Scaleform::GFx::AS3::AbsoluteIndex AddSlot(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::TraitInfo &, bool);
    void AddSlot(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::ClassTraits::Traits *, Scaleform::GFx::AS3::SlotInfo::BindingType, Scaleform::GFx::AS3::AbsoluteIndex, bool);
public:
    Scaleform::GFx::AS3::SlotInfo & AddSetSlot(Scaleform::GFx::AS3::RelativeIndex, const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::TraitInfo &, bool);
    Scaleform::GFx::AS3::CheckResult AddSlots(const Scaleform::GFx::AS3::Abc::HasTraits &, Scaleform::GFx::AS3::VMAbcFile &, unsigned int);
    void AddSlotValueCPP(const Scaleform::GFx::ASString & name, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace> ns, const Scaleform::GFx::AS3::ClassTraits::Traits * ctr) {
        AddSlotCPP(name, ns, ctr, SlotInfo::BT_ValueArray, AbsoluteIndex(FixedValueSlotNumber++), false);
    }

protected:
    Scaleform::GFx::AS3::CheckResult SetupSlotValues(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::HasTraits &, Scaleform::GFx::AS3::Object &) const;
public:
    void * Alloc() const;
    Scaleform::GFx::AS3::GlobalSlotIndex GetNextPropertyIndex(Scaleform::GFx::AS3::GlobalSlotIndex);
    Scaleform::GFx::AS3::AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }
    Scaleform::GFx::AS3::Slots::CIterator BeginFirstOwnSlot() const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::Object &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void ForEachChild_GC_Slot(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::Object &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void SetArrayLike(bool v) { 
        Flags &= ~(1 << ArrayLikeOffset);
        Flags |= -__int64(v) & (1 << ArrayLikeOffset);
    }
    void SetIsInterface(bool v) { 
        Flags &= ~(1 << IsInterfaceOffset);
        Flags |= -__int64(v) & (1 << IsInterfaceOffset);
    }
    void SetDynamicType(bool v) { 
        Flags &= ~(1 << ObjectTypeOffset);
        Flags |= -__int64(v) & (1 << ObjectTypeOffset);
    }
    void SetFinal(bool v) { 
        Flags &= ~(1 << IsFinalOffset);
        Flags |= -__int64(v) & (1 << IsFinalOffset);
    }
    void SetHasTail(bool);
    void SetIsAbcObject(bool v) { 
        Flags &= ~(1 << IsAbcObjectOffset);
        Flags |= -__int64(v) & (1 << IsAbcObjectOffset);
    }
    void SetIsClassTraits(bool v) { 
        Flags &= ~(1 << IsClassOffset);
        Flags |= -__int64(v) & (1 << IsClassOffset);
    }
    Scaleform::GFx::AS3::SlotInfo::BindingType GetBindingType(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::Multiname &) const;
    void SetMemSize(unsigned int memSize) { MemSize = memSize; }
    void CalculateMemSize(unsigned int);
    static const Scaleform::GFx::AS3::ClassTraits::Traits * RetrieveParentClassTraits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &, Scaleform::GFx::AS3::VMAppDomain &);
    Scaleform::GFx::AS3::CheckResult RegisterWithVT(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
private:
    void Add2VT(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::AS3::SlotInfo &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
    void Add2VT(Scaleform::GFx::AS3::SlotInfo &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
protected:
    void Add2VT(const Scaleform::GFx::AS3::ClassInfo &, const Scaleform::GFx::AS3::ThunkInfo &);
    void SetTraitsType(Scaleform::GFx::AS3::BuiltinTraitsType traitsType) { TraitsType = traitsType; }
    void ClearInitScope() { InitScope.Clear(); }
    void SetConstructor(Scaleform::Pickable<Scaleform::GFx::AS3::Class> c) { pConstructor = c; }
    void SetConstructor(Scaleform::GFx::AS3::Class & class_) { pConstructor.SetPtr(&class_); }
private:
    void Add2StoredScopeStack(const Scaleform::GFx::AS3::Value &);
    void StoreScopeStack(const unsigned __int64, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void UpdateVT(const Scaleform::GFx::AS3::SlotInfo &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
    void UpdateVT4IM(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::BindingType);
    static Scaleform::GFx::AS3::SlotInfo::BindingType GetNewBT(Scaleform::GFx::AS3::SlotInfo::BindingType, Scaleform::GFx::AS3::SlotInfo::BindingType);
    void SetParentTraits(const Scaleform::GFx::AS3::Traits * ptraits) { pParent.SetPtr(ptraits); }
    void DestructTail(Scaleform::GFx::AS3::Object &) const;
    void ConstructTail(Scaleform::GFx::AS3::Object &) const;
    Scaleform::GFx::AS3::CheckResult AddSlotsWithID(const Scaleform::GFx::AS3::Abc::HasTraits &, Scaleform::GFx::AS3::VMAbcFile &);
    Scaleform::GFx::AS3::CheckResult AddSlotsWithoutID(const Scaleform::GFx::AS3::Abc::HasTraits &, Scaleform::GFx::AS3::VMAbcFile &, bool);
protected:
    Scaleform::GFx::AS3::AbsoluteIndex FirstOwnSlotInd;  // 0x58
    unsigned __int64 FixedValueSlotNumber;  // 0x60
private:
    unsigned int MemSize;  // 0x68
    mutable __int64 Flags;  // 0x70
    Scaleform::GFx::AS3::BuiltinTraitsType TraitsType;  // 0x78
    Scaleform::GFx::AS3::VM * pVM;  // 0x80
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> pConstructor;  // 0x88
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Traits> pParent;  // 0x90
    Scaleform::AutoPtr<Scaleform::GFx::AS3::VTable> pVTable;  // 0x98
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> InitScope;  // 0xa8
};

namespace ClassTraits {

class Traits : public Scaleform::GFx::AS3::Traits {
public:
    virtual bool Coerce(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
private:
    Traits(Scaleform::GFx::AS3::VM &);
public:
    Traits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassTraits::Traits *);
    Traits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void RegisterSlots();
    const Scaleform::GFx::AS3::ClassTraits::Traits * GetParent() const { return static_cast<const Scaleform::GFx::AS3::ClassTraits::Traits *>(Scaleform::GFx::AS3::Traits::GetParent()); }
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits() const { return *ITraits; }
    bool IsValid() const { return ITraits.GetPtr() != 0; }
    bool IsParentTypeOf(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsOfType(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;

    bool CoerceValue(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::ASString GetName() const;
    virtual Scaleform::GFx::ASString GetQualifiedName(Scaleform::GFx::AS3::Traits::QNameFormat) const;
    void SetInstanceTraits(Scaleform::Pickable<Scaleform::GFx::AS3::InstanceTraits::Traits>);
protected:
    virtual void InitOnDemand() const;
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits> ITraits;  // 0xc8
};

}  // namespace ClassTraits

inline VM &Object::GetVM() const { return GetTraits().GetVM(); }

inline const Scaleform::GFx::AS3::SlotInfo * Object::FindFixedSlot(const Scaleform::GFx::AS3::Multiname & mn, unsigned __int64 & index) {
    return AS3::FindFixedSlot(GetTraits().GetVM(), GetTraits(), mn, index, this);
}

inline const ClassTraits::Traits &Class::GetClassTraits() const { return static_cast<const ClassTraits::Traits &>(GetTraits()); }

inline ClassTraits::Traits &Class::GetClassTraits() { return static_cast<ClassTraits::Traits &>(GetTraits()); }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
