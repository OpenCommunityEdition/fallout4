#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class DisplayObjectEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class DisplayObjectEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo DisplayObjectExTI;
extern const Scaleform::GFx::AS3::ClassInfo DisplayObjectExCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class DisplayObjectEx : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    DisplayObjectEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[15];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class DisplayObjectEx : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_disableBatching,
        mid_isBatchingDisabled,
        mid_setRendererString,
        mid_getRendererString,
        mid_setRendererFloat,
        mid_getRendererFloat,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::DisplayObjectEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::DisplayObjectExTI; }
    DisplayObjectEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::DisplayObjectEx & GetSelf();
public:
    void disableBatching(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, bool);
    void disableBatching(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, bool);
    bool isBatchingDisabled(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void isBatchingDisabled(bool &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void setRendererString(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, const Scaleform::GFx::ASString &);
    void setRendererString(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getRendererString(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getRendererString(Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void setRendererFloat(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, double);
    void setRendererFloat(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, double);
    double getRendererFloat(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getRendererFloat(double &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
