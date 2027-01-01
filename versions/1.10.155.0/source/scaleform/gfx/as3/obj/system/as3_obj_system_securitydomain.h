#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class SecurityDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system { class SecurityDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system { class SecurityDomain; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class SecurityDomain; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo SecurityDomainTI;
extern const Scaleform::GFx::AS3::ClassInfo SecurityDomainCI;

}  // namespace fl_system

namespace Instances {

namespace fl_system {

class SecurityDomain : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::SecurityDomainTI; }
protected:
    SecurityDomain(Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_system

}  // namespace Instances

namespace InstanceTraits {

namespace fl_system {

class SecurityDomain : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain InstanceType;
    SecurityDomain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_system

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_system {

class SecurityDomain : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::SecurityDomain InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain InstanceType;
    SecurityDomain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class SecurityDomain : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_currentDomainGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityDomain;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::SecurityDomainTI; }
    SecurityDomain(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::SecurityDomain & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> currentDomainGet();
    void currentDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> &);
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
