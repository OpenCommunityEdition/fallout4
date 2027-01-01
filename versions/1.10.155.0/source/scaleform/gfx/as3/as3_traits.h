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
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObjectScript; class Namespace; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class ASStringNodePtrHashFunc {
public:
    unsigned __int64 operator()(const Scaleform::Ptr<Scaleform::GFx::ASStringNode> &) const;
};

class Slots {
public:
    class CIterator {
        CIterator(const Scaleform::GFx::AS3::Slots &, Scaleform::GFx::AS3::AbsoluteIndex);
    public:
        CIterator(const Scaleform::GFx::AS3::Slots::CIterator &);
        bool operator==(const Scaleform::GFx::AS3::Slots::CIterator &) const;
        bool operator!=(const Scaleform::GFx::AS3::Slots::CIterator &) const;
        Scaleform::GFx::AS3::Slots::CIterator operator++(int);
        Scaleform::GFx::AS3::Slots::CIterator & operator++();
        Scaleform::GFx::AS3::Slots::CIterator operator--(int);
        Scaleform::GFx::AS3::Slots::CIterator & operator--();
        bool operator<(const Scaleform::GFx::AS3::Slots::CIterator &);
        bool operator>(const Scaleform::GFx::AS3::Slots::CIterator &);
        bool IsEnd() const;
        const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo() const;
        Scaleform::GFx::ASStringNode * GetSlotName() const;
    private:
        Scaleform::GFx::AS3::AbsoluteIndex Ind;  // 0x0
        const Scaleform::GFx::AS3::Slots * Parent;  // 0x8
    };
    struct Pair {
        Pair(const Scaleform::GFx::AS3::SlotInfo &, const Scaleform::Ptr<Scaleform::GFx::ASStringNode> &);
        Pair();
        Scaleform::Ptr<Scaleform::GFx::ASStringNode> Key;  // 0x0
        __int64 Prev;  // 0x8
        Scaleform::GFx::AS3::SlotInfo Value;  // 0x10
    };
    typedef Scaleform::GFx::AS3::SlotInfo ValueType;
    typedef Scaleform::HashUncachedLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, unsigned long, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, 333> SetType;
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::Slots::Pair, 332, Scaleform::ArrayDefaultPolicy> VArrayType;
    Scaleform::GFx::AS3::Slots::CIterator Begin() const;
    Scaleform::GFx::AS3::Slots::CIterator End() const;
    Scaleform::GFx::AS3::Slots::CIterator RBegin() const;
    Scaleform::GFx::AS3::Slots::CIterator REnd() const;
    Slots();
    void Inherit(const Scaleform::GFx::AS3::Slots &);
    unsigned __int64 GetSlotInfoNum() const;
    const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex) const;
    Scaleform::GFx::ASStringNode * GetSlotNameNode(Scaleform::GFx::AS3::AbsoluteIndex) const;
    Scaleform::GFx::ASString GetSlotName(Scaleform::GFx::AS3::AbsoluteIndex) const;
    Scaleform::GFx::AS3::AbsoluteIndex AddSlotInfo(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::SlotInfo &);
    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    const unsigned long * FindSlotValues(const Scaleform::GFx::ASString &) const;
    __int64 GetPrevSlotIndex(__int64) const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    Scaleform::GFx::AS3::AbsoluteIndex FindSlotInfoIndex(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    Scaleform::GFx::AS3::SlotInfo & GetOwnSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex);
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
    bool HasConstructorSetup() const;
    Scaleform::GFx::AS3::Class & GetConstructor();
    const Scaleform::GFx::AS3::Class & GetConstructor() const;
    const Scaleform::GFx::AS3::Traits * GetParent() const;
    bool IsParentOf(const Scaleform::GFx::AS3::Traits &) const;
    Scaleform::GFx::AS3::Class & GetClass();
    const Scaleform::GFx::AS3::Class & GetClass() const;
    Scaleform::GFx::AS3::BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    unsigned int GetMemSize() const { return MemSize; }
    bool IsDynamic() const;
    bool IsSealed() const;
    bool IsArrayLike() const;
    bool IsClassTraits() const;
    bool IsInstanceTraits() const;
    bool IsInterface() const;
    bool HasTail() const;
    bool IsAbcObject() const;
    bool IsUserDefined() const;
    bool IsFinal() const;
    bool IsTmpBit() const;
    void SetTmpBit(bool) const;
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
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Object * const) const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::Object * const) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object * const);
    Scaleform::GFx::AS3::CheckResult SetSlotValue(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object * const);
    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::Multiname &) const;
    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::AS3::Multiname &) const;
    const Scaleform::GFx::AS3::SlotInfo * FindSlotInfo(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    const Scaleform::GFx::AS3::SlotInfo & GetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex) const;
protected:
    Scaleform::GFx::AS3::SlotInfo & GetOwnSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex);
    void SetSlot(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::TraitInfo &, bool);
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
    void AddSlotValueCPP(const Scaleform::GFx::ASString &, Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::ClassTraits::Traits *);
protected:
    Scaleform::GFx::AS3::CheckResult SetupSlotValues(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::HasTraits &, Scaleform::GFx::AS3::Object &) const;
public:
    void * Alloc() const;
    Scaleform::GFx::AS3::GlobalSlotIndex GetNextPropertyIndex(Scaleform::GFx::AS3::GlobalSlotIndex);
    Scaleform::GFx::AS3::AbsoluteIndex GetFirstOwnSlotIndex() const;
    Scaleform::GFx::AS3::Slots::CIterator BeginFirstOwnSlot() const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::Object &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void ForEachChild_GC_Slot(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::Object &, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void SetArrayLike(bool);
    void SetIsInterface(bool);
    void SetDynamicType(bool);
    void SetFinal(bool);
    void SetHasTail(bool);
    void SetIsAbcObject(bool);
    void SetIsClassTraits(bool);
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
    void SetTraitsType(Scaleform::GFx::AS3::BuiltinTraitsType);
    void ClearInitScope();
    void SetConstructor(Scaleform::Pickable<Scaleform::GFx::AS3::Class>);
    void SetConstructor(Scaleform::GFx::AS3::Class &);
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
    __int64 Flags;  // 0x70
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
    const Scaleform::GFx::AS3::ClassTraits::Traits * GetParent() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits() const;
    bool IsValid() const;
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

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
