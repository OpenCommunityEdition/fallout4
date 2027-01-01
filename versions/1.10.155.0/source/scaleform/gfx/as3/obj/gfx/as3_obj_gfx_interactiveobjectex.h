#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class InteractiveObjectEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class InteractiveObjectEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo InteractiveObjectExTI;
extern const Scaleform::GFx::AS3::ClassInfo InteractiveObjectExCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class InteractiveObjectEx : public Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    InteractiveObjectEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class InteractiveObjectEx : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_setHitTestDisable,
        mid_getHitTestDisable,
        mid_setTopmostLevel,
        mid_getTopmostLevel,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::InteractiveObjectExTI; }
    InteractiveObjectEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::InteractiveObjectEx & GetSelf();
public:
    void setHitTestDisable(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool);
    void setHitTestDisable(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool);
    bool getHitTestDisable(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void getHitTestDisable(bool &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void setTopmostLevel(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool);
    void setTopmostLevel(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *, bool);
    bool getTopmostLevel(Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
    void getTopmostLevel(bool &, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *);
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
