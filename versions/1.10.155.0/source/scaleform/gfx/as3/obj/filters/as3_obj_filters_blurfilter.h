#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class BlurFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class BlurFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class BlurFilter; }}}}}
namespace Scaleform { namespace Render { class BlurFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class BlurFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo BlurFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo BlurFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class BlurFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_blurXGet,
        mid_blurXSet,
        mid_blurYGet,
        mid_blurYSet,
        mid_qualityGet,
        mid_qualitySet,
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::BlurFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::BlurFilterTI; }
protected:
    BlurFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    Scaleform::Render::BlurFilter * GetBlurFilterData() const { return static_cast<Render::BlurFilter *>(FilterData.GetPtr()); }
public:
    double blurXGet();
    void blurXGet(double &);
    void blurXSet(double);
    void blurXSet(const Scaleform::GFx::AS3::Value &, double);
    double blurYGet();
    void blurYGet(double &);
    void blurYSet(double);
    void blurYSet(const Scaleform::GFx::AS3::Value &, double);
    long qualityGet();
    void qualityGet(long &);
    void qualitySet(long);
    void qualitySet(const Scaleform::GFx::AS3::Value &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class BlurFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter InstanceType;
    BlurFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[7];
    static const Scaleform::GFx::AS3::TypeInfo * tit[10];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class BlurFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter InstanceType;
    BlurFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
