#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class DropShadowFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class DropShadowFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class DropShadowFilter; }}}}}
namespace Scaleform { namespace Render { class ShadowFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class DropShadowFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo DropShadowFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo DropShadowFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class DropShadowFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_alphaGet,
        mid_alphaSet,
        mid_angleGet,
        mid_angleSet,
        mid_blurXGet,
        mid_blurXSet,
        mid_blurYGet,
        mid_blurYSet,
        mid_colorGet,
        mid_colorSet,
        mid_distanceGet,
        mid_distanceSet,
        mid_hideObjectGet,
        mid_hideObjectSet,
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
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::DropShadowFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::DropShadowFilterTI; }
protected:
    DropShadowFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Render::ShadowFilter * GetShadowFilterData() const { return static_cast<Render::ShadowFilter *>(FilterData.GetPtr()); }
public:
    double alphaGet();
    void alphaGet(double &);
    void alphaSet(double);
    void alphaSet(const Scaleform::GFx::AS3::Value &, double);
    double angleGet();
    void angleGet(double &);
    void angleSet(double);
    void angleSet(const Scaleform::GFx::AS3::Value &, double);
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
    double distanceGet();
    void distanceGet(double &);
    void distanceSet(double);
    void distanceSet(const Scaleform::GFx::AS3::Value &, double);
    bool hideObjectGet();
    void hideObjectGet(bool &);
    void hideObjectSet(bool);
    void hideObjectSet(const Scaleform::GFx::AS3::Value &, bool);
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

class DropShadowFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter InstanceType;
    DropShadowFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[23];
    static const Scaleform::GFx::AS3::TypeInfo * tit[34];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class DropShadowFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter InstanceType;
    DropShadowFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
