#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMAppDomain; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class ApplicationDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system { class ApplicationDomain; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system { class ApplicationDomain; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class ApplicationDomain; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo ApplicationDomainTI;
extern const Scaleform::GFx::AS3::ClassInfo ApplicationDomainCI;

}  // namespace fl_system

namespace Instances {

namespace fl_system {

class ApplicationDomain : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_parentDomainGet,
        mid_getDefinition,
        mid_hasDefinition,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::ApplicationDomainTI; }
protected:
    ApplicationDomain(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::GFx::AS3::VMAppDomain & GetAppDomain() const { return *VMDomain; }
    void SetAppDomain(Scaleform::GFx::AS3::VMAppDomain &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> parentDomainGet();
    void parentDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> &);
    Scaleform::GFx::AS3::Value getDefinition(const Scaleform::GFx::ASString &);
    void getDefinition(Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool hasDefinition(const Scaleform::GFx::ASString &);
    void hasDefinition(bool &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain> VMDomain;  // 0x40
};

}  // namespace fl_system

}  // namespace Instances

namespace InstanceTraits {

namespace fl_system {

class ApplicationDomain : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain InstanceType;
    ApplicationDomain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_system

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_system {

class ApplicationDomain : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::ApplicationDomain InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain InstanceType;
    ApplicationDomain(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_system

}  // namespace ClassTraits

namespace Classes {

namespace fl_system {

class ApplicationDomain : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_currentDomainGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::ApplicationDomain;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::ApplicationDomainTI; }
    ApplicationDomain(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_system::ApplicationDomain & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> currentDomainGet();
    void currentDomainGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> &);
};

}  // namespace fl_system

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
