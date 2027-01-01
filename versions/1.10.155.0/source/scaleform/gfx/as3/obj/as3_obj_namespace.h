#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class GlobalSlotIndex; class NamespaceInstanceFactory; class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Namespace; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Namespace; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Namespace; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo NamespaceTI;
extern const Scaleform::GFx::AS3::ClassInfo NamespaceCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Namespace : public Scaleform::GFx::AS3::GASRefCountBase {
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Namespace;

public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
protected:
    Namespace(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::NamespaceInstanceFactory *, Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
private:
    Namespace(Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Abc::NamespaceKind, const char *);
protected:
    virtual ~Namespace();
public:
    Scaleform::GFx::AS3::Instances::fl::Namespace & operator=(const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    bool operator==(const Scaleform::GFx::AS3::Instances::fl::Namespace & other) const { return Uri == other.Uri && Kind == other.Kind; }
    bool operator!=(const Scaleform::GFx::AS3::Instances::fl::Namespace & other) const { return !(*this == other); }
    const Scaleform::GFx::AS3::Value & GetPrefix() const { return Prefix; }
    void SetPrefix(const Scaleform::GFx::AS3::Value & value) { Prefix.Assign(value); }
    const Scaleform::GFx::ASString & GetUri() const { return Uri; }
    void SetUri(const Scaleform::GFx::AS3::Value &);
    void SetUri(const Scaleform::GFx::ASString & uri) { Uri = uri; }
    Scaleform::GFx::AS3::Abc::NamespaceKind GetKind() const { return static_cast<Scaleform::GFx::AS3::Abc::NamespaceKind>(Kind); }
    void SetKind(Scaleform::GFx::AS3::Abc::NamespaceKind kind) { Kind = kind; }
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    static unsigned int CalcHash(Scaleform::GFx::AS3::Abc::NamespaceKind kind, const Scaleform::GFx::ASString & uri) { return (uri.GetHash() << 2) ^ kind; }
    unsigned int GetHash() const { return CalcHash(GetKind(), Uri); }
    Scaleform::GFx::AS3::VM & GetVM() const { return VMRef; }
    bool GetIsInterface() const { return IsInterface ? true : false; }
    void SetIsInterface(bool value) { IsInterface = value; }
    void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    Scaleform::GFx::AS3::GlobalSlotIndex GetNextPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    bool IsAS3() const;
    bool IsVMPublic() const;
private:
    __int64 Kind : 4;  // 0x28
    unsigned __int64 IsInterface : 1;  // 0x28
    Scaleform::GFx::AS3::VM & VMRef;  // 0x30
    Scaleform::GFx::ASString Uri;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::AS3::NamespaceInstanceFactory> pFactory;  // 0x40
    Scaleform::GFx::AS3::Value Prefix;  // 0x48
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Namespace : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Namespace InstanceType;
    Namespace(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static void prefixGet(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void uriGet(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3valueOf(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void AS3toString(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void valueOfProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual ~Namespace();
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInstance(Scaleform::GFx::AS3::Abc::NamespaceKind kind,
        const Scaleform::GFx::ASString & uri, const Scaleform::GFx::AS3::Value & prefix) {
        return Pickable<Instances::fl::Namespace>(SF_HEAP_AUTO_NEW(this) Instances::fl::Namespace(GetVM(), pNamespaceFactory, kind, uri, prefix));
    }

    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> MakeInternedInstance(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Instances::fl::Namespace & GetInternedInstance(Scaleform::GFx::AS3::Abc::NamespaceKind, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
    Scaleform::Ptr<Scaleform::GFx::AS3::NamespaceInstanceFactory> pNamespaceFactory;  // 0xf0
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Namespace : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Namespace ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Namespace InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Namespace InstanceType;
    Namespace(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    virtual bool Coerce(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &) const;
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Namespace : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Namespace SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Namespace ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Namespace;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::NamespaceTI; }
    Namespace(Scaleform::GFx::AS3::ClassTraits::Traits &);
public:
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
private:
    Scaleform::GFx::AS3::Classes::fl::Namespace & GetSelf();
public:
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[2];
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
