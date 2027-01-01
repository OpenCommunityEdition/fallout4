#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_system { class LoaderContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_system { class LoaderContext; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_system { class ApplicationDomain; class LoaderContext; class SecurityDomain; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_system { class LoaderContext; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_system {

extern const Scaleform::GFx::AS3::TypeInfo LoaderContextTI;
extern const Scaleform::GFx::AS3::ClassInfo LoaderContextCI;

}  // namespace fl_system

namespace Instances {

namespace fl_system {

class LoaderContext : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_system::LoaderContext SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_system::LoaderContext ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_system::LoaderContextTI; }
protected:
    LoaderContext(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    bool allowLoadBytesCodeExecution;  // 0x40
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> applicationDomain;  // 0x48
    bool checkPolicyFile;  // 0x50
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> securityDomain;  // 0x58
};

}  // namespace fl_system

}  // namespace Instances

namespace InstanceTraits {

namespace fl_system {

class LoaderContext : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_system::LoaderContext InstanceType;
    LoaderContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
};

}  // namespace fl_system

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_system {

class LoaderContext : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_system::LoaderContext InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_system::LoaderContext InstanceType;
    LoaderContext(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_system

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
