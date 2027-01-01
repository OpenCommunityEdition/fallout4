#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class GlobalSlotIndex; class Object; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class QName; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class QName; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; class QName; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class QName; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo QNameTI;
extern const Scaleform::GFx::AS3::ClassInfo QNameCI;

}  // namespace fl

namespace Instances {

namespace fl {

class QName : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_localNameGet,
        mid_uriGet,
        mid_AS3valueOf,
        mid_AS3toString,
        mid_toStringProto,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::QName SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::QName ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::QName TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::QName;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::QNameTI; }
protected:
    QName(Scaleform::GFx::AS3::InstanceTraits::Traits &, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::Namespace *);
    QName(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::Instances::fl::Namespace * GetNamespace() const { return Ns; }
    bool IsAnyNamespace() const;
    const Scaleform::GFx::ASString & GetLocalName() const { return LocalName; }
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual Scaleform::GFx::AS3::GlobalSlotIndex GetNextDynPropIndex(Scaleform::GFx::AS3::GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::GlobalSlotIndex);
    Scaleform::GFx::ASString localNameGet();
    void localNameGet(Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value uriGet();
    void uriGet(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> AS3valueOf();
    void AS3valueOf(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> &);
    Scaleform::GFx::ASString AS3toString();
    void AS3toString(Scaleform::GFx::ASString &);
    static void toStringProto(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::ASString LocalName;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace> Ns;  // 0x48
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class QName : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::QName InstanceType;
    QName(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::QName> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::Traits & t,
        const Scaleform::GFx::ASString & name, Scaleform::GFx::AS3::Instances::fl::Namespace * ns) {
        return Pickable<Instances::fl::QName>(new (t.Alloc()) Instances::fl::QName(t, name, ns));
    }

    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::QName> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::QName &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::QName &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class QName : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::QName ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::QName InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::QName InstanceType;
    QName(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class QName : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::QName SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::QName ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::QName;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::QNameTI; }
    QName(Scaleform::GFx::AS3::ClassTraits::Traits &);
public:
    virtual void InitPrototype(Scaleform::GFx::AS3::Object &) const;
private:
    Scaleform::GFx::AS3::Classes::fl::QName & GetSelf();
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value * const);
public:
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
