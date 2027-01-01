#pragma once
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/text/text_stylesheet.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class StyleSheet; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class StyleSheet; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class StyleSheet; class TextFormat; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class StyleSheet; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo StyleSheetTI;
extern const Scaleform::GFx::AS3::ClassInfo StyleSheetCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class StyleSheet : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    enum MethodID {
        mid_styleNamesGet,
        mid_clear,
        mid_getStyle,
        mid_parseCSS,
        mid_setStyle,
        mid_transform,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::StyleSheet SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::StyleSheet ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::StyleSheetTI; }
protected:
    StyleSheet(Scaleform::GFx::AS3::InstanceTraits::Traits &);
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> styleNamesGet();
    void styleNamesGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void clear();
    void clear(const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> getStyle(const Scaleform::GFx::ASString &);
    void getStyle(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> &, const Scaleform::GFx::ASString &);
    void parseCSS(const Scaleform::GFx::ASString &);
    void parseCSS(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void setStyle(const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    void setStyle(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> transform(const Scaleform::GFx::AS3::Value &);
    void transform(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::Text::StyleManager * GetTextStyleManager() { return &CSS; }
protected:
    Scaleform::GFx::Text::StyleManager CSS;  // 0x58
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class StyleSheet : public Scaleform::GFx::AS3::InstanceTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::StyleSheet InstanceType;
    StyleSheet(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[6];
    static const Scaleform::GFx::AS3::TypeInfo * tit[11];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class StyleSheet : public Scaleform::GFx::AS3::ClassTraits::fl_events::EventDispatcher {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::StyleSheet InstanceType;
    StyleSheet(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
