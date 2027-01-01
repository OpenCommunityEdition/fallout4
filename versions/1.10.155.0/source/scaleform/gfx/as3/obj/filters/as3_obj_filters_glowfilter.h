#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class GlowFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class GlowFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class GlowFilter; }}}}}
namespace Scaleform { namespace Render { class GlowFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class GlowFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo GlowFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo GlowFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class GlowFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_alphaGet,
        mid_alphaSet,
        mid_blurXGet,
        mid_blurXSet,
        mid_blurYGet,
        mid_blurYSet,
        mid_colorGet,
        mid_colorSet,
        mid_innerGet,
        mid_innerSet,
        mid_knockoutGet,
        mid_knockoutSet,
        mid_qualityGet,
        mid_qualitySet,
        mid_strengthGet,
        mid_strengthSet,
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::GlowFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::GlowFilterTI; }
protected:
    GlowFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Render::GlowFilter * GetGlowFilterData() const { return static_cast<Render::GlowFilter *>(FilterData.GetPtr()); }
public:
    double alphaGet();
    void alphaGet(double &);
    void alphaSet(double);
    void alphaSet(const Scaleform::GFx::AS3::Value &, double);
    double blurXGet();
    void blurXGet(double &);
    void blurXSet(double);
    void blurXSet(const Scaleform::GFx::AS3::Value &, double);
    double blurYGet();
    void blurYGet(double &);
    void blurYSet(double);
    void blurYSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long colorGet();
    void colorGet(unsigned long &);
    void colorSet(unsigned long);
    void colorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    bool innerGet();
    void innerGet(bool &);
    void innerSet(bool);
    void innerSet(const Scaleform::GFx::AS3::Value &, bool);
    bool knockoutGet();
    void knockoutGet(bool &);
    void knockoutSet(bool);
    void knockoutSet(const Scaleform::GFx::AS3::Value &, bool);
    long qualityGet();
    void qualityGet(long &);
    void qualitySet(long);
    void qualitySet(const Scaleform::GFx::AS3::Value &, long);
    double strengthGet();
    void strengthGet(double &);
    void strengthSet(double);
    void strengthSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class GlowFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter InstanceType;
    GlowFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[17];
    static const Scaleform::GFx::AS3::TypeInfo * tit[25];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class GlowFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter InstanceType;
    GlowFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
