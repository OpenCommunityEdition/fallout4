#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class Mouse; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class Mouse; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo MouseTI;
extern const Scaleform::GFx::AS3::ClassInfo MouseCI;

}  // namespace fl_ui

namespace ClassTraits {

namespace fl_ui {

class Mouse : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Mouse ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Mouse(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_ui

}  // namespace ClassTraits

namespace Classes {

namespace fl_ui {

class Mouse : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_cursorSet,
        mid_cursorGet,
        mid_hide,
        mid_show,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Mouse SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Mouse ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_ui::Mouse;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::MouseTI; }
    Mouse(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_ui::Mouse & GetSelf();
public:
    void cursorSet(const Scaleform::GFx::ASString &);
    void cursorSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString cursorGet();
    void cursorGet(Scaleform::GFx::ASString &);
    void hide();
    void hide(const Scaleform::GFx::AS3::Value &);
    void show();
    void show(const Scaleform::GFx::AS3::Value &);
};

}  // namespace fl_ui

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
