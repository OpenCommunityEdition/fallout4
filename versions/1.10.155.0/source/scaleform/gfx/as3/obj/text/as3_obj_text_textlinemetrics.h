#pragma once
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct MemberInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class TextLineMetrics; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class TextLineMetrics; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextLineMetrics; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class TextLineMetrics; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo TextLineMetricsTI;
extern const Scaleform::GFx::AS3::ClassInfo TextLineMetricsCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class TextLineMetrics : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextLineMetrics ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::TextLineMetricsTI; }
protected:
    TextLineMetrics(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    double ascent;  // 0x40
    double descent;  // 0x48
    double height;  // 0x50
    double leading;  // 0x58
    double width;  // 0x60
    double x;  // 0x68
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class TextLineMetrics : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics InstanceType;
    TextLineMetrics(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::MemberInfo mi[6];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class TextLineMetrics : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics InstanceType;
    TextLineMetrics(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
