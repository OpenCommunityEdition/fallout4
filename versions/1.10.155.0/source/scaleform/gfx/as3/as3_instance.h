#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; struct MemAddressStub; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class Multiname; class VM; class VMAbcFile; class VMAppDomain; class Value; struct ClassInfo; struct TypeInfo; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; class Object; }}}}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace InstanceTraits {

class Traits : public Scaleform::GFx::AS3::Traits {
public:
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
    virtual bool SupportsInterface(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
protected:
    virtual void AddInterfaceSlots2This(Scaleform::GFx::AS3::VMAbcFile *, Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Traits(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::InstanceTraits::Traits *, bool, bool);
    virtual ~Traits();
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual Scaleform::GFx::ASString GetQualifiedName(Scaleform::GFx::AS3::Traits::QNameFormat) const;
    const Scaleform::GFx::AS3::InstanceTraits::Traits * GetParent() const;
    const Scaleform::GFx::AS3::Instances::fl::Namespace & GetNamespace() const { return *Ns; }
    bool IsParentTypeOf(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    bool IsOfType(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
private:
    void AddInterfaceSlots(Scaleform::GFx::AS3::VMAbcFile *, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> Ns;  // 0xc8
};

class CTraits : public Scaleform::GFx::AS3::InstanceTraits::Traits {
public:
    CTraits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    virtual ~CTraits();
    const Scaleform::GFx::AS3::ClassInfo & GetCI() const;
    const Scaleform::ArrayLH<Scaleform::GFx::AS3::Multiname, 2, Scaleform::ArrayDefaultPolicy> & GetImplementedInterfaces() const {
        return ImplementsInterfaces;
    }
    virtual Scaleform::GFx::ASString GetName() const;
    virtual bool SupportsInterface(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
protected:
    void RegisterImplementedInterface(const Scaleform::GFx::AS3::Multiname &);
    virtual void AddInterfaceSlots2This(Scaleform::GFx::AS3::VMAbcFile *, Scaleform::GFx::AS3::InstanceTraits::Traits &);
private:
    static const Scaleform::GFx::AS3::InstanceTraits::Traits * GetParentInstanceTraits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &, Scaleform::GFx::AS3::VMAppDomain &);
    const Scaleform::GFx::AS3::ClassInfo & CI;  // 0xd0
    Scaleform::ArrayLH<Scaleform::GFx::AS3::Multiname, 2, Scaleform::ArrayDefaultPolicy> ImplementsInterfaces;  // 0xd8
};

class RTraits : public Scaleform::GFx::AS3::InstanceTraits::Traits {
public:
    RTraits(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::ASString &, Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace>, const Scaleform::GFx::AS3::InstanceTraits::Traits *, bool, bool);
    virtual ~RTraits();
    const Scaleform::GFx::ASString & GetNameRef() const;
    virtual Scaleform::GFx::ASString GetName() const;
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual unsigned int GetFixedMemSize() const;
private:
    Scaleform::GFx::ASString Name;  // 0xd0
};

class Prototype : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Prototype(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &, Scaleform::GFx::AS3::Class &);
    Prototype(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

class Anonimous : public Scaleform::GFx::AS3::InstanceTraits::Prototype {
public:
    Anonimous(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::TypeInfo TInfo;
    static const Scaleform::GFx::AS3::ClassInfo CInfo;
};

class Void : public Scaleform::GFx::AS3::InstanceTraits::Prototype {
public:
    Void(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::TypeInfo TInfo;
    static const Scaleform::GFx::AS3::ClassInfo CInfo;
};

}  // namespace InstanceTraits

class Instance : public Scaleform::GFx::AS3::Object {
    Instance(Scaleform::GFx::AS3::VM &);
public:
    Instance(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual ~Instance();
    static void * operator new(unsigned __int64 value, void * ptr) { return ptr; }
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    const Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits() const;
    Scaleform::GFx::AS3::InstanceTraits::Traits & GetInstanceTraits();
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
