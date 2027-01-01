#pragma once
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class VM; class Value; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_gfx { class TextFieldEx; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class BitmapData; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextField; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_gfx { class TextFieldEx; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_gfx {

extern const Scaleform::GFx::AS3::TypeInfo TextFieldExTI;
extern const Scaleform::GFx::AS3::ClassInfo TextFieldExCI;

}  // namespace fl_gfx

namespace ClassTraits {

namespace fl_gfx {

class TextFieldEx : public Scaleform::GFx::AS3::ClassTraits::fl_gfx::InteractiveObjectEx {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    TextFieldEx(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[11];
    static const Scaleform::GFx::AS3::ThunkInfo ti[22];
    static const Scaleform::GFx::AS3::TypeInfo * tit[58];
};

}  // namespace fl_gfx

}  // namespace ClassTraits

namespace Classes {

namespace fl_gfx {

class TextFieldEx : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_appendHtml,
        mid_setVerticalAlign,
        mid_getVerticalAlign,
        mid_setVerticalAutoSize,
        mid_getVerticalAutoSize,
        mid_setTextAutoSize,
        mid_getTextAutoSize,
        mid_setIMEEnabled,
        mid_setImageSubstitutions,
        mid_updateImageSubstitution,
        mid_setNoTranslate,
        mid_getNoTranslate,
        mid_setBidirectionalTextEnabled,
        mid_getBidirectionalTextEnabled,
        mid_setSelectionTextColor,
        mid_getSelectionTextColor,
        mid_setSelectionBkgColor,
        mid_getSelectionBkgColor,
        mid_setInactiveSelectionTextColor,
        mid_getInactiveSelectionTextColor,
        mid_setInactiveSelectionBkgColor,
        mid_getInactiveSelectionBkgColor,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_gfx::TextFieldEx;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_gfx::TextFieldExTI; }
    TextFieldEx(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx & GetSelf();
public:
    void appendHtml(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    void appendHtml(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    void setVerticalAlign(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    void setVerticalAlign(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getVerticalAlign(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getVerticalAlign(Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setVerticalAutoSize(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    void setVerticalAutoSize(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getVerticalAutoSize(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getVerticalAutoSize(Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setTextAutoSize(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    void setTextAutoSize(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString getTextAutoSize(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getTextAutoSize(Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setIMEEnabled(Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    void setIMEEnabled(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    void setImageSubstitutions(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::AS3::Value &);
    void setImageSubstitutions(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::AS3::Value &);
    void updateImageSubstitution(Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void updateImageSubstitution(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl_display::BitmapData *);
    void setNoTranslate(Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    void setNoTranslate(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    bool getNoTranslate(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getNoTranslate(bool &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setBidirectionalTextEnabled(Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    void setBidirectionalTextEnabled(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, bool);
    bool getBidirectionalTextEnabled(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getBidirectionalTextEnabled(bool &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setSelectionTextColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    void setSelectionTextColor(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    unsigned long getSelectionTextColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getSelectionTextColor(unsigned long &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setSelectionBkgColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    void setSelectionBkgColor(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    unsigned long getSelectionBkgColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getSelectionBkgColor(unsigned long &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setInactiveSelectionTextColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    void setInactiveSelectionTextColor(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    unsigned long getInactiveSelectionTextColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getInactiveSelectionTextColor(unsigned long &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void setInactiveSelectionBkgColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    void setInactiveSelectionBkgColor(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextField *, unsigned long);
    unsigned long getInactiveSelectionBkgColor(Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    void getInactiveSelectionBkgColor(unsigned long &, Scaleform::GFx::AS3::Instances::fl_text::TextField *);
    const char * VALIGN_NONE;  // 0x50
    const char * VALIGN_TOP;  // 0x58
    const char * VALIGN_CENTER;  // 0x60
    const char * VALIGN_BOTTOM;  // 0x68
    const char * TEXTAUTOSZ_NONE;  // 0x70
    const char * TEXTAUTOSZ_SHRINK;  // 0x78
    const char * TEXTAUTOSZ_FIT;  // 0x80
    const char * VAUTOSIZE_NONE;  // 0x88
    const char * VAUTOSIZE_TOP;  // 0x90
    const char * VAUTOSIZE_CENTER;  // 0x98
    const char * VAUTOSIZE_BOTTOM;  // 0xa0
};

}  // namespace fl_gfx

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
