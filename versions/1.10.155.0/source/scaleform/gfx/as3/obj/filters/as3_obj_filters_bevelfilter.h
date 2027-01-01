#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class BevelFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class BevelFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class BevelFilter; }}}}}
namespace Scaleform { namespace Render { class BevelFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class BevelFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo BevelFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo BevelFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class BevelFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_angleGet,
        mid_angleSet,
        mid_blurXGet,
        mid_blurXSet,
        mid_blurYGet,
        mid_blurYSet,
        mid_distanceGet,
        mid_distanceSet,
        mid_highlightAlphaGet,
        mid_highlightAlphaSet,
        mid_highlightColorGet,
        mid_highlightColorSet,
        mid_knockoutGet,
        mid_knockoutSet,
        mid_qualityGet,
        mid_qualitySet,
        mid_shadowAlphaGet,
        mid_shadowAlphaSet,
        mid_shadowColorGet,
        mid_shadowColorSet,
        mid_strengthGet,
        mid_strengthSet,
        mid_typeGet,
        mid_typeSet,
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::BevelFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter;
protected:
    virtual Scaleform::Render::BevelFilter * GetBevelFilterData() const { return static_cast<Render::BevelFilter *>(FilterData.GetPtr()); }
public:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::BevelFilterTI; }
protected:
    BevelFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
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
    double distanceGet();
    void distanceGet(double &);
    void distanceSet(double);
    void distanceSet(const Scaleform::GFx::AS3::Value &, double);
    double highlightAlphaGet();
    void highlightAlphaGet(double &);
    void highlightAlphaSet(double);
    void highlightAlphaSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long highlightColorGet();
    void highlightColorGet(unsigned long &);
    void highlightColorSet(unsigned long);
    void highlightColorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    bool knockoutGet();
    void knockoutGet(bool &);
    void knockoutSet(bool);
    void knockoutSet(const Scaleform::GFx::AS3::Value &, bool);
    long qualityGet();
    void qualityGet(long &);
    void qualitySet(long);
    void qualitySet(const Scaleform::GFx::AS3::Value &, long);
    double shadowAlphaGet();
    void shadowAlphaGet(double &);
    void shadowAlphaSet(double);
    void shadowAlphaSet(const Scaleform::GFx::AS3::Value &, double);
    unsigned long shadowColorGet();
    void shadowColorGet(unsigned long &);
    void shadowColorSet(unsigned long);
    void shadowColorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    double strengthGet();
    void strengthGet(double &);
    void strengthSet(double);
    void strengthSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::ASString typeGet();
    void typeGet(Scaleform::GFx::ASString &);
    void typeSet(const Scaleform::GFx::ASString &);
    void typeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class BevelFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter InstanceType;
    BevelFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[25];
    static const Scaleform::GFx::AS3::TypeInfo * tit[37];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class BevelFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter InstanceType;
    BevelFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
