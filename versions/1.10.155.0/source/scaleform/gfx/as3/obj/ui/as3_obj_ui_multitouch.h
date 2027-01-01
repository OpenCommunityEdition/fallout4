#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class Multitouch; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec { class Vector_String; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class Multitouch; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo MultitouchTI;
extern const Scaleform::GFx::AS3::ClassInfo MultitouchCI;

}  // namespace fl_ui

namespace ClassTraits {

namespace fl_ui {

class Multitouch : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Multitouch ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Multitouch(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[7];
};

}  // namespace fl_ui

}  // namespace ClassTraits

namespace Classes {

namespace fl_ui {

class Multitouch : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_inputModeGet,
        mid_inputModeSet,
        mid_maxTouchPointsGet,
        mid_supportedGesturesGet,
        mid_supportsGestureEventsGet,
        mid_supportsTouchEventsGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Multitouch SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Multitouch ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_ui::Multitouch;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::MultitouchTI; }
    Multitouch(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_ui::Multitouch & GetSelf();
public:
    Scaleform::GFx::ASString inputModeGet();
    void inputModeGet(Scaleform::GFx::ASString &);
    void inputModeSet(const Scaleform::GFx::ASString &);
    void inputModeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    long maxTouchPointsGet();
    void maxTouchPointsGet(long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> supportedGesturesGet();
    void supportedGesturesGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> &);
    bool supportsGestureEventsGet();
    void supportsGestureEventsGet(bool &);
    bool supportsTouchEventsGet();
    void supportsTouchEventsGet(bool &);
};

}  // namespace fl_ui

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
