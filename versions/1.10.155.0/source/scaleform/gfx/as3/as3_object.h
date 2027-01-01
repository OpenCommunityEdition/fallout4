#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_constpool.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { class String; class StringDataPtr; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class ArrayDH; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class ASUserData; class Movie; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASRefCountCollector; class AbsoluteIndex; class CheckResult; class Class; class GASRefCountBase; class GlobalSlotIndex; class Multiname; class NamespaceSet; class Object; class PropRef; class SlotIndex; class StringManager; class Traits; class VM; class VMFile; class VSBase; class VTable; class Value; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class Multiname; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObjectCPP; class Namespace; class XMLList; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo ClassTI;

}  // namespace fl

class NamespaceSet : public Scaleform::GFx::AS3::GASRefCountBase {
public:
    typedef Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> TContainer;
    NamespaceSet(Scaleform::GFx::AS3::VM &);
    bool Contains(const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> & GetNamespaces() const {
        return Namespaces;
    }
    void Add(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
private:
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> Namespaces;  // 0x28
};

class Multiname {
public:
    typedef Scaleform::GFx::AS3::RefCountCollector<328> Collector;
    Multiname(const Scaleform::GFx::AS3::Multiname &);
    Multiname(const Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::TypeInfo &);
    Multiname(const Scaleform::GFx::AS3::VM &, const Scaleform::StringDataPtr &);
    Multiname(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    Multiname(Scaleform::GFx::AS3::NamespaceSet &, const Scaleform::GFx::AS3::Value &);
    Multiname(Scaleform::GFx::AS3::Instances::fl::Namespace &, const Scaleform::GFx::AS3::Value &);
    Multiname(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &);
    Multiname(Scaleform::GFx::AS3::VM &);
    Scaleform::GFx::AS3::Abc::MultinameKind GetKind() const { return Scaleform::GFx::AS3::Abc::MultinameKind(Kind); }
    bool isValidKind() const;
    Scaleform::GFx::AS3::Abc::MultinameKindBits getNamespaceBits() const { return Scaleform::GFx::AS3::Abc::MultinameKindBits(Kind & 3); }
    bool IsNameLate() const { return (Kind & Abc::MN_NameLate) != 0; }
    bool IsAttr() const { return (Kind & Abc::MN_Attr) != 0; }
    bool IsQName() const { return getNamespaceBits() == Abc::MN_NS_Qualified || getNamespaceBits() == Abc::MN_NS_Runtime; }
    bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }
    bool IsMultiname() const { return getNamespaceBits() == Abc::MN_NS_Multi; }
    bool IsCompileTime() const { return !IsRunTime(); }
    bool IsTypename() const;
    void SetAttr(bool v) { Kind = Abc::MultinameKind((Kind & ~Abc::MN_Attr) | (-SPInt(v) & Abc::MN_Attr)); }
    bool IsAnyType() const;
    bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == NULL; }
    bool ContainsNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    const Scaleform::GFx::AS3::Value & GetName() const { return Name; }
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const;
    Scaleform::GFx::AS3::NamespaceSet & GetNamespaceSet() const { return static_cast<NamespaceSet &>(*Obj); }
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void SetRTNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void SetRTName(const Scaleform::GFx::AS3::Value & value) { Name.Assign(value); }
    void SetRTNameUnsafe(const Scaleform::GFx::AS3::Value &);
    void PickRTNameUnsafe(Scaleform::GFx::AS3::VSBase &);
private:
    void SetFromQName(const Scaleform::GFx::AS3::Value &);
    void PostProcessName(const bool);
    void setNamespaceBits(Scaleform::GFx::AS3::Abc::MultinameKindBits kind) {
        Kind = Abc::MultinameKind((Kind & ~Abc::MN_NS_Mask) | kind);
    }
    void setKind(Scaleform::GFx::AS3::Abc::MultinameKind kind) { Kind = kind; }
    Scaleform::GFx::AS3::Abc::MultinameKind Kind;  // 0x0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> Obj;  // 0x8
    Scaleform::GFx::AS3::Value Name;  // 0x10
};

class PropRef {
public:
    PropRef(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object *);
    PropRef(Scaleform::GFx::AS3::Object * _this, Scaleform::GFx::AS3::Object * pobject) : pObject(SetObjectFlag(pobject)), This(_this) { }
    PropRef(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value *);
    PropRef(Scaleform::GFx::AS3::Object * _this, Scaleform::GFx::AS3::Value * pvalue) : pValue(SetValueFlag(pvalue)), This(_this) { }
    PropRef(const Scaleform::GFx::AS3::Value & _this, const Scaleform::GFx::AS3::SlotInfo * psi, unsigned __int64 slotIndex) : pSI(psi), SlotIndex(slotIndex), This(_this) {
    }

    PropRef(Scaleform::GFx::AS3::Object * _this, const Scaleform::GFx::AS3::SlotInfo * psi, unsigned __int64 slotIndex) : pSI(psi), SlotIndex(slotIndex), This(_this) {
    }

    PropRef() : pSI(NULL), SlotIndex(0) { }
    operator bool() const { return IsFound(); }
    bool IsFound() const {
        if (This.IsUndefined())
            return false;
        if (IsAsValue() && GetAsValue() == NULL)
            return false;
        if (IsAsObject() && GetAsObject() == NULL)
            return false;
        return true;
    }

    bool IsAsValue() const { return (reinterpret_cast<UPInt>(pSI) & 1) != 0; }
    bool IsAsObject() const { return ((reinterpret_cast<UPInt>(pSI) >> 1) & 1) != 0; }
    Scaleform::GFx::AS3::Value & GetThis() { return This; }
    const Scaleform::GFx::AS3::Value & GetThis() const { return This; }
    unsigned __int64 GetSlotIndex() const { return SlotIndex; }
    const Scaleform::GFx::AS3::SlotInfo * GetAsSlotInfo() const { return pSI; }
    Scaleform::GFx::AS3::Value * GetAsValue() const { return reinterpret_cast<Value *>(reinterpret_cast<UPInt>(pSI) & ~UPInt(1)); }
    Scaleform::GFx::AS3::Object * GetAsObject() const { return reinterpret_cast<Object *>(reinterpret_cast<UPInt>(pSI) & ~UPInt(2)); }
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::VTable &) const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::ValTarget) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &) const;
private:
    static Scaleform::GFx::AS3::Value * SetValueFlag(Scaleform::GFx::AS3::Value * pvalue) { return reinterpret_cast<Value *>(reinterpret_cast<UPInt>(pvalue) | 1); }
    static Scaleform::GFx::AS3::Object * SetObjectFlag(Scaleform::GFx::AS3::Object * pobject) { return reinterpret_cast<Object *>(reinterpret_cast<UPInt>(pobject) | 2); }
    union {
        const Scaleform::GFx::AS3::SlotInfo * pSI;  // 0x0
        Scaleform::GFx::AS3::Value * pValue;  // 0x0
        Scaleform::GFx::AS3::Object * pObject;  // 0x0
    };
    unsigned __int64 SlotIndex;  // 0x8
    Scaleform::GFx::AS3::Value This;  // 0x10
};

enum BuiltinTraitsType {
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = 17,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End,
};

enum FindPropAttr {
    FindGet,
    FindSet,
    FindCall,
};

const SlotInfo *FindFixedSlot(const Traits &tr, const ASString &name, const Instances::fl::Namespace &ns, UPInt &index, Object *obj);
const SlotInfo *FindFixedSlot(VM &vm, const Traits &tr, const Multiname &mn, UPInt &index, Object *obj);

void FindScopeProperty(PropRef &result, VM &vm, UPInt baseSSInd, const ArrayDH<Value, 2, ArrayDefaultPolicy> &scopeStack, const Multiname &mn);
void FindObjProperty(PropRef &result, VM &vm, const Value &value, const Multiname &prop_name, FindPropAttr attr = FindGet);
void FindPropertyWith(PropRef &result, VM &vm, const Value &value, const Multiname &prop_name, FindPropAttr attr = FindGet);

CheckResult ExecutePropertyUnsafe(VM &vm, const Multiname &prop_name, const Value &_this, Value &result, unsigned argc, const Value *argv);

class Object : public Scaleform::GFx::AS3::GASRefCountBase {
    friend class Instance;

public:
    struct DynAttrsKey {
        friend struct HashFunctor;
        struct HashFunctor {
            unsigned __int64 operator()(const Scaleform::GFx::AS3::Object::DynAttrsKey & key) const { return key.Name.GetHash(); }
        };
        DynAttrsKey(const Scaleform::GFx::ASString & name, unsigned long flags) : Flags(flags), Name(name) { }
        bool operator==(const Scaleform::GFx::AS3::Object::DynAttrsKey & other) const { return Name == other.Name; }
        const Scaleform::GFx::ASString & GetName() const { return Name; }
        bool IsDoNotEnum() const { return Flags & 1; }
        void SetDoNotEnum(bool v) const { Flags = (Flags & ~1) | (-SPInt(v) & 1); }
    private:
        mutable unsigned long Flags;  // 0x0
        Scaleform::GFx::ASString Name;  // 0x8
    };
    struct UserDataHolder : public Scaleform::NewOverrideBase<337> {
        UserDataHolder(Scaleform::GFx::Movie * pmovieView, Scaleform::GFx::ASUserData * puserData) : pMovieView(pmovieView), pUserData(puserData) {
        }

        ~UserDataHolder();
        void NotifyDestroy(Scaleform::GFx::AS3::Object *);
        Scaleform::GFx::Movie * pMovieView;  // 0x0
        Scaleform::GFx::ASUserData * pUserData;  // 0x8
    };
    typedef Scaleform::HashLH<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor, 2, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>::NodeHashF> > DynAttrsType;
    virtual Scaleform::GFx::AS3::CheckResult SetProperty(const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);
    virtual Scaleform::GFx::AS3::CheckResult GetProperty(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);
    virtual void GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual Scaleform::GFx::AS3::CheckResult DeleteProperty(const Scaleform::GFx::AS3::Multiname &);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual Scaleform::GFx::AS3::CheckResult ExecutePropertyUnsafe(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool) = 0;
    virtual void InitInstance(bool) { }
    virtual void AddDynamicSlotValuePair(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::Attribute);
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    virtual Scaleform::GFx::AS3::PropRef FindDynamicSlot(const Scaleform::GFx::AS3::Multiname &);
    virtual const Scaleform::GFx::AS3::SlotInfo * InitializeOnDemand(const Scaleform::GFx::AS3::SlotInfo *, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, unsigned __int64 &);
private:
    Object(const Scaleform::GFx::AS3::Object &);
    Object(Scaleform::GFx::AS3::VM &);
public:
    Object(Scaleform::GFx::AS3::Traits &);
    virtual ~Object();
    Scaleform::GFx::AS3::CheckResult GetDefaultValueUnsafe(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value::Hint);
    Scaleform::GFx::ASString GetName() const;
    void Constructor();
    void AddDynamicSlotValuePair(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::Attribute);
    Scaleform::GFx::AS3::CheckResult DeleteDynamicSlotValuePair(const Scaleform::GFx::AS3::Multiname &);
    friend class Class;

protected:
    void AddDynamicFunc(const Scaleform::GFx::AS3::ThunkInfo &);
    Scaleform::GFx::AS3::Value & GetRegister(Scaleform::GFx::AS3::AbsoluteIndex);
public:
    void ValueOfUnsafe(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::ASRefCountCollector * GetCollector() const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    void ForEachChild_GC_NoValues(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    Scaleform::GFx::AS3::Class & GetClass();
public:
    const Scaleform::GFx::AS3::Class & GetClass() const;
    bool IsDynamic() const;
private:
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::Value &);
public:
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::GlobalSlotIndex, Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::SlotIndex, Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::SlotIndex, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Traits & GetTraits() { return *pTraits; }
    const Scaleform::GFx::AS3::Traits & GetTraits() const { return *pTraits; }
    const Scaleform::GFx::AS3::Traits & GetTraitsSafe() const {
        return *reinterpret_cast<const Traits *>(reinterpret_cast<UPInt>(pTraits.GetPtr()) & ~UPInt(1));
    }

    Scaleform::GFx::AS3::VM & GetVM() const;
    Scaleform::GFx::AS3::VM & GetVMSafe() const;
    Scaleform::GFx::AS3::BuiltinTraitsType GetTraitsType() const;
    const Scaleform::GFx::AS3::VTable & GetVT() const;
    Scaleform::GFx::AS3::VTable & GetVT();
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetStoredScopeStack() const;
    Scaleform::GFx::AS3::StringManager & GetStringManager() const;
    Scaleform::GFx::ASString GetASString(const Scaleform::String &) const;
    Scaleform::GFx::ASString GetASString(const char *, unsigned __int64) const;
    Scaleform::GFx::ASString GetASString(const char *) const;
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP & GetGlobalObjectCPP() const;
    void constructor(Scaleform::GFx::AS3::Value &);
    void FindProperty(Scaleform::GFx::AS3::PropRef &, const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::FindPropAttr);
    const Scaleform::GFx::AS3::SlotInfo * FindFixedSlot(const Scaleform::GFx::AS3::Multiname & mn, unsigned __int64 & index);

    const Scaleform::GFx::AS3::SlotInfo * FindFixedSlot(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::Instances::fl::Namespace & ns, unsigned __int64 & index);

    const Scaleform::GFx::AS3::Value * FindDynamicSlot(const Scaleform::GFx::ASString & name) const {
        return DynAttrs.Get(DynAttrsKey(name, 0));
    }

    const Scaleform::HashLH<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor, 2, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>::NodeHashF> > * GetDynamicAttrs() const {
        return &DynAttrs;
    }
    Scaleform::GFx::ASUserData * GetUserData() const { return pUserDataHolder ? pUserDataHolder->pUserData : NULL; }
    void SetUserData(Scaleform::GFx::Movie *, Scaleform::GFx::ASUserData *, bool);
protected:
    bool IsException() const;
private:
    void Set(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void Set(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> & left, const Scaleform::GFx::AS3::Value & right) {
        left.SetPtr(right.GetObject());
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Traits> pTraits;  // 0x28
    Scaleform::HashLH<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor, 2, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>::NodeHashF> > DynAttrs;  // 0x30
    Scaleform::GFx::AS3::Object::UserDataHolder * pUserDataHolder;  // 0x38
};

class Class : public Scaleform::GFx::AS3::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::Value (Scaleform::GFx::AS3::Class::*ConvertFunc)(const Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::AS3::CheckResult PreInit(const Scaleform::GFx::AS3::Value &) const;
    virtual void PostInit(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
    virtual Scaleform::GFx::AS3::Class & ApplyTypeArgs(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Object> MakePrototype() const;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::ClassTI; }
    Class(Scaleform::GFx::AS3::ClassTraits::Traits &);
    virtual ~Class();
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::Class * GetParentClass() const { return ParentClass.GetPtr(); }
    Scaleform::GFx::AS3::Object & GetPrototype();
    Scaleform::GFx::AS3::ClassTraits::Traits & GetClassTraits();
    const Scaleform::GFx::AS3::ClassTraits::Traits & GetClassTraits() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits();
    const Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits() const;
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    void InitPrototypeFromVTable(Scaleform::GFx::AS3::Object &, Scaleform::GFx::AS3::Value (Scaleform::GFx::AS3::Class::*)(const Scaleform::GFx::AS3::Value &) const) const;
    void InitPrototypeFromVTableCheckType(Scaleform::GFx::AS3::Object &) const;
protected:
    void AddConstructor(Scaleform::GFx::AS3::Object &) const;
    void SetPrototype(Scaleform::Pickable<Scaleform::GFx::AS3::Object> p) { pPrototype = p; }
    static void AddDynamicFunc(Scaleform::GFx::AS3::Object & object, const Scaleform::GFx::AS3::ThunkInfo & thunkInfo) {
        object.AddDynamicFunc(thunkInfo);
    }
private:
    Scaleform::GFx::AS3::Value ConvertCopy(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::Value ConvertCheckType(const Scaleform::GFx::AS3::Value &) const;
public:
    void lengthGet(long &);
    void prototypeGet(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString toString();
    void toString(Scaleform::GFx::ASString &);
    long length();
    Scaleform::GFx::AS3::Value prototype();
private:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class> ParentClass;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> pPrototype;  // 0x48
};

class ClassCallConstruct : public Scaleform::GFx::AS3::Class {
public:
    ClassCallConstruct(Scaleform::GFx::AS3::ClassTraits::Traits & tr) : Class(tr) { }
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
};

inline bool IsDisplayObjectContainer(BuiltinTraitsType type) {
    return type >= Traits_DisplayObjectContainer;
}

inline bool IsInteractiveObject(BuiltinTraitsType type) {
    return type == Traits_InteractiveObject || type >= Traits_DisplayObjectContainer;
}

inline bool IsSprite(BuiltinTraitsType type) {
    return type == Traits_Sprite || type == Traits_MovieClip;
}

inline bool IsNulableType(BuiltinTraitsType type) {
    return type >= Traits_Boolean && type <= Traits_Number;
}

inline const Scaleform::GFx::AS3::SlotInfo * Object::FindFixedSlot(const Scaleform::GFx::ASString & name, const Scaleform::GFx::AS3::Instances::fl::Namespace & ns, unsigned __int64 & index) {
    return AS3::FindFixedSlot(GetTraits(), name, ns, index, this);
}

inline void Value::AddRefClosure() const {
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
