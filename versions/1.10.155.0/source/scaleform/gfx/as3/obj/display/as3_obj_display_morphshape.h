#pragma once
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_display { class MorphShape; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display { class MorphShape; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class MorphShape; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_display { class MorphShape; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_display {

extern const Scaleform::GFx::AS3::TypeInfo MorphShapeTI;
extern const Scaleform::GFx::AS3::ClassInfo MorphShapeCI;

}  // namespace fl_display

namespace Instances {

namespace fl_display {

class MorphShape : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::MorphShape SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_display::MorphShape ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_display::MorphShapeTI; }
protected:
    MorphShape(Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_display

}  // namespace Instances

namespace InstanceTraits {

namespace fl_display {

class MorphShape : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_display::MorphShape InstanceType;
    MorphShape(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MorphShape> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::MorphShape> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};

}  // namespace fl_display

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_display {

class MorphShape : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_display::MorphShape InstanceType;
    MorphShape(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_display

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
