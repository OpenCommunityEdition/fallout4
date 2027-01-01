#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMAppDomain; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Domain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Domain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Domain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils { class ByteArray; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Domain; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo DomainTI;
extern const Scaleform::GFx::AS3::ClassInfo DomainCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Domain : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_loadBytes,
        mid_parentDomainGet,
        mid_getClass,
        mid_load,
    };
    typedef Scaleform::GFx::AS3::Instances::fl::Domain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Domain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Domain TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Domain;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::DomainTI; }
protected:
    Domain(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    const Scaleform::String & GetPath() const { return Path; }
    void loadBytes(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *);
    void loadBytes(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain> parentDomainGet();
    void parentDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain> &);
    Scaleform::GFx::AS3::Value getClass(const Scaleform::GFx::ASString &);
    void getClass(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool load(const Scaleform::GFx::ASString &);
    void load(bool &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> VMDomain;  // 0x40
    Scaleform::String Path;  // 0x48
    Scaleform::ArrayLH<unsigned char, 328, Scaleform::ArrayDefaultPolicy> FileData;  // 0x50
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Domain : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Domain InstanceType;
    Domain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Domain> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Domain &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Domain &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[7];
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Domain : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Domain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Domain InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Domain InstanceType;
    Domain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Domain : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_currentDomainGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl::Domain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Domain ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Domain;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::DomainTI; }
    Domain(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::Domain & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain> currentDomainGet();
    void currentDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Domain> &);
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
