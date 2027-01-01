#pragma once
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_valuestack.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; class String; class StringDataPtr; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayDH; template <class T, int U, class V> class ArrayLH_POD; template <class T> class FixedSizeHash; template <class T> class Pickable; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASString; struct ASStringNode; }}
namespace Scaleform { namespace GFx { namespace AS3 { class ASRefCountCollector; class ASStringNodePtrHashFunc; class AbsoluteIndex; class CallFrame; class CheckResult; class Class; class FlashUI; class GASRefCountBase; class InitializerGuard; class Multiname; class NamespaceSet; class Object; class PropRef; class StringManager; class Traits; class VM; class VMAbcFile; class VMAppDomain; class VMFile; class Value; class ValueRegisterFile; class XMLSupport; struct ClassInfo; struct MethodInfo; struct ThunkInfo; struct TypeInfo; template <class T, int U> class MultinameHash; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace AOT { struct NamespaceInfo; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ClassInfo; class ClassTable; class ConstPool; class File; class MbiInd; class MetadataTable; class MethodBodyTable; class MethodInfo; class MethodTable; class MiInd; class Multiname; class NamespaceInfo; class TraitTable; class ValueDetail; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class ClassClass; class Function; class Traits; class UserDefined; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Array; class Boolean; class Catch; class Domain; class Namespace; class Number; class Object; class QName; class String; class int_; class uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class ApplicationDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec { class Vector; class Vector_String; class Vector_double; class Vector_int; class Vector_uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { class ClassClass; class Function; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Array; class Boolean; class Namespace; class Number; class Object; class QName; class String; class int_; class uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec { class Vector; class Vector_String; class Vector_double; class Vector_int; class Vector_uint; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Function; class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class GlobalObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class GlobalObject; class GlobalObjectCPP; class GlobalObjectScript; class Namespace; class Object; class QName; class XML; class XMLList; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

template <class T, int U>
class MultinameHash {
public:
    struct Key {
        struct HashFunctor {
            unsigned __int64 operator()(const typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key &) const;
        };
        Key(const typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key &);
        Key(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace *);
        bool operator==(const typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key &) const;
        Scaleform::GFx::ASString Name;
        Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace> pNs;
    };
    typedef Scaleform::HashDH<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor, U, Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>, typename Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>::NodeHashF> > TContainer;
    typedef T ValueType;
    typedef Scaleform::GFx::AS3::MultinameHash<T, U> SelfType;
    MultinameHash(void *);
    ~MultinameHash();
    T * Get(const Scaleform::GFx::AS3::Multiname &);
    T * Get(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void Add(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const T &);
    void Set(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, const T &);
    void Remove(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void RemoveValue(const T &);
    void Clear();
    void GetMultinames(Scaleform::Array<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> &) const;
    bool IsEmpty() const;
private:
    Scaleform::HashDH<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor, U, Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>, typename Scaleform::HashNode<typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key, T, typename Scaleform::GFx::AS3::MultinameHash<T, U>::Key::HashFunctor>::NodeHashF> > Entries;
};

template <class T, int U>
class AbcMultinameHash {
public:
    struct Key {
        // TODO Key: DEPENDENT Key(const Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key &)
        // TODO Key: DEPENDENT Key(DEPENDENT, DEPENDENT)
        // TODO operator==: DEPENDENT operator==(const Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key &)
        // TODO NsInd: its type differs between instantiations, such as unsigned __int64
        // TODO NextMnInd: its type differs between instantiations, such as __int64
    };
    typedef T ValueType;
    // TODO typedef Scaleform::GFx::AS3::AbcMultinameHash<T, DEPENDENT> SelfType
    typedef Scaleform::HashLH<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key>, U, Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >, Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >::NodeHashF> > ContainerType;
    // TODO ~AbcMultinameHash: DEPENDENT ~AbcMultinameHash()
    T * Get(const Scaleform::GFx::AS3::Abc::Multiname &);
    // TODO Get: T * Get(DEPENDENT, DEPENDENT)
    // TODO Add: DEPENDENT Add(const Scaleform::GFx::AS3::Abc::Multiname &, const T &)
    // TODO Add: DEPENDENT Add(DEPENDENT, const T &)
    // TODO Clear: DEPENDENT Clear()
    // TODO ForEachChild_GC: DEPENDENT ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<DEPENDENT> *, DEPENDENT (*)(Scaleform::GFx::AS3::RefCountCollector<DEPENDENT> *, const Scaleform::GFx::AS3::RefCountBaseGC<DEPENDENT> **))
private:
    Scaleform::HashLH<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key>, U, Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, T, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >, Scaleform::HashNode<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key> >::NodeHashF> > Entries;
};

class VMFile : public Scaleform::GFx::AS3::GASRefCountBase {
public:
    typedef Scaleform::HashLH<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd>, 340, Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >, Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >::NodeHashF> > TActivationTraitsCache;
    typedef Scaleform::HashSetUncachedLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, 340> TASStringNodeSet;
    virtual const Scaleform::GFx::AS3::Abc::Multiname & GetMultiname(unsigned __int64) const = 0;
protected:
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(const Scaleform::GFx::AS3::Abc::Multiname &) const = 0;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64) const = 0;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::NamespaceSet> MakeInternedNamespaceSet(unsigned __int64) = 0;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::InstanceTraits::Traits> MakeActivationInstanceTraits(const Scaleform::GFx::AS3::Abc::MbiInd) = 0;
    virtual Scaleform::GFx::ASString MakeInternedString(unsigned __int64) const = 0;
public:
    VMFile(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::VMAppDomain &);
    virtual ~VMFile();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(unsigned __int64);
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(const Scaleform::GFx::AS3::Abc::Multiname &);
    Scaleform::GFx::AS3::NamespaceSet & GetInternedNamespaceSet(unsigned __int64);
    Scaleform::GFx::ASString GetInternedString(unsigned __int64);
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetActivationInstanceTraits(const Scaleform::GFx::AS3::Abc::MbiInd);
    void RegisterLoadedClass(const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits> &);
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const;
    Scaleform::GFx::AS3::VM & GetVM() const;
protected:
    void Clear();
    void AddClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::ClassTraits::Traits *);
    void RemoveClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void RemoveClassTraitValue(Scaleform::GFx::AS3::ClassTraits::Traits *);
    void UnregisterUserDefinedClassTraits();
private:
    Scaleform::GFx::AS3::VM & VMRef;  // 0x28
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> AppDomain;  // 0x30
    Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340> IntNamespaces;  // 0x38
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340, Scaleform::ArrayDefaultPolicy> IntNamespaceSets;  // 0x40
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>, 340, Scaleform::ArrayDefaultPolicy> IntStrings;  // 0x58
    Scaleform::HashLH<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd>, 340, Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >, Scaleform::HashNode<Scaleform::GFx::AS3::Abc::MbiInd, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::Abc::MbiInd> >::NodeHashF> > ActivationTraitsCache;  // 0x70
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>, 340, Scaleform::ArrayDefaultPolicy> LoadedClasses;  // 0x78
    Scaleform::HashSetUncachedLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, 340> ASStringNodeSet;  // 0x90
};

struct MethodInfo {
    MethodInfo();
    unsigned __int64 MaxOpStackSize;  // 0x0
    Scaleform::ArrayLH_POD<unsigned __int64, 338, Scaleform::ArrayDefaultPolicy> OpCode;  // 0x8
    Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception Exception;  // 0x20
};

class VMAbcFile : public Scaleform::GFx::AS3::VMFile {
public:
    typedef Scaleform::HashSetLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> > > > TGlobalObjectScriptSet;
    typedef Scaleform::HashLH<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long>, 340, Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >, Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >::NodeHashF> > TFunctionTraitsCache;
private:
    virtual bool HasFinalize_GC() const;
public:
    VMAbcFile(Scaleform::GFx::AS3::VM &, const Scaleform::Ptr<Scaleform::GFx::AS3::Abc::File> &, Scaleform::GFx::AS3::VMAppDomain &);
    virtual ~VMAbcFile();
    Scaleform::GFx::AS3::Value GetDetailValue(const Scaleform::GFx::AS3::Abc::ValueDetail &);
    Scaleform::GFx::AS3::InstanceTraits::Function & GetFunctionInstanceTraits(Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript &, unsigned long);
    virtual const Scaleform::GFx::AS3::Abc::Multiname & GetMultiname(unsigned __int64) const;
    const Scaleform::GFx::AS3::Abc::File & GetAbcFile() const;
    const Scaleform::GFx::AS3::Abc::ConstPool & GetConstPool() const;
    const Scaleform::GFx::AS3::Abc::MethodTable & GetMethods() const;
    const Scaleform::GFx::AS3::Abc::ClassTable & GetClasses() const;
    const Scaleform::GFx::AS3::Abc::MetadataTable & GetMetadata() const;
    const Scaleform::GFx::AS3::Abc::TraitTable & GetTraits() const;
    const Scaleform::GFx::AS3::Abc::MethodBodyTable & GetMethodBody() const;
    const Scaleform::GFx::AS3::Abc::MethodInfo & GetMethodInfo(Scaleform::GFx::AS3::Abc::MiInd) const;
    Scaleform::GFx::AS3::Abc::MbiInd GetMethodBodyInfoInd(Scaleform::GFx::AS3::Abc::MiInd) const;
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & GetMethodBodyInfo(Scaleform::GFx::AS3::Abc::MiInd) const;
    const Scaleform::ArrayLH_POD<unsigned __int64, 338, Scaleform::ArrayDefaultPolicy> & GetOpCode(const Scaleform::GFx::AS3::CallFrame &);
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception & GetException(Scaleform::GFx::AS3::Abc::MbiInd) const;
    const Scaleform::HashSetLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> > > > & GetGOScripts() const;
private:
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64) const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(const Scaleform::GFx::AS3::Abc::Multiname &) const;
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::NamespaceSet> MakeInternedNamespaceSet(unsigned __int64);
    virtual Scaleform::Pickable<Scaleform::GFx::AS3::InstanceTraits::Traits> MakeActivationInstanceTraits(const Scaleform::GFx::AS3::Abc::MbiInd);
    virtual Scaleform::GFx::ASString MakeInternedString(unsigned __int64) const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void Finalize_GC();
    bool RegisterUserDefinedClassTraits();
    bool RegisterScrips(bool);
    Scaleform::GFx::AS3::CheckResult Load(bool);
public:
    void UnRegister();
private:
    Scaleform::GFx::AS3::VMAbcFile & operator=(const Scaleform::GFx::AS3::VMAbcFile &);
    Scaleform::Ptr<Scaleform::GFx::AS3::Abc::File> File;  // 0x98
    Scaleform::HashSetLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> >, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> >, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::GASRefCountBase> > > > AbsObjects;  // 0xa0
    Scaleform::HashSetLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> >, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript>, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript> > > > GlobalObjects;  // 0xa8
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 340, Scaleform::ArrayDefaultPolicy> Children;  // 0xb0
    Scaleform::HashLH<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long>, 340, Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >, Scaleform::HashNode<unsigned long, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function>, Scaleform::FixedSizeHash<unsigned long> >::NodeHashF> > FunctionTraitsCache;  // 0xc8
    Scaleform::ArrayLH<Scaleform::GFx::AS3::MethodInfo, 340, Scaleform::ArrayDefaultPolicy> MethodInfoArray;  // 0xd0
};

class CallFrame : public Scaleform::NewOverrideBase<330> {
public:
    CallFrame(Scaleform::MemoryHeap *);
    CallFrame(const Scaleform::GFx::AS3::CallFrame &);
    CallFrame(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::Abc::MbiInd, bool, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, const Scaleform::GFx::AS3::Traits &);
    Scaleform::GFx::AS3::CallFrame & operator=(const Scaleform::GFx::AS3::CallFrame &);
    ~CallFrame();
    Scaleform::GFx::AS3::Abc::MbiInd GetMethodBodyInd() const;
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo & GetMethodBodyInfo() const;
    const Scaleform::GFx::AS3::Abc::MethodBodyInfo::Exception & GetException() const;
    const Scaleform::GFx::AS3::Abc::Multiname & GetReturnType() const;
    const Scaleform::ArrayLH_POD<unsigned __int64, 338, Scaleform::ArrayDefaultPolicy> & GetCode() const;
    const unsigned __int64 * GetCP() const;
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetSavedScope() const;
    Scaleform::GFx::AS3::Value & GetRegister(unsigned __int64) const;
    const Scaleform::GFx::AS3::Value & GetThis() const;
    unsigned __int64 GetScopeStackBaseInd() const;
    bool NeedToDiscardResult() const;
    const Scaleform::GFx::AS3::Traits & GetOriginationTraits() const;
    Scaleform::GFx::AS3::VM & GetVM() const;
    Scaleform::GFx::AS3::VMAbcFile & GetFile() const;
    const Scaleform::GFx::AS3::Value & GetInvoker() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace * GetDefXMLNamespace() const;
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript * GetGlobalObject() const;
    void ClearOpStack();
    void ClearScopeStack();
    void SetACopy();
private:
    void SetCP(const unsigned __int64 *);
    void SetRegister(unsigned __int64, const Scaleform::GFx::AS3::Value &);
    void SetRegisterPickUnsafe(unsigned __int64, Scaleform::GFx::AS3::Value &);
    void SwapRegister(unsigned __int64, Scaleform::GFx::AS3::Value &);
    void SetupRegisters(const Scaleform::GFx::AS3::Abc::MethodInfo &, const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    bool DiscardResult;  // 0x0
    bool ACopy;  // 0x1
    unsigned __int64 ScopeStackBaseInd;  // 0x8
    const unsigned __int64 * CP;  // 0x10
    Scaleform::GFx::AS3::ValueRegisterFile * pRegisterFile;  // 0x18
    Scaleform::MemoryHeap * pHeap;  // 0x20
    Scaleform::GFx::AS3::VMAbcFile * pFile;  // 0x28
    Scaleform::GFx::AS3::Abc::MbiInd MBIIndex;  // 0x30
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> * pSavedScope;  // 0x38
    const Scaleform::GFx::AS3::Traits * OriginationTraits;  // 0x40
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> * pScopeStack;  // 0x48
    Scaleform::GFx::AS3::Value * PrevInitialStackPos;  // 0x50
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> DefXMLNamespace;  // 0x58
    Scaleform::GFx::AS3::Value * PrevFirstStackPos;  // 0x60
    Scaleform::GFx::AS3::Value Invoker;  // 0x68
};

class FileLoader {
public:
    virtual ~FileLoader();
    virtual unsigned __int64 GetSize() const = 0;
    virtual const Scaleform::Ptr<Scaleform::GFx::AS3::Abc::File> & GetFile(unsigned __int64) = 0;
    virtual const Scaleform::GFx::AS3::Abc::File * GetFile(const Scaleform::GFx::ASString &) = 0;
    virtual void AddFile(Scaleform::Ptr<Scaleform::GFx::AS3::Abc::File> &) = 0;
};

class XMLSupport : public Scaleform::GFx::AS3::GASRefCountBase {
public:
    virtual Scaleform::GFx::AS3::CheckResult EqualsXML(bool &, Scaleform::GFx::AS3::Instances::fl::XML &, Scaleform::GFx::AS3::Instances::fl::XML &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsXML(bool &, bool &, Scaleform::GFx::AS3::Instances::fl::XML &, const Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsXMLList(bool &, Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Value &) const;
    virtual Scaleform::GFx::AS3::CheckResult EqualsQName(bool &, Scaleform::GFx::AS3::Instances::fl::QName &, Scaleform::GFx::AS3::Instances::fl::QName &) const;
    virtual bool Add(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &, Scaleform::GFx::AS3::Object &) const;
    virtual Scaleform::GFx::AS3::CheckResult ToXMLString(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &) const;
    virtual void DescribeType(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &, const Scaleform::GFx::AS3::Value &) const;
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraitsXML() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits * GetITraitsXML() const;
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraitsXMLList() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits * GetITraitsXMLList() const;
protected:
    XMLSupport(Scaleform::GFx::AS3::VM &, bool);
public:
    virtual ~XMLSupport();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    bool IsEnabled() const;
private:
    bool Enabled;  // 0x28
};

class VMAppDomain : public Scaleform::GFx::AS3::GASRefCountBase {
public:
    VMAppDomain(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::VMAppDomain *);
    virtual ~VMAppDomain();
    void AddChild(Scaleform::GFx::AS3::VMAppDomain &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> AddNewChild(Scaleform::GFx::AS3::VM &);
    Scaleform::GFx::AS3::VMAppDomain * GetParent() const;
    bool RemoveChild(Scaleform::GFx::AS3::VMAppDomain &);
    Scaleform::GFx::AS3::ClassTraits::Traits ** GetClassTrait(const Scaleform::GFx::AS3::Multiname &);
    Scaleform::GFx::AS3::ClassTraits::Traits ** GetClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    Scaleform::GFx::AS3::ClassTraits::Traits ** GetClassTraitNoParent(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void AddClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::ClassTraits::Traits *);
    void SetClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::ClassTraits::Traits *);
    void RemoveClassTrait(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void RemoveClassTraitValue(Scaleform::GFx::AS3::ClassTraits::Traits *);
    void GetMultinames(Scaleform::Array<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2, Scaleform::ArrayDefaultPolicy> &) const;
    bool IsEmpty() const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    static void SetEnabled(bool);
    static bool IsEnabled();
private:
    static bool Enabled;
    Scaleform::GFx::AS3::VMAppDomain * ParentDomain;  // 0x28
    Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *, 329> ClassTraitsSet;  // 0x30
    Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329, Scaleform::ArrayDefaultPolicy> ChildDomains;  // 0x40
};

class VM : public Scaleform::NewOverrideBase<329> {
public:
    enum ErrorID {
        eOutOfMemoryError = 1000,
        eNotImplementedError,
        eInvalidPrecisionError,
        eInvalidRadixError,
        eInvokeOnIncompatibleObjectError,
        eArrayIndexNotIntegerError,
        eCallOfNonFunctionError,
        eConstructOfNonFunctionError,
        eAmbiguousBindingError,
        eConvertNullToObjectError,
        eConvertUndefinedToObjectError,
        eIllegalOpcodeError,
        eLastInstExceedsCodeSizeError,
        eFindVarWithNoScopeError,
        eClassNotFoundError,
        eIllegalSetDxns,
        eDescendentsError,
        eScopeStackOverflowError,
        eScopeStackUnderflowError,
        eGetScopeObjectBoundsError,
        eCannotFallOffMethodError,
        eInvalidBranchTargetError,
        eIllegalVoidError,
        eStackOverflowError,
        eStackUnderflowError,
        eInvalidRegisterError,
        eSlotExceedsCountError,
        eMethodInfoExceedsCountError,
        eDispIdExceedsCountError,
        eDispIdUndefinedError,
        eStackDepthUnbalancedError,
        eScopeDepthUnbalancedError,
        eCpoolIndexRangeError,
        eCpoolEntryWrongTypeError,
        eCheckTypeFailedError,
        eIllegalSuperCallError,
        eCannotAssignToMethodError = 0x40d,
        eRedefinedError,
        eCannotVerifyUntilReferencedError,
        eCantUseInstanceofOnNonObjectError,
        eIsTypeMustBeClassError,
        eInvalidMagicError,
        eInvalidCodeLengthError,
        eInvalidMethodInfoFlagsError,
        eUnsupportedTraitsKindError,
        eMethodInfoOrderError,
        eMissingEntryPointError,
        ePrototypeTypeError = 0x419,
        eConvertToPrimitiveError,
        eIllegalEarlyBindingError,
        eInvalidURIError,
        eIllegalOverrideError,
        eIllegalExceptionHandlerError,
        eWriteSealedError = 0x420,
        eIllegalSlotError,
        eIllegalOperandTypeError,
        eClassInfoOrderError,
        eClassInfoExceedsCountError,
        eNumberOutOfRangeError,
        eWrongArgumentCountError = 0x427,
        eCannotCallMethodAsConstructor,
        eUndefinedVarError,
        eFunctionConstructorError,
        eIllegalNativeMethodBodyError,
        eCannotMergeTypesError,
        eReadSealedError,
        ePropertyNotFoundError = 0x42d,
        eCallNotFoundError,
        eAlreadyBoundError,
        eZeroDispIdError,
        eDuplicateDispIdError,
        eConstWriteError,
        eMathNotFunctionError,
        eMathNotConstructorError,
        eWriteOnlyError,
        eIllegalOpMultinameError,
        eIllegalNativeMethodError,
        eIllegalNamespaceError,
        eReadSealedErrorNs,
        eNoDefaultNamespaceError,
        eXMLPrefixNotBound,
        eXMLBadQName,
        eXMLUnterminatedElementTag,
        eXMLOnlyWorksWithOneItemLists,
        eXMLAssignmentToIndexedXMLNotAllowed,
        eXMLMarkupMustBeWellFormed,
        eXMLAssigmentOneItemLists,
        eXMLMalformedElement,
        eXMLUnterminatedCData,
        eXMLUnterminatedXMLDecl,
        eXMLUnterminatedDocTypeDecl,
        eXMLUnterminatedComment,
        eXMLUnterminatedAttribute,
        eXMLUnterminatedElement,
        eXMLUnterminatedProcessingInstruction,
        eXMLNamespaceWithPrefixAndNoURI,
        eRegExpFlagsArgumentError = 0x44c,
        eNoScopeError,
        eIllegalDefaultValue,
        eCannotExtendFinalClass,
        eXMLDuplicateAttribute,
        eCorruptABCError = 0x453,
        eInvalidBaseClassError,
        eDanglingFunctionError,
        eCannotExtendError,
        eCannotImplementError,
        eCoerceArgumentCountError,
        eInvalidNewActivationError,
        eNoGlobalScopeError,
        eNotConstructorError,
        eApplyError,
        eXMLInvalidName,
        eXMLIllegalCyclicalLoop,
        eDeleteTypeError,
        eDeleteSealedError,
        eDuplicateMethodBodyError,
        eIllegalInterfaceMethodBodyError,
        eFilterError,
        eInvalidHasNextError,
        eOutOfRangeError,
        eVectorFixedError,
        eTypeAppOfNonParamType,
        eWrongTypeArgCountError,
        eFileOpenError = 0x5dc,
        eFileWriteError,
        eScriptTimeoutError,
        eScriptTerminatedError,
        eEndOfFileError,
        eStringIndexOutOfBoundsError,
        eInvalidRangeError,
        eNullArgumentError,
        eInvalidArgumentError,
        eShellCompressedDataError,
        eArrayFilterNonNullObjectError,
        eParamRangeError = 0x7d6,
        eNullPointerError,
        eInvalidEnumError,
        eArgumentError = 0x7df,
        eAddObjectItselfError = 0x7e8,
        eMustBeChildError,
        eMustBeNonNegative = 0x7eb,
        eEOFError = 0x7ee,
        eCompressedDataError = 0x80a,
        eIllegalOperationError = 0x81d,
        eProxyGetPropertyError = 0x828,
        eProxySetPropertyError,
        eProxyCallPropertyError,
        eProxyHasPropertyError,
        eProxyDeletePropertyError,
        eProxyGetDescendantsError,
        eProxyNextNameIndexError = 0x839,
        eProxyNextNameError,
        eProxyNextValueError,
        eSceneNotFound,
        eFrameLabelNotFoundInScene,
        eSWFHasInvalidData = 0x858,
    };
    enum State {
        sExecute,
        sStepInto,
        sReturn,
    };
    class ResourceGuard {
    public:
        ResourceGuard(Scaleform::GFx::AS3::VM &, unsigned short, unsigned short);
        ~ResourceGuard();
        unsigned __int64 GetScopeStackBaseInd() const;
    private:
        Scaleform::GFx::AS3::VM::ResourceGuard & operator=(const Scaleform::GFx::AS3::VM::ResourceGuard &);
        const unsigned short RegNum;  // 0x0
        unsigned __int64 ScopeStackBaseInd;  // 0x8
        Scaleform::GFx::AS3::VM & VMRef;  // 0x10
        Scaleform::GFx::AS3::Value * PrevFirstStackPos;  // 0x18
        Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> DefXMLNamespace;  // 0x20
    };
    class Error {
    public:
        Error(Scaleform::GFx::AS3::VM::ErrorID, Scaleform::GFx::AS3::VM &);
        const Scaleform::GFx::ASString & GetMessageA() const;
        Scaleform::GFx::AS3::VM::ErrorID GetErrorID() const;
    private:
        Scaleform::GFx::AS3::VM::ErrorID ID;  // 0x0
        Scaleform::GFx::ASString Message;  // 0x8
    };
    class GCGuard {
    public:
        GCGuard(Scaleform::GFx::AS3::ASRefCountCollector &);
        ~GCGuard();
        Scaleform::GFx::AS3::ASRefCountCollector & GetGC() const;
        void ForceCollect();
    private:
        Scaleform::GFx::AS3::VM::GCGuard & operator=(const Scaleform::GFx::AS3::VM::GCGuard &);
        Scaleform::GFx::AS3::ASRefCountCollector & GC;  // 0x0
    };
    typedef Scaleform::GFx::AS3::ValueStack OpStackType;
    typedef Scaleform::ArrayPagedCC<Scaleform::GFx::AS3::CallFrame, 6, 64, 329> CallStackType;
    virtual ~VM();
    VM(Scaleform::GFx::AS3::FlashUI &, Scaleform::GFx::AS3::StringManager &, Scaleform::GFx::AS3::ASRefCountCollector &);
    bool CheckObject(const Scaleform::GFx::AS3::Value &);
    static void exec_nop();
    int exec_throw(const unsigned __int64 *, Scaleform::GFx::AS3::CallFrame &);
    void exec_getsuper(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_setsuper(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_dxns(Scaleform::GFx::AS3::CallFrame &, unsigned long);
    void exec_dxnslate();
    void exec_kill(unsigned long);
    int exec_ifnlt(long);
    int exec_ifnlt_ti(long);
    int exec_ifnlt_td(long);
    int exec_ifnle(long);
    int exec_ifnle_ti(long);
    int exec_ifnle_td(long);
    int exec_ifngt(long);
    int exec_ifngt_ti(long);
    int exec_ifngt_td(long);
    int exec_ifnge(long);
    int exec_ifnge_ti(long);
    int exec_ifnge_td(long);
    static int exec_jump(long);
    int exec_iftrue(long);
    int exec_iftrue_tb(long);
    int exec_iffalse(long);
    int exec_iffalse_tb(long);
    int exec_ifeq(long);
    int exec_ifeq_ti(long);
    int exec_ifeq_td(long);
    int exec_ifne(long);
    int exec_ifne_ti(long);
    int exec_ifne_td(long);
    int exec_iflt(long);
    int exec_iflt_ti(long);
    int exec_iflt_td(long);
    int exec_ifle(long);
    int exec_ifle_ti(long);
    int exec_ifle_td(long);
    int exec_ifgt(long);
    int exec_ifgt_ti(long);
    int exec_ifgt_td(long);
    int exec_ifge(long);
    int exec_ifge_ti(long);
    int exec_ifge_td(long);
    int exec_ifstricteq(long);
    int exec_ifstrictne(long);
    int exec_lookupswitch();
    void exec_pushwith();
    void exec_popscope();
    void exec_nextname();
    void exec_hasnext();
    void exec_pushnull();
    void exec_pushundefined();
    void exec_nextvalue();
    void exec_pushbyte(unsigned char);
    void exec_pushshort(long);
    void exec_pushtrue();
    void exec_pushfalse();
    void exec_pushnan();
    void exec_pop();
    void exec_dup();
    void exec_pop_nrc();
    void exec_dup_nrc();
    void exec_swap();
    void exec_pushstring(Scaleform::GFx::AS3::VMFile &, const unsigned __int64);
    void exec_pushint(long);
    void exec_pushuint(unsigned long);
    void exec_pushdouble(double);
    void exec_pushscope();
    void exec_pushnamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void exec_hasnext2(unsigned long, unsigned long);
    static void exec_lf64();
    static void exec_si8();
    static void exec_si16();
    static void exec_si32();
    static void exec_sf32();
    static void exec_sf64();
    void exec_newfunction(const Scaleform::GFx::AS3::CallFrame &, unsigned long);
    void exec_call(unsigned long);
    void exec_callobject(unsigned long);
    void exec_construct(unsigned long);
    void exec_callmethod(unsigned long, unsigned long);
    void exec_callsupermethod(const Scaleform::GFx::AS3::Traits &, unsigned long, unsigned long);
    void exec_callgetter(unsigned long, unsigned long);
    void exec_callsupergetter(const Scaleform::GFx::AS3::Traits &, unsigned long, unsigned long);
    void exec_callstatic(Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::Abc::MiInd, unsigned long);
    void exec_callsuper(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    void exec_callproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    void exec_returnvoid();
    void exec_returnvalue();
    void exec_constructsuper(const Scaleform::GFx::AS3::Traits &, unsigned long);
    void exec_constructprop(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    void exec_callproplex(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    void exec_callsupervoid(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    void exec_callpropvoid(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, unsigned long);
    static void exec_sxi1();
    static void exec_sxi8();
    static void exec_sxi16();
    void exec_applytype(unsigned long);
    void exec_newobject(unsigned long);
    void exec_newarray(unsigned long);
    void exec_newactivation(const Scaleform::GFx::AS3::CallFrame &);
    void exec_newclass(Scaleform::GFx::AS3::VMAbcFile &, unsigned long);
    void exec_getdescendants(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_newcatch(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo &);
    void exec_findpropstrict(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void exec_findproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::AS3::Instances::fl::GlobalObject &);
    void exec_getlex(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &);
    void exec_setproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_getlocal(unsigned long);
    void exec_setlocal(unsigned long);
    void exec_getglobalscope();
    void exec_getscopeobject(unsigned long);
    void exec_getproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_getouterscope(Scaleform::GFx::AS3::CallFrame &, unsigned long);
    void exec_initproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_deleteproperty(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_getslot(unsigned long);
    void exec_setslot(unsigned long);
    void exec_getglobalslot(unsigned long);
    void exec_setglobalslot(unsigned long);
    void exec_convert_s();
    void exec_esc_xelem();
    void exec_esc_xattr();
    void exec_convert_i();
    void exec_convert_u();
    void exec_convert_d();
    void exec_convert_b();
    void exec_convert_o();
    void exec_checkfilter();
    void exec_coerce(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_coerce_a();
    void exec_coerce_s();
    void exec_astype(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_astypelate();
    void exec_typeof();
    void exec_not();
    void exec_not_tb();
    void exec_bitnot();
    void exec_modulo();
    void exec_lshift();
    void exec_rshift();
    void exec_urshift();
    void exec_bitand();
    void exec_bitor();
    void exec_bitxor();
    void exec_equals();
    void exec_strictequals();
    void exec_lessthan();
    void exec_lessequals();
    void exec_greaterthan();
    void exec_greaterequals();
    void exec_instanceof();
    void exec_istype(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    void exec_istypelate();
    void exec_in();
    void exec_getabsobject(unsigned __int64);
    void exec_getabsslot(unsigned __int64);
    void exec_setabsslot(unsigned __int64);
    void exec_initabsslot(unsigned __int64);
    void exec_increment();
    void exec_increment_i();
    void exec_increment_ti();
    void exec_increment_tu();
    void exec_decrement();
    void exec_decrement_i();
    void exec_decrement_ti();
    void exec_decrement_tu();
    void exec_inclocal(unsigned long);
    void exec_inclocal_i(unsigned long);
    void exec_inclocal_ti(unsigned long);
    void exec_inclocal_tu(unsigned long);
    void exec_declocal(unsigned long);
    void exec_declocal_i(unsigned long);
    void exec_declocal_ti(unsigned long);
    void exec_declocal_tu(unsigned long);
    void exec_negate();
    void exec_negate_i();
    void exec_negate_ti();
    void exec_negate_td();
    void exec_add();
    void exec_add_d();
    void exec_add_i();
    void exec_add_ti();
    void exec_add_td();
    void exec_subtract();
    void exec_subtract_i();
    void exec_subtract_ti();
    void exec_subtract_td();
    void exec_multiply();
    void exec_multiply_i();
    void exec_multiply_ti();
    void exec_multiply_td();
    void exec_divide();
    void exec_divide_td();
    void exec_getlocal0();
    void exec_getlocal1();
    void exec_getlocal2();
    void exec_getlocal3();
    void exec_setlocal0();
    void exec_setlocal1();
    void exec_setlocal2();
    void exec_setlocal3();
    void exec_debug();
    void exec_debugline(Scaleform::GFx::AS3::CallFrame &, unsigned long);
    void exec_debugfile(Scaleform::GFx::AS3::CallFrame &, unsigned long);
    void aot_throw();
    void aot_dxns(Scaleform::GFx::AS3::VM::ResourceGuard &, Scaleform::GFx::AS3::Instances::fl::Namespace &);
    void aot_newclass(Scaleform::GFx::AS3::Class &);
    Scaleform::GFx::AS3::Value aot_pop();
    long aot_popint();
    void aot_pushop(const Scaleform::GFx::AS3::Value &);
    void aot_pushop(Scaleform::GFx::AS3::Class &);
    void aot_pushop(Scaleform::GFx::AS3::Object &);
    void aot_setop(const Scaleform::GFx::AS3::Value &);
    void aot_setop(Scaleform::GFx::AS3::Class &);
    void aot_setop(Scaleform::GFx::AS3::Object &);
    void aot_setlocal(unsigned long, const Scaleform::GFx::AS3::Value &);
    void aot_getarg(const Scaleform::GFx::AS3::Value &);
    bool aot_nlt();
    bool aot_nlt_ti();
    bool aot_nlt_td();
    bool aot_nle();
    bool aot_nle_ti();
    bool aot_nle_td();
    bool aot_ngt();
    bool aot_ngt_ti();
    bool aot_ngt_td();
    bool aot_nge();
    bool aot_nge_ti();
    bool aot_nge_td();
    bool aot_true();
    bool aot_true_tb();
    bool aot_false();
    bool aot_false_tb();
    bool aot_eq();
    bool aot_eq_ti();
    bool aot_eq_td();
    bool aot_ne();
    bool aot_ne_ti();
    bool aot_ne_td();
    bool aot_lt();
    bool aot_lt_ti();
    bool aot_lt_td();
    bool aot_le();
    bool aot_le_ti();
    bool aot_le_td();
    bool aot_gt();
    bool aot_gt_ti();
    bool aot_gt_td();
    bool aot_ge();
    bool aot_ge_ti();
    bool aot_ge_td();
    bool aot_stricteq();
    bool aot_strictne();
    void aot_getglobalslot(Scaleform::GFx::AS3::Instances::fl::GlobalObject &, unsigned long);
    void aot_setglobalslot(Scaleform::GFx::AS3::Instances::fl::GlobalObject &, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> LoadFile(const Scaleform::Ptr<Scaleform::GFx::AS3::Abc::File> &, Scaleform::GFx::AS3::VMAppDomain &, bool);
    const Scaleform::GFx::AS3::ClassTraits::Traits * GetRegisteredClassTraits(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::VMAppDomain &);
    const Scaleform::GFx::AS3::ClassTraits::Traits * GetRegisteredClassTraits(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::VMAppDomain &);
    const Scaleform::GFx::AS3::ClassTraits::Traits * Resolve2ClassTraits(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    const Scaleform::GFx::AS3::ClassTraits::Traits * Resolve2ClassTraits(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::VMAppDomain &);
    const Scaleform::GFx::AS3::ClassTraits::Traits * Resolve2ClassTraits(const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::VMAppDomain &);
    const Scaleform::GFx::AS3::ClassTraits::Traits * Resolve2ClassTraits(const Scaleform::GFx::AS3::TypeInfo &, Scaleform::GFx::AS3::VMAppDomain &);
private:
    void RegisterClassTraits(Scaleform::GFx::AS3::ClassTraits::Traits &, Scaleform::GFx::AS3::VMAppDomain &);
public:
    void RegisterClassTraits(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::ClassTraits::Traits &, Scaleform::GFx::AS3::VMAppDomain &);
    void RegisterGlobalObject(Scaleform::GFx::AS3::Instances::fl::GlobalObject &);
    void UnregisterGlobalObject(Scaleform::GFx::AS3::Instances::fl::GlobalObject &);
    bool IsOfType(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsOfType(const Scaleform::GFx::AS3::Value &, const char *, Scaleform::GFx::AS3::VMAppDomain &);
private:
    int ExecuteCode(unsigned int);
    bool HasFinished() const;
    void AddFrame(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::Abc::MbiInd, const Scaleform::GFx::AS3::Value &, int, const Scaleform::GFx::AS3::Value *, bool, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, const Scaleform::GFx::AS3::Traits &);
public:
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Object> MakeObject() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Array> MakeArray() const;
private:
    Scaleform::GFx::AS3::ClassTraits::Traits * GetClassTraits(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, Scaleform::GFx::AS3::VMAppDomain &);
public:
    const Scaleform::GFx::AS3::ClassTraits::Traits & GetClassTraits(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::Traits & GetValueTraits(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::AS3::StringManager & GetStringManager() const;
    Scaleform::GFx::ASString AsString(const Scaleform::GFx::AS3::Value &);
    const Scaleform::GFx::AS3::ValueStack & GetOpStack() const;
    unsigned __int64 GetScopeStackBaseInd() const;
    unsigned __int64 GetOpStackBaseInd() const;
    const Scaleform::GFx::AS3::CallFrame & GetCurrCallFrame() const;
    const Scaleform::GFx::AS3::Value & GetThis() const;
    const Scaleform::ArrayPagedCC<Scaleform::GFx::AS3::CallFrame, 6, 64, 329> & GetCallStack() const;
    bool IsInitialized() const;
    void GetStackTraceASString(Scaleform::GFx::ASString &, const char *) const;
    void GetCodeFileName(Scaleform::GFx::ASString &) const;
    Scaleform::GFx::ASString describeTypeEx(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::GFx::ASString GetASString(const Scaleform::String &) const;
    Scaleform::GFx::ASString GetASString(const char *, unsigned __int64) const;
    Scaleform::GFx::ASString GetASString(const char *) const;
private:
    Scaleform::GFx::AS3::ValueRegisterFile & GetRegisters();
public:
    const Scaleform::GFx::AS3::ValueRegisterFile & GetRegisters() const;
private:
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetScopeStack();
public:
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> & GetScopeStack() const;
private:
    Scaleform::GFx::AS3::Value & GetRegister(Scaleform::GFx::AS3::AbsoluteIndex);
public:
    const Scaleform::GFx::AS3::Value & GetRegister(Scaleform::GFx::AS3::AbsoluteIndex) const;
private:
    void SetRegister(Scaleform::GFx::AS3::AbsoluteIndex, const Scaleform::GFx::AS3::Value &);
    void SetRegisterPick(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    void SetRegisterPickUnsafe(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
    void SwapRegister(Scaleform::GFx::AS3::AbsoluteIndex, Scaleform::GFx::AS3::Value &);
public:
    Scaleform::GFx::AS3::FlashUI & GetUI() const;
    Scaleform::GFx::AS3::ASRefCountCollector & GetGC() const;
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl::GlobalObject *, 2, Scaleform::ArrayDefaultPolicy> & GetGlobalObjects() const;
    Scaleform::MemoryHeap * GetMemoryHeap() const;
    bool IsInAS3VMDestructor() const;
    bool IsClassClass(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsObject(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::Classes::ClassClass & GetClassClass() const;
    const Scaleform::GFx::AS3::ClassTraits::ClassClass & GetClassTraitsClassClass() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsClass() const;
    Scaleform::GFx::AS3::Classes::fl::Object & GetClassObject() const;
    Scaleform::GFx::AS3::ClassTraits::fl::Object & GetClassTraitsObject() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsObject() const;
    Scaleform::GFx::AS3::Classes::fl::Namespace & GetClassNamespace() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Namespace & GetClassTraitsNamespace() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsNamespace() const;
    Scaleform::GFx::AS3::Classes::Function & GetClassFunction() const;
    const Scaleform::GFx::AS3::ClassTraits::Function & GetClassTraitsFunction() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsFunction() const;
    Scaleform::GFx::AS3::Classes::fl::Boolean & GetClassBoolean() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Boolean & GetClassTraitsBoolean() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsBoolean() const;
    Scaleform::GFx::AS3::Classes::fl::Number & GetClassNumber() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Number & GetClassTraitsNumber() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsNumber() const;
    Scaleform::GFx::AS3::Classes::fl::int_ & GetClassSInt() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::int_ & GetClassTraitsSInt() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsSInt() const;
    Scaleform::GFx::AS3::Classes::fl::uint & GetClassUInt() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::uint & GetClassTraitsUInt() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsUInt() const;
    Scaleform::GFx::AS3::Classes::fl::String & GetClassString() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::String & GetClassTraitsString() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsString() const;
    Scaleform::GFx::AS3::Classes::fl::Array & GetClassArray() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Array & GetClassTraitsArray() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsArray() const;
    Scaleform::GFx::AS3::Classes::fl::QName & GetClassQName() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::QName & GetClassTraitsQName() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Catch & GetClassTraitsCatch() const;
    Scaleform::GFx::AS3::Classes::fl_vec::Vector & GetClassVector() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector & GetClassTraitsVector() const;
    Scaleform::GFx::AS3::Classes::fl_vec::Vector_int & GetClassVectorSInt() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int & GetClassTraitsVectorSInt() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsVectorSInt() const;
    Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint & GetClassVectorUInt() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint & GetClassTraitsVectorUInt() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsVectorUInt() const;
    Scaleform::GFx::AS3::Classes::fl_vec::Vector_double & GetClassVectorNumber() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double & GetClassTraitsVectorNumber() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsVectorNumber() const;
    Scaleform::GFx::AS3::Classes::fl_vec::Vector_String & GetClassVectorString() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String & GetClassTraitsVectorString() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsVectorString() const;
    const Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain & GetClassApplicationDomain() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsApplicationDomain() const;
    const Scaleform::GFx::AS3::ClassTraits::fl::Domain & GetClassDomain() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsDomain() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsNull() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetITraitsVoid() const;
    bool IsFixedNumType(const Scaleform::GFx::AS3::Traits &) const;
    bool IsFixedNumType(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsFixedNumType(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    bool IsNumericType(const Scaleform::GFx::AS3::Traits &) const;
    bool IsNumericType(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsNumericType(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    bool IsPrimitiveType(const Scaleform::GFx::AS3::Traits &) const;
    bool IsPrimitiveType(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsPrimitiveType(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    bool IsVMCachedType(const Scaleform::GFx::AS3::Traits &) const;
    bool IsVMCachedType(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    bool IsVMCachedType(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
private:
    Scaleform::GFx::AS3::Value GetDefaultValue(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::Multiname &);
    Scaleform::GFx::AS3::Value GetDefaultValue(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetFunctReturnType(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::VMAppDomain &);
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetFunctReturnType(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VMAppDomain &);
public:
    void Throw(const Scaleform::GFx::AS3::Value &);
    void OutputError(const Scaleform::GFx::AS3::Value &);
    void ThrowError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowEvalError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowRangeError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowReferenceError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowSecurityError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowSyntaxError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowTypeError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowURIError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowVerifyError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowUninitializedError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowArgumentError(const Scaleform::GFx::AS3::VM::Error &);
    void ThrowMemoryError(const Scaleform::GFx::AS3::VM::Error &);
    bool IsException() const;
    const Scaleform::GFx::AS3::Value & GetExceptionValue() const;
    void IgnoreException();
    void OutputAndIgnoreException();
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(const Scaleform::GFx::AS3::AOT::NamespaceInfo &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(const Scaleform::GFx::AS3::Abc::NamespaceInfo &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::StringDataPtr &) const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const char *) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(const Scaleform::GFx::AS3::Abc::NamespaceInfo &) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::StringDataPtr &) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind, const char *) const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetPublicNamespace() const;
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakePublicNamespace() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetAS3Namespace() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetVectorNamespace() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetProxyNamespace() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetXMLNamespace() const;
    Scaleform::GFx::AS3::Instances::fl::Namespace * GetDefXMLNamespace() const;
    void SetDefXMLNamespace(const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> &);
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript * GetGlobalObject() const;
    Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP & GetGlobalObjectCPP();
    const Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP & GetGlobalObjectCPP() const;
    Scaleform::GFx::AS3::Class * GetClass(const Scaleform::StringDataPtr &, Scaleform::GFx::AS3::VMAppDomain &);
    bool GetClassUnsafe(const Scaleform::StringDataPtr &, Scaleform::GFx::AS3::VMAppDomain &, Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::CheckResult CreateObject(const char *, Scaleform::GFx::AS3::VMAppDomain &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::CheckResult ConstructBuiltinValue(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::TypeInfo &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::CheckResult ConstructBuiltinValue(Scaleform::GFx::AS3::Value &, const char *, unsigned int, const Scaleform::GFx::AS3::Value *);
    void RegisterClassInfoTable(const Scaleform::GFx::AS3::ClassInfo **);
private:
    bool Construct(const char *, Scaleform::GFx::AS3::VMAppDomain &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    Scaleform::GFx::AS3::CheckResult constructBuiltinObject(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Object> &, const char *, unsigned int, const Scaleform::GFx::AS3::Value *);
    void ThrowErrorInternal(const Scaleform::GFx::AS3::VM::Error &, const Scaleform::GFx::AS3::TypeInfo &);
    const Scaleform::GFx::AS3::Value & GetGlobalObjectCPPValue() const;
    Scaleform::GFx::ASStringNode * CreateConstStringNode(const char *);
    bool IsInInitializer() const;
    void EnterInitializer();
    void LeaveInitializer();
    bool ProcessException(const unsigned __int64 *&, Scaleform::GFx::AS3::CallFrame &, Scaleform::GFx::AS3::VM::State &);
    bool NeedToStepInto(unsigned __int64, Scaleform::GFx::AS3::VM::State &);
    int OnException(unsigned __int64, Scaleform::GFx::AS3::CallFrame &);
    void DropCallFrame();
    void PushResult(Scaleform::GFx::AS3::Value &);
    void PickPushResult(Scaleform::GFx::AS3::Value &);
    void PickResult(Scaleform::GFx::AS3::Value &);
    void PickResultUnsafe(Scaleform::GFx::AS3::Value &);
    void ExecuteAndRetrieveResult(Scaleform::GFx::AS3::Value &);
public:
    void Execute(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    void Execute(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void ExecuteVTableIndUnsafe(unsigned long, const Scaleform::GFx::AS3::Traits &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void ExecuteThunkUnsafe(const Scaleform::GFx::AS3::ThunkInfo &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void ExecuteMethodIndUnsafe(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void ExecuteInternalUnsafe(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    void Coerce2ReturnType(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &);
    void FindProperty(Scaleform::GFx::AS3::PropRef &, const Scaleform::GFx::AS3::Multiname &, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::AS3::VMAppDomain &);
public:
    void ExecuteUnsafe(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void ExecuteFunction(const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void ExecuteFunction(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    void Execute_IgnoreExceptionUnsafe(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
private:
    Scaleform::GFx::AS3::VM & GetSelf();
    Scaleform::GFx::AS3::ClassTraits::UserDefined & GetUserDefinedTraits(Scaleform::GFx::AS3::VMFile &, const Scaleform::GFx::AS3::Abc::ClassInfo &);
    void RegisterClassTraitsVector(Scaleform::GFx::AS3::ClassTraits::Traits &, Scaleform::GFx::AS3::VMAppDomain &);
public:
    void AddVMAbcFileWeak(Scaleform::GFx::AS3::VMAbcFile *);
    bool RemoveVMAbcFileWeak(Scaleform::GFx::AS3::VMAbcFile *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> FindVMAbcFileWeak(const char *, Scaleform::GFx::AS3::VMAppDomain &) const;
    unsigned __int64 GetAllLoadedAbcFiles(Scaleform::Array<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2, Scaleform::ArrayDefaultPolicy> *) const;
    void UnregisterAllAbcFiles();
    void EnableXMLSupport();
    const Scaleform::GFx::AS3::XMLSupport & GetXMLSupport() const;
    Scaleform::GFx::AS3::VMAppDomain & GetCurrentAppDomain() const;
    Scaleform::GFx::AS3::VMAppDomain & GetSystemAppDomain() const;
    Scaleform::GFx::AS3::VMAppDomain & GetFrameAppDomain() const;
    bool RemoveAppDomain(Scaleform::GFx::AS3::VMAppDomain &);
private:
    bool Initialized;  // 0x8
    bool InDestructor;  // 0x9
    bool LoadingAbcFile;  // 0xa
    Scaleform::GFx::AS3::StringManager & StringManagerRef;  // 0x10
    Scaleform::GFx::AS3::VM::GCGuard GC;  // 0x18
    Scaleform::GFx::AS3::FlashUI & UI;  // 0x20
    int InInitializer;  // 0x28
    Scaleform::MemoryHeap * const MHeap;  // 0x30
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::XMLSupport> XMLSupport_;  // 0x38
    Scaleform::GFx::AS3::ValueStack OpStack;  // 0x40
    Scaleform::GFx::AS3::ValueRegisterFile RegisterFile;  // 0x60
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> ScopeStack;  // 0x88
    bool HandleException;  // 0xa8
    Scaleform::GFx::AS3::Value ExceptionObj;  // 0xb0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl::GlobalObject *, 2, Scaleform::ArrayDefaultPolicy> GlobalObjects;  // 0xd0
    Scaleform::ArrayPagedCC<Scaleform::GFx::AS3::CallFrame, 6, 64, 329> CallStack;  // 0xe8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> SystemDomain;  // 0x198
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> CurrentDomain;  // 0x1a0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> PublicNamespace;  // 0x1a8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> AS3Namespace;  // 0x1b0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> VectorNamespace;  // 0x1b8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> ProxyNamespace;  // 0x1c0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> XMLNamespace;  // 0x1c8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::ClassClass> TraitsClassClass;  // 0x1d0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Object> TraitsObject;  // 0x1d8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Namespace> TraitsNamespace;  // 0x1e0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Function> TraitsFunction;  // 0x1e8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Boolean> TraitsBoolean;  // 0x1f0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Number> TraitsNumber;  // 0x1f8
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::int_> TraitsInt;  // 0x200
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::uint> TraitsUint;  // 0x208
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::String> TraitsString;  // 0x210
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Array> TraitsArray;  // 0x218
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::QName> TraitsQName;  // 0x220
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Catch> TraitsCatch;  // 0x228
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector> TraitsVector;  // 0x230
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int> TraitsVector_int;  // 0x238
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;  // 0x240
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_double> TraitsVector_Number;  // 0x248
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_String> TraitsVector_String;  // 0x250
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;  // 0x258
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::fl::Domain> TraitsDomain;  // 0x260
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits> TraitsNull;  // 0x268
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits> TraitsVoid;  // 0x270
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::Function> NoFunctionTraits;  // 0x278
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> DefXMLNamespace;  // 0x280
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject> TraitaGlobalObject;  // 0x288
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP> GlobalObject;  // 0x290
    Scaleform::GFx::AS3::Value GlobalObjectValue;  // 0x298
    Scaleform::ArrayLH_POD<Scaleform::GFx::AS3::VMAbcFile *, 329, Scaleform::ArrayDefaultPolicy> VMAbcFilesWeak;  // 0x2b8
};

class InitializerGuard {
public:
    InitializerGuard(Scaleform::GFx::AS3::VM &);
    ~InitializerGuard();
private:
    Scaleform::GFx::AS3::InitializerGuard & operator=(const Scaleform::GFx::AS3::InitializerGuard &);
    Scaleform::GFx::AS3::VM & Resource;  // 0x0
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
