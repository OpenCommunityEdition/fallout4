#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_filters { class BitmapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_filters { class BitmapFilter; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters { class BitmapFilter; }}}}}
namespace Scaleform { namespace Render { class Filter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_filters { class BitmapFilter; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_filters {

extern const Scaleform::GFx::AS3::TypeInfo BitmapFilterTI;
extern const Scaleform::GFx::AS3::ClassInfo BitmapFilterCI;

}  // namespace fl_filters

namespace Instances {

namespace fl_filters {

class BitmapFilter : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_clone,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_filters::BitmapFilter ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_filters::BitmapFilterTI; }
protected:
    BitmapFilter(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::Render::Filter * GetFilterData() const { return FilterData; }
    void SetFilterData(Scaleform::Render::Filter * pfilter) { FilterData = pfilter; }
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> clone();
    void clone(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> &);
protected:
    Scaleform::Ptr<Scaleform::Render::Filter> FilterData;  // 0x40
};

}  // namespace fl_filters

}  // namespace Instances

namespace InstanceTraits {

namespace fl_filters {

class BitmapFilter : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter InstanceType;
    BitmapFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_filters

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_filters {

class BitmapFilter : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter InstanceType;
    BitmapFilter(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_filters

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
