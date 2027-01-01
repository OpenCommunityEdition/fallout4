#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class Extensions; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Rectangle; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class Extensions; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo ExtensionsTI;
extern const Scaleform::GFx::AS3::ClassInfo ExtensionsCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class Extensions : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::Extensions ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Extensions(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[4];
    static const Scaleform::GFx::AS3::ThunkInfo ti[13];
    static const Scaleform::GFx::AS3::TypeInfo * tit[26];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[3];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class Extensions : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_enabledSet,
        mid_enabledGet,
        mid_noInvisibleAdvanceSet,
        mid_noInvisibleAdvanceGet,
        mid_getTopMostEntity,
        mid_getMouseTopMostEntity,
        mid_setMouseCursorType,
        mid_getMouseCursorType,
        mid_getEdgeAAMode,
        mid_setEdgeAAMode,
        mid_numControllersGet,
        mid_visibleRectGet,
        mid_isScaleformGet,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::Extensions SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::Extensions ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::Extensions;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::ExtensionsTI; }
    Extensions(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::Extensions & GetSelf();
public:
    void enabledSet(bool);
    void enabledSet(const Scaleform::GFx::AS3::Value &, bool);
    bool enabledGet();
    void enabledGet(bool &);
    void noInvisibleAdvanceSet(bool);
    void noInvisibleAdvanceSet(const Scaleform::GFx::AS3::Value &, bool);
    bool noInvisibleAdvanceGet();
    void noInvisibleAdvanceGet(bool &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> getTopMostEntity(double, double, bool);
    void getTopMostEntity(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, double, double, bool);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> getMouseTopMostEntity(bool, unsigned long);
    void getMouseTopMostEntity(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, bool, unsigned long);
    void setMouseCursorType(const Scaleform::GFx::ASString &, unsigned long);
    void setMouseCursorType(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, unsigned long);
    Scaleform::GFx::ASString getMouseCursorType(unsigned long);
    void getMouseCursorType(Scaleform::GFx::ASString &, unsigned long);
    unsigned long getEdgeAAMode(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void getEdgeAAMode(unsigned long &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *);
    void setEdgeAAMode(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, unsigned long);
    void setEdgeAAMode(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *, unsigned long);
    unsigned long numControllersGet();
    void numControllersGet(unsigned long &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> visibleRectGet();
    void visibleRectGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &);
    bool isScaleformGet();
    void isScaleformGet(bool &);
    const unsigned long EDGEAA_INHERIT;  // 0x50
    const unsigned long EDGEAA_ON;  // 0x54
    const unsigned long EDGEAA_OFF;  // 0x58
    const unsigned long EDGEAA_DISABLE;  // 0x5c
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
