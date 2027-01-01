#pragma once
#include "scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class ColorMatrixFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class ColorMatrixFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class ColorMatrixFilter; }}}}}
namespace Scaleform { namespace Render { class ColorMatrixFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class ColorMatrixFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo ColorMatrixFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo ColorMatrixFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class ColorMatrixFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter {
public:
    enum MethodID {
        mid_matrixGet,
        mid_matrixSet,
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::ColorMatrixFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::ColorMatrixFilterTI; }
protected:
    ColorMatrixFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    bool IsValidArrayObject(const Scaleform::GFx::AS3::Value &) const;
    Scaleform::Render::ColorMatrixFilter * GetColorMatrixFilterData() const {
        return static_cast<Render::ColorMatrixFilter *>(FilterData.GetPtr());
    }

public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> matrixGet();
    void matrixGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void matrixSet(Scaleform::GFx::AS3::Instances::fl::Array *);
    void matrixSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Array *);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class ColorMatrixFilter : public Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter InstanceType;
    ColorMatrixFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class ColorMatrixFilter : public Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter InstanceType;
    ColorMatrixFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
