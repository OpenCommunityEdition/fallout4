#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec { class Vector; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec { class Vector; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_vec {

extern const Scaleform::GFx::AS3::TypeInfo VectorTI;
extern const Scaleform::GFx::AS3::ClassInfo VectorCI;

}  // namespace fl_vec

namespace ClassTraits {

namespace fl_vec {

class Vector : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Vector(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_vec

}  // namespace ClassTraits

namespace Classes {

namespace fl_vec {

class Vector : public Scaleform::GFx::AS3::Class {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_vec::Vector ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_vec::VectorTI; }
    Vector(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_vec::Vector & GetSelf();
public:
    const Scaleform::GFx::AS3::ClassTraits::Traits & Resolve2Vector(const Scaleform::GFx::AS3::ClassTraits::Traits &) const;
    virtual Scaleform::GFx::AS3::Class & ApplyTypeArgs(unsigned int, const Scaleform::GFx::AS3::Value *);
};

}  // namespace fl_vec

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
