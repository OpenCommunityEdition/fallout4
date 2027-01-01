#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class Font; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class Font; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class Font; }}}}}
namespace Scaleform { namespace Render { class Font; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class Font; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo FontTI;
extern const Scaleform::GFx::AS3::ClassInfo FontCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class Font : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_fontNameGet,
        mid_fontStyleGet,
        mid_fontTypeGet,
        mid_hasGlyphs,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::Font SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::Font ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::Font TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::Font;
protected:
    virtual bool CreateLibraryObject();
public:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::FontTI; }
protected:
    Font(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void InitInstance(bool);
public:
    Scaleform::GFx::AS3::Value fontNameGet();
    void fontNameGet(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value fontStyleGet();
    void fontStyleGet(Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value fontTypeGet();
    void fontTypeGet(Scaleform::GFx::AS3::Value &);
    bool hasGlyphs(const Scaleform::GFx::ASString &);
    void hasGlyphs(bool &, const Scaleform::GFx::ASString &);
protected:
    Scaleform::Ptr<Scaleform::Render::Font> pFont;  // 0x40
    Scaleform::GFx::ASString fontName;  // 0x48
    Scaleform::GFx::ASString fontStyle;  // 0x50
    Scaleform::GFx::ASString fontType;  // 0x58
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class Font : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::Font InstanceType;
    Font(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::Font> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::Font &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Font> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::Font &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[4];
    static const Scaleform::GFx::AS3::TypeInfo * tit[5];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class Font : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_text::Font ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::Font InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::Font InstanceType;
    Font(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[2];
    static const Scaleform::GFx::AS3::TypeInfo * tit[4];
};

}  // namespace fl_text

}  // namespace ClassTraits

namespace Classes {

namespace fl_text {

class Font : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_enumerateFonts,
        mid_registerFont,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_text::Font SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::Font ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_text::Font;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::FontTI; }
    Font(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_text::Font & GetSelf();
public:
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> enumerateFonts(bool);
    void enumerateFonts(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &, bool);
    void registerFont(Scaleform::GFx::AS3::Class *);
    void registerFont(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Class *);
};

}  // namespace fl_text

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
