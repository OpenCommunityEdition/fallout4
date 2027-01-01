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
    bool IsNameLate() const;
    bool IsAttr() const;
    bool IsQName() const;
    bool IsRunTime() const;
    bool IsMultiname() const;
    bool IsCompileTime() const;
    bool IsTypename() const;
    void SetAttr(bool);
    bool IsAnyType() const;
    bool IsAnyNamespace() const;
    bool ContainsNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &) const;
    const Scaleform::GFx::AS3::Value & GetName() const { return Name; }
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const;
    Scaleform::GFx::AS3::NamespaceSet & GetNamespaceSet() const;
    void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void SetRTNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void SetRTName(const Scaleform::GFx::AS3::Value &);
    void SetRTNameUnsafe(const Scaleform::GFx::AS3::Value &);
    void PickRTNameUnsafe(Scaleform::GFx::AS3::VSBase &);
private:
    void SetFromQName(const Scaleform::GFx::AS3::Value &);
    void PostProcessName(const bool);
    void setNamespaceBits(Scaleform::GFx::AS3::Abc::MultinameKindBits);
    void setKind(Scaleform::GFx::AS3::Abc::MultinameKind kind) { Kind = kind; }
    Scaleform::GFx::AS3::Abc::MultinameKind Kind;  // 0x0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> Obj;  // 0x8
    Scaleform::GFx::AS3::Value Name;  // 0x10
};

class PropRef {
public:
    PropRef(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object *);
    PropRef(Scaleform::GFx::AS3::Object *, Scaleform::GFx::AS3::Object *);
    PropRef(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value *);
    PropRef(Scaleform::GFx::AS3::Object *, Scaleform::GFx::AS3::Value *);
    PropRef(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::SlotInfo *, unsigned __int64);
    PropRef(Scaleform::GFx::AS3::Object *, const Scaleform::GFx::AS3::SlotInfo *, unsigned __int64);
    PropRef();
    operator bool() const;
    bool IsFound() const;
    bool IsAsValue() const;
    bool IsAsObject() const;
    Scaleform::GFx::AS3::Value & GetThis();
    const Scaleform::GFx::AS3::Value & GetThis() const;
    unsigned __int64 GetSlotIndex() const;
    const Scaleform::GFx::AS3::SlotInfo * GetAsSlotInfo() const;
    Scaleform::GFx::AS3::Value * GetAsValue() const;
    Scaleform::GFx::AS3::Object * GetAsObject() const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::VTable &) const;
    Scaleform::GFx::AS3::CheckResult GetSlotValueUnsafe(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::SlotInfo::ValTarget) const;
    Scaleform::GFx::AS3::CheckResult SetSlotValue(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &) const;
private:
    static Scaleform::GFx::AS3::Value * SetValueFlag(Scaleform::GFx::AS3::Value *);
    static Scaleform::GFx::AS3::Object * SetObjectFlag(Scaleform::GFx::AS3::Object *);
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

class Object : public Scaleform::GFx::AS3::GASRefCountBase {
public:
    struct DynAttrsKey {
        struct HashFunctor {
            unsigned __int64 operator()(const Scaleform::GFx::AS3::Object::DynAttrsKey &) const;
        };
        DynAttrsKey(const Scaleform::GFx::ASString &, unsigned long);
        bool operator==(const Scaleform::GFx::AS3::Object::DynAttrsKey &) const;
        const Scaleform::GFx::ASString & GetName() const { return Name; }
        bool IsDoNotEnum() const { return Flags & 1; }
        void SetDoNotEnum(bool) const;
    private:
        unsigned long Flags;  // 0x0
        Scaleform::GFx::ASString Name;  // 0x8
    };
    struct UserDataHolder : public Scaleform::NewOverrideBase<337> {
        UserDataHolder(Scaleform::GFx::Movie *, Scaleform::GFx::ASUserData *);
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
    Scaleform::GFx::AS3::Traits & GetTraits();
    const Scaleform::GFx::AS3::Traits & GetTraits() const;
    const Scaleform::GFx::AS3::Traits & GetTraitsSafe() const;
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
    const Scaleform::GFx::AS3::SlotInfo * FindFixedSlot(const Scaleform::GFx::AS3::Multiname &, unsigned __int64 &);
    const Scaleform::GFx::AS3::SlotInfo * FindFixedSlot(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, unsigned __int64 &);
    const Scaleform::GFx::AS3::Value * FindDynamicSlot(const Scaleform::GFx::ASString &) const;
    const Scaleform::HashLH<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor, 2, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>, Scaleform::HashNode<Scaleform::GFx::AS3::Object::DynAttrsKey, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Object::DynAttrsKey::HashFunctor>::NodeHashF> > * GetDynamicAttrs() const {
        return &DynAttrs;
    }
    Scaleform::GFx::ASUserData * GetUserData() const;
    void SetUserData(Scaleform::GFx::Movie *, Scaleform::GFx::ASUserData *, bool);
protected:
    bool IsException() const;
private:
    void Set(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    void Set(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> &, const Scaleform::GFx::AS3::Value &);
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
    Scaleform::GFx::AS3::Class * GetParentClass() const;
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
    void SetPrototype(Scaleform::Pickable<Scaleform::GFx::AS3::Object>);
    static void AddDynamicFunc(Scaleform::GFx::AS3::Object &, const Scaleform::GFx::AS3::ThunkInfo &);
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
    ClassCallConstruct(Scaleform::GFx::AS3::ClassTraits::Traits &);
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

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
