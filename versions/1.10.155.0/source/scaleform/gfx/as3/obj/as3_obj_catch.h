#pragma once
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class VMAbcFile; class Value; struct ClassInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl { class Catch; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Catch; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Catch; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl { class Catch; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl {

extern const Scaleform::GFx::AS3::TypeInfo CatchTI;
extern const Scaleform::GFx::AS3::ClassInfo CatchCI;

}  // namespace fl

namespace Instances {

namespace fl {

class Catch : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Catch SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Catch ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Catch TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl::Catch;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::CatchTI; }
protected:
    Catch(Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl

}  // namespace Instances

namespace InstanceTraits {

namespace fl {

class Catch : public Scaleform::GFx::AS3::InstanceTraits::CTraits {
public:
    typedef Scaleform::GFx::AS3::Instances::fl::Catch InstanceType;
    Catch(Scaleform::GFx::AS3::VMAbcFile &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo &);
    Catch(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Catch> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Catch &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Catch> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl::Catch &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl {

class Catch : public Scaleform::GFx::AS3::ClassTraits::Traits {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Catch ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Catch InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Catch InstanceType;
    Catch(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl

}  // namespace ClassTraits

namespace Classes {

namespace fl {

class Catch : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl::Catch SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl::Catch ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl::Catch;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl::CatchTI; }
    Catch(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl::Catch & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::InstanceTraits::fl::Catch> MakeInstanceTraits(Scaleform::GFx::AS3::VMAbcFile &, const Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo &);
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Catch> MakeInstance(Scaleform::GFx::AS3::VMAbcFile & file,
        const Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo & e) {
        SPtr<InstanceTraits::fl::Catch> tr = MakeInstanceTraits(file, e);
        return InstanceTraits::fl::Catch::MakeInstance(*tr);
    }
};

}  // namespace fl

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
