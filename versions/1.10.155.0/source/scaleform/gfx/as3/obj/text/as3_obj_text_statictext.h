#pragma once
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/gfx_statictext.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class StaticTextCharacter; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class StaticText; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class StaticText; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class StaticText; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class StaticText; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo StaticTextTI;
extern const Scaleform::GFx::AS3::ClassInfo StaticTextCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class StaticText : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObject {
public:
    enum MethodID {
        mid_textGet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::StaticText SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::StaticText ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::StaticTextTI; }
protected:
    StaticText(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    Scaleform::GFx::StaticTextCharacter * GetStaticTextChar() const { return static_cast<StaticTextCharacter *>(pDispObj.GetPtr()); }
public:
    Scaleform::GFx::ASString textGet();
    void textGet(Scaleform::GFx::ASString &);
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class StaticText : public Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::StaticText InstanceType;
    StaticText(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::StaticText> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StaticText> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[1];
    static const Scaleform::GFx::AS3::TypeInfo * tit[1];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class StaticText : public Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::StaticText InstanceType;
    StaticText(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
