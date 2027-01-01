#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h"
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class DisplacementMapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class DisplacementMapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class DisplacementMapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Point; }}}}}
namespace Scaleform { namespace Render { class DisplacementMapFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class DisplacementMapFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo DisplacementMapFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo DisplacementMapFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class DisplacementMapFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_alphaGet,
        mid_alphaSet,
        mid_colorGet,
        mid_colorSet,
        mid_componentXGet,
        mid_componentXSet,
        mid_componentYGet,
        mid_componentYSet,
        mid_mapBitmapGet,
        mid_mapBitmapSet,
        mid_mapPointGet,
        mid_mapPointSet,
        mid_modeGet,
        mid_modeSet,
        mid_scaleXGet,
        mid_scaleXSet,
        mid_scaleYGet,
        mid_scaleYSet,
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::DisplacementMapFilterTI; }
protected:
    DisplacementMapFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Render::DisplacementMapFilter * GetDisplacementMapFilterData() const {
        return static_cast<Render::DisplacementMapFilter *>(FilterData.GetPtr());
    }

public:
    double alphaGet();
    void alphaGet(double &);
    void alphaSet(double);
    void alphaSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long colorGet();
    void colorGet(unsigned long &);
    void colorSet(unsigned long);
    void colorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long componentXGet();
    void componentXGet(unsigned long &);
    void componentXSet(unsigned long);
    void componentXSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    unsigned long componentYGet();
    void componentYGet(unsigned long &);
    void componentYSet(unsigned long);
    void componentYSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> mapBitmapGet();
    void mapBitmapGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> &);
    void mapBitmapSet(Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void mapBitmapSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> mapPointGet();
    void mapPointGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> &);
    void mapPointSet(Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    void mapPointSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_geom::Point *);
    Scaleform::GFx::ASString modeGet();
    void modeGet(Scaleform::GFx::ASString &);
    void modeSet(const Scaleform::GFx::ASString &);
    void modeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    double scaleXGet();
    void scaleXGet(double &);
    void scaleXSet(double);
    void scaleXSet(const Scaleform::GFx::AS3::Value &, double);
    double scaleYGet();
    void scaleYGet(double &);
    void scaleYSet(double);
    void scaleYSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> MapBitmap;  // 0x48
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class DisplacementMapFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter InstanceType;
    DisplacementMapFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[19];
    static const Scaleform::GFx::AS3::TypeInfo * tit[28];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class DisplacementMapFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter InstanceType;
    DisplacementMapFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
