#include <stddef.h>
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_antialiastype.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_csmsettings.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_font.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_fontstyle.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_fonttype.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_gridfittype.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_statictext.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textcolortype.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textdisplaymode.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfield.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfieldautosize.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textfieldtype.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textformat.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textformatalign.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textlinemetrics.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textrenderer.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_textsnapshot.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_font.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    Object::AS3Constructor(auiValue, apValue);
    if (auiValue >= 1)
        mFont.Assign(*apValue);
    if (auiValue >= 2)
        mSize.Assign(apValue[1]);
    if (auiValue >= 3)
        mColor.Assign(apValue[2]);
    if (auiValue >= 4)
        mBold.Assign(apValue[3]);
    if (auiValue >= 5)
        mItalic.Assign(apValue[4]);
    if (auiValue >= 6)
        mUnderline.Assign(apValue[5]);
    if (auiValue >= 7)
        mUrl.Assign(apValue[6]);
    if (auiValue >= 8)
        mTarget.Assign(apValue[7]);
    if (auiValue >= 9)
        mAlign.Assign(apValue[8]);
    if (auiValue >= 10)
        mLeftMargin.Assign(apValue[9]);
    if (auiValue >= 11)
        mRightMargin.Assign(apValue[10]);
    if (auiValue >= 12)
        mIndent.Assign(apValue[11]);
    if (auiValue >= 13)
        mLeading.Assign(apValue[12]);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

AntiAliasType::AntiAliasType(ClassTraits::Traits &t) :
    Class(t), ADVANCED("advanced"), NORMAL("normal") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo AntiAliasType::mi[2] = {
    {"ADVANCED", NULL, offsetof(Classes::fl_text::AntiAliasType, ADVANCED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NORMAL", NULL, offsetof(Classes::fl_text::AntiAliasType, NORMAL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

AntiAliasType::AntiAliasType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> AntiAliasType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) AntiAliasType(vm, AS3::fl_text::AntiAliasTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::AntiAliasTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo AntiAliasTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::AntiAliasType::InstanceType),
    0, 2, 0, 0,
    "AntiAliasType", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo AntiAliasTypeCI = {
    &AntiAliasTypeTI,
    ClassTraits::fl_text::AntiAliasType::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::AntiAliasType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

CSMSettings::CSMSettings(InstanceTraits::Traits &t) :
    Object(t), fontSize(0), insideCutoff(0), outsideCutoff(0) {
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const MemberInfo CSMSettings::mi[3] = {
    {"fontSize", NULL, offsetof(Instances::fl_text::CSMSettings, fontSize), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"insideCutoff", NULL, offsetof(Instances::fl_text::CSMSettings, insideCutoff), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"outsideCutoff", NULL, offsetof(Instances::fl_text::CSMSettings, outsideCutoff), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

CSMSettings::CSMSettings(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void CSMSettings::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<CSMSettings &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

CSMSettings::CSMSettings(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> CSMSettings::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) CSMSettings(vm, AS3::fl_text::CSMSettingsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::CSMSettingsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo CSMSettingsTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::CSMSettings::InstanceType),
    0, 0, 0, 3,
    "CSMSettings", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo CSMSettingsCI = {
    &CSMSettingsTI,
    ClassTraits::fl_text::CSMSettings::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_text::CSMSettings::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::Font, Instances::fl_text::Font::mid_fontNameGet, Value> TFunc_Instances_Font_fontNameGet;
typedef ThunkFunc0<Instances::fl_text::Font, Instances::fl_text::Font::mid_fontStyleGet, Value> TFunc_Instances_Font_fontStyleGet;
typedef ThunkFunc0<Instances::fl_text::Font, Instances::fl_text::Font::mid_fontTypeGet, Value> TFunc_Instances_Font_fontTypeGet;
typedef ThunkFunc1<Instances::fl_text::Font, Instances::fl_text::Font::mid_hasGlyphs, bool, const ASString &>
    TFunc_Instances_Font_hasGlyphs;

template <> const TFunc_Instances_Font_fontNameGet::TMethod TFunc_Instances_Font_fontNameGet::Method
    = &Instances::fl_text::Font::fontNameGet;
template <> const TFunc_Instances_Font_fontStyleGet::TMethod TFunc_Instances_Font_fontStyleGet::Method
    = &Instances::fl_text::Font::fontStyleGet;
template <> const TFunc_Instances_Font_fontTypeGet::TMethod TFunc_Instances_Font_fontTypeGet::Method
    = &Instances::fl_text::Font::fontTypeGet;
template <> const TFunc_Instances_Font_hasGlyphs::TMethod TFunc_Instances_Font_hasGlyphs::Method = &Instances::fl_text::Font::hasGlyphs;

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Instances::fl_text::Font::fontTypeGet(Scaleform::GFx::AS3::Value &result) {
    if (pFont) {
        if ((*pFont).IsDeviceFont())
            result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("device"));
        else
            result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("embedded"));
    } else if (fontType.GetLength())
        result.Assign(fontType);
    else
        result.SetNull();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void Font::InitInstance(bool abValue) {
    if (!abValue)
        Font::CreateLibraryObject();
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *Font::tit[5] = {
    NULL,
    NULL,
    NULL,
    &AS3::fl::BooleanTI, &AS3::fl::StringTI,
};

const ThunkInfo Font::ti[4] = {
    {TFunc_Instances_Font_fontNameGet::Func, &Font::tit[0], "fontName", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Font_fontStyleGet::Func, &Font::tit[1], "fontStyle", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Font_fontTypeGet::Func, &Font::tit[2], "fontType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Font_hasGlyphs::Func, &Font::tit[3], "hasGlyphs", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Font::Font(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Font::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Font &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

Font::Font(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc1<Classes::fl_text::Font, Classes::fl_text::Font::mid_enumerateFonts, SPtr<Instances::fl::Array>, bool>
    TFunc_Classes_Font_enumerateFonts;
typedef ThunkFunc1<Classes::fl_text::Font, Classes::fl_text::Font::mid_registerFont, const Value, Class *> TFunc_Classes_Font_registerFont;

template <> const TFunc_Classes_Font_enumerateFonts::TMethod TFunc_Classes_Font_enumerateFonts::Method
    = &Classes::fl_text::Font::enumerateFonts;
template <> const TFunc_Classes_Font_registerFont::TMethod TFunc_Classes_Font_registerFont::Method = &Classes::fl_text::Font::registerFont;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const TypeInfo *Font::tit[4] = {
    &AS3::fl::ArrayTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::ClassTI,
};

const ThunkInfo Font::ti[2] = {
    {TFunc_Classes_Font_enumerateFonts::Func, &Font::tit[0], "enumerateFonts", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 0, NULL},
    {TFunc_Classes_Font_registerFont::Func, &Font::tit[2], "registerFont", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

Font::Font(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Font::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Font(vm, AS3::fl_text::FontCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::FontCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo FontTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_text::Font::InstanceType),
    2, 0, 4, 0,
    "Font", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FontCI = {
    &FontTI,
    ClassTraits::fl_text::Font::MakeClassTraits,
    ClassTraits::fl_text::Font::ti,
    NULL,
    InstanceTraits::fl_text::Font::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

FontStyle::FontStyle(ClassTraits::Traits &t) :
    Class(t), BOLD("bold"), BOLD_ITALIC("boldItalic"), ITALIC("italic"), REGULAR("regular") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo FontStyle::mi[4] = {
    {"BOLD", NULL, offsetof(Classes::fl_text::FontStyle, BOLD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"BOLD_ITALIC", NULL, offsetof(Classes::fl_text::FontStyle, BOLD_ITALIC), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"ITALIC", NULL, offsetof(Classes::fl_text::FontStyle, ITALIC), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"REGULAR", NULL, offsetof(Classes::fl_text::FontStyle, REGULAR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

FontStyle::FontStyle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> FontStyle::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FontStyle(vm, AS3::fl_text::FontStyleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::FontStyleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo FontStyleTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::FontStyle::InstanceType),
    0, 4, 0, 0,
    "FontStyle", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FontStyleCI = {
    &FontStyleTI,
    ClassTraits::fl_text::FontStyle::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::FontStyle::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

FontType::FontType(ClassTraits::Traits &t) :
    Class(t), DEVICE("device"), EMBEDDED("embedded") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo FontType::mi[2] = {
    {"DEVICE", NULL, offsetof(Classes::fl_text::FontType, DEVICE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"EMBEDDED", NULL, offsetof(Classes::fl_text::FontType, EMBEDDED), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

FontType::FontType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> FontType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) FontType(vm, AS3::fl_text::FontTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::FontTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo FontTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::FontType::InstanceType),
    0, 2, 0, 0,
    "FontType", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo FontTypeCI = {
    &FontTypeTI,
    ClassTraits::fl_text::FontType::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::FontType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

GridFitType::GridFitType(ClassTraits::Traits &t) :
    Class(t), NONE("none"), PIXEL("pixel"), SUBPIXEL("subpixel") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo GridFitType::mi[3] = {
    {"NONE", NULL, offsetof(Classes::fl_text::GridFitType, NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"PIXEL", NULL, offsetof(Classes::fl_text::GridFitType, PIXEL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"SUBPIXEL", NULL, offsetof(Classes::fl_text::GridFitType, SUBPIXEL), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

GridFitType::GridFitType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> GridFitType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) GridFitType(vm, AS3::fl_text::GridFitTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::GridFitTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo GridFitTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::GridFitType::InstanceType),
    0, 3, 0, 0,
    "GridFitType", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo GridFitTypeCI = {
    &GridFitTypeTI,
    ClassTraits::fl_text::GridFitType::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::GridFitType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::StaticText, Instances::fl_text::StaticText::mid_textGet, ASString>
    TFunc_Instances_StaticText_textGet;

template <> const TFunc_Instances_StaticText_textGet::TMethod TFunc_Instances_StaticText_textGet::Method
    = &Instances::fl_text::StaticText::textGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

StaticText::StaticText(InstanceTraits::Traits &t) : DisplayObject(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *StaticText::tit[1] = {
    &AS3::fl::StringTI,
};

const ThunkInfo StaticText::ti[1] = {
    {TFunc_Instances_StaticText_textGet::Func, &StaticText::tit[0], "text", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
};

StaticText::StaticText(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {}

void StaticText::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<StaticText &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

StaticText::StaticText(VM &vm, const ClassInfo &ci) : fl_display::DisplayObject(vm, ci) {}

Pickable<Traits> StaticText::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StaticText(vm, AS3::fl_text::StaticTextCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::StaticTextCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo StaticTextTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::StaticText::InstanceType),
    0, 0, 1, 0,
    "StaticText", "flash.text", &AS3::fl_display::DisplayObjectTI,
    TypeInfo::None
};

const ClassInfo StaticTextCI = {
    &StaticTextTI,
    ClassTraits::fl_text::StaticText::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_text::StaticText::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_styleNamesGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_StyleSheet_styleNamesGet;
typedef ThunkFunc0<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_clear, const Value> TFunc_Instances_StyleSheet_clear;
typedef ThunkFunc1<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_getStyle, SPtr<Instances::fl::Object>,
                    const ASString &> TFunc_Instances_StyleSheet_getStyle;
typedef ThunkFunc1<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_parseCSS, const Value, const ASString &>
    TFunc_Instances_StyleSheet_parseCSS;
typedef ThunkFunc2<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_setStyle, const Value, const ASString &,
                    const Value &> TFunc_Instances_StyleSheet_setStyle;
typedef ThunkFunc1<Instances::fl_text::StyleSheet, Instances::fl_text::StyleSheet::mid_transform, SPtr<Instances::fl_text::TextFormat>,
                    const Value &> TFunc_Instances_StyleSheet_transform;

template <> const TFunc_Instances_StyleSheet_styleNamesGet::TMethod TFunc_Instances_StyleSheet_styleNamesGet::Method
    = &Instances::fl_text::StyleSheet::styleNamesGet;
template <> const TFunc_Instances_StyleSheet_clear::TMethod TFunc_Instances_StyleSheet_clear::Method
    = &Instances::fl_text::StyleSheet::clear;
template <> const TFunc_Instances_StyleSheet_getStyle::TMethod TFunc_Instances_StyleSheet_getStyle::Method
    = &Instances::fl_text::StyleSheet::getStyle;
template <> const TFunc_Instances_StyleSheet_parseCSS::TMethod TFunc_Instances_StyleSheet_parseCSS::Method
    = &Instances::fl_text::StyleSheet::parseCSS;
template <> const TFunc_Instances_StyleSheet_setStyle::TMethod TFunc_Instances_StyleSheet_setStyle::Method
    = &Instances::fl_text::StyleSheet::setStyle;
template <> const TFunc_Instances_StyleSheet_transform::TMethod TFunc_Instances_StyleSheet_transform::Method
    = &Instances::fl_text::StyleSheet::transform;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

StyleSheet::StyleSheet(InstanceTraits::Traits &t) : EventDispatcher(t) {}

void StyleSheet::clear(const Value &result) {
    CSS.ClearStyles();
}

SPtr<fl::Array> StyleSheet::styleNamesGet() {
    SPtr<fl::Array> result;
    styleNamesGet(result);
    return result;
}

SPtr<TextFormat> StyleSheet::transform(const Value &value) {
    SPtr<TextFormat> result;
    transform(result, value);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *StyleSheet::tit[11] = {
    &AS3::fl::ArrayTI,
    NULL,
    &AS3::fl::ObjectTI, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI, &AS3::fl::ObjectTI,
    &AS3::fl_text::TextFormatTI, &AS3::fl::ObjectTI,
};

const ThunkInfo StyleSheet::ti[6] = {
    {TFunc_Instances_StyleSheet_styleNamesGet::Func, &StyleSheet::tit[0], "styleNames", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StyleSheet_clear::Func, &StyleSheet::tit[1], "clear", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_StyleSheet_getStyle::Func, &StyleSheet::tit[2], "getStyle", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_StyleSheet_parseCSS::Func, &StyleSheet::tit[4], "parseCSS", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_StyleSheet_setStyle::Func, &StyleSheet::tit[6], "setStyle", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_StyleSheet_transform::Func, &StyleSheet::tit[9], "transform", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

StyleSheet::StyleSheet(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

void StyleSheet::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<StyleSheet &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

StyleSheet::StyleSheet(VM &vm, const ClassInfo &ci) : fl_events::EventDispatcher(vm, ci) {}

Pickable<Traits> StyleSheet::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) StyleSheet(vm, AS3::fl_text::StyleSheetCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::StyleSheetCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo StyleSheetTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject,
    sizeof(ClassTraits::fl_text::StyleSheet::InstanceType),
    0, 0, 6, 0,
    "StyleSheet", "flash.text", &AS3::fl_events::EventDispatcherTI,
    TypeInfo::None
};

const ClassInfo StyleSheetCI = {
    &StyleSheetTI,
    ClassTraits::fl_text::StyleSheet::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_text::StyleSheet::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextColorType::TextColorType(ClassTraits::Traits &t) :
    Class(t), DARK_COLOR("dark"), LIGHT_COLOR("light") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo TextColorType::mi[2] = {
    {"DARK_COLOR", NULL, offsetof(Classes::fl_text::TextColorType, DARK_COLOR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LIGHT_COLOR", NULL, offsetof(Classes::fl_text::TextColorType, LIGHT_COLOR), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextColorType::TextColorType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextColorType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextColorType(vm, AS3::fl_text::TextColorTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextColorTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextColorTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::TextColorType::InstanceType),
    0, 2, 0, 0,
    "TextColorType", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextColorTypeCI = {
    &TextColorTypeTI,
    ClassTraits::fl_text::TextColorType::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::TextColorType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextDisplayMode::TextDisplayMode(ClassTraits::Traits &t) :
    Class(t), CRT("crt"), DEFAULT("default"), LCD("lcd") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo TextDisplayMode::mi[3] = {
    {"CRT", NULL, offsetof(Classes::fl_text::TextDisplayMode, CRT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"DEFAULT", NULL, offsetof(Classes::fl_text::TextDisplayMode, DEFAULT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LCD", NULL, offsetof(Classes::fl_text::TextDisplayMode, LCD), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextDisplayMode::TextDisplayMode(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextDisplayMode::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextDisplayMode(vm, AS3::fl_text::TextDisplayModeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextDisplayModeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextDisplayModeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::TextDisplayMode::InstanceType),
    0, 3, 0, 0,
    "TextDisplayMode", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextDisplayModeCI = {
    &TextDisplayModeTI,
    ClassTraits::fl_text::TextDisplayMode::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::TextDisplayMode::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
long GetMethodDefArg<Instances::fl_text::TextField, 79, 0, long>(StringManager &) {
    return -1;
}

template <>
long GetMethodDefArg<Instances::fl_text::TextField, 79, 1, long>(StringManager &) {
    return -1;
}

template <>
long GetMethodDefArg<Instances::fl_text::TextField, 83, 1, long>(StringManager &) {
    return -1;
}

template <>
long GetMethodDefArg<Instances::fl_text::TextField, 83, 2, long>(StringManager &) {
    return -1;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_alwaysShowSelectionGet, bool>
    TFunc_Instances_TextField_alwaysShowSelectionGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_alwaysShowSelectionSet, const Value, bool>
    TFunc_Instances_TextField_alwaysShowSelectionSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_antiAliasTypeGet, ASString>
    TFunc_Instances_TextField_antiAliasTypeGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_antiAliasTypeSet, const Value, const ASString &>
    TFunc_Instances_TextField_antiAliasTypeSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_autoSizeGet, ASString>
    TFunc_Instances_TextField_autoSizeGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_autoSizeSet, const Value, const ASString &>
    TFunc_Instances_TextField_autoSizeSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_backgroundGet, bool>
    TFunc_Instances_TextField_backgroundGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_backgroundSet, const Value, bool>
    TFunc_Instances_TextField_backgroundSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_backgroundColorGet, unsigned long>
    TFunc_Instances_TextField_backgroundColorGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_backgroundColorSet, const Value, unsigned long>
    TFunc_Instances_TextField_backgroundColorSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_borderGet, bool> TFunc_Instances_TextField_borderGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_borderSet, const Value, bool>
    TFunc_Instances_TextField_borderSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_borderColorGet, unsigned long>
    TFunc_Instances_TextField_borderColorGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_borderColorSet, const Value, unsigned long>
    TFunc_Instances_TextField_borderColorSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_bottomScrollVGet, long>
    TFunc_Instances_TextField_bottomScrollVGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_caretIndexGet, long>
    TFunc_Instances_TextField_caretIndexGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_condenseWhiteGet, bool>
    TFunc_Instances_TextField_condenseWhiteGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_condenseWhiteSet, const Value, bool>
    TFunc_Instances_TextField_condenseWhiteSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_defaultTextFormatGet,
                    SPtr<Instances::fl_text::TextFormat>> TFunc_Instances_TextField_defaultTextFormatGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_defaultTextFormatSet, const Value,
                    Instances::fl_text::TextFormat *> TFunc_Instances_TextField_defaultTextFormatSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_displayAsPasswordGet, bool>
    TFunc_Instances_TextField_displayAsPasswordGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_displayAsPasswordSet, const Value, bool>
    TFunc_Instances_TextField_displayAsPasswordSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_embedFontsGet, bool>
    TFunc_Instances_TextField_embedFontsGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_embedFontsSet, const Value, bool>
    TFunc_Instances_TextField_embedFontsSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_gridFitTypeGet, ASString>
    TFunc_Instances_TextField_gridFitTypeGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_gridFitTypeSet, const Value, const ASString &>
    TFunc_Instances_TextField_gridFitTypeSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_htmlTextGet, ASString>
    TFunc_Instances_TextField_htmlTextGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_htmlTextSet, const Value, const ASString &>
    TFunc_Instances_TextField_htmlTextSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_lengthGet, long> TFunc_Instances_TextField_lengthGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_maxCharsGet, long>
    TFunc_Instances_TextField_maxCharsGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_maxCharsSet, const Value, long>
    TFunc_Instances_TextField_maxCharsSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_maxScrollHGet, long>
    TFunc_Instances_TextField_maxScrollHGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_maxScrollVGet, long>
    TFunc_Instances_TextField_maxScrollVGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_mouseWheelEnabledGet, bool>
    TFunc_Instances_TextField_mouseWheelEnabledGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_mouseWheelEnabledSet, const Value, bool>
    TFunc_Instances_TextField_mouseWheelEnabledSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_multilineGet, bool>
    TFunc_Instances_TextField_multilineGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_multilineSet, const Value, bool>
    TFunc_Instances_TextField_multilineSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_numLinesGet, long>
    TFunc_Instances_TextField_numLinesGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_restrictGet, ASString>
    TFunc_Instances_TextField_restrictGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_restrictSet, const Value, const ASString &>
    TFunc_Instances_TextField_restrictSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_scrollHGet, long> TFunc_Instances_TextField_scrollHGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_scrollHSet, const Value, long>
    TFunc_Instances_TextField_scrollHSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_scrollVGet, long> TFunc_Instances_TextField_scrollVGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_scrollVSet, const Value, long>
    TFunc_Instances_TextField_scrollVSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_selectableGet, bool>
    TFunc_Instances_TextField_selectableGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_selectableSet, const Value, bool>
    TFunc_Instances_TextField_selectableSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_selectionBeginIndexGet, long>
    TFunc_Instances_TextField_selectionBeginIndexGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_selectionEndIndexGet, long>
    TFunc_Instances_TextField_selectionEndIndexGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_sharpnessGet, double>
    TFunc_Instances_TextField_sharpnessGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_sharpnessSet, const Value, double>
    TFunc_Instances_TextField_sharpnessSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_styleSheetGet, SPtr<Instances::fl_text::StyleSheet>>
    TFunc_Instances_TextField_styleSheetGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_styleSheetSet, const Value,
                    Instances::fl_text::StyleSheet *> TFunc_Instances_TextField_styleSheetSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textGet, ASString> TFunc_Instances_TextField_textGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textSet, const Value, const ASString &>
    TFunc_Instances_TextField_textSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textColorGet, unsigned long>
    TFunc_Instances_TextField_textColorGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textColorSet, const Value, unsigned long>
    TFunc_Instances_TextField_textColorSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textHeightGet, double>
    TFunc_Instances_TextField_textHeightGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_textWidthGet, double>
    TFunc_Instances_TextField_textWidthGet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_thicknessGet, double>
    TFunc_Instances_TextField_thicknessGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_thicknessSet, const Value, double>
    TFunc_Instances_TextField_thicknessSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_typeGet, ASString> TFunc_Instances_TextField_typeGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_typeSet, const Value, const ASString &>
    TFunc_Instances_TextField_typeSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_useRichTextClipboardGet, bool>
    TFunc_Instances_TextField_useRichTextClipboardGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_useRichTextClipboardSet, const Value, bool>
    TFunc_Instances_TextField_useRichTextClipboardSet;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_wordWrapGet, bool>
    TFunc_Instances_TextField_wordWrapGet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_wordWrapSet, const Value, bool>
    TFunc_Instances_TextField_wordWrapSet;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_appendText, const Value, const ASString &>
    TFunc_Instances_TextField_appendText;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getCharBoundaries,
                    SPtr<Instances::fl_geom::Rectangle>, long> TFunc_Instances_TextField_getCharBoundaries;
typedef ThunkFunc2<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getCharIndexAtPoint, long, double, double>
    TFunc_Instances_TextField_getCharIndexAtPoint;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getFirstCharInParagraph, long, long>
    TFunc_Instances_TextField_getFirstCharInParagraph;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getImageReference,
                    SPtr<Instances::fl_display::DisplayObject>, const ASString &> TFunc_Instances_TextField_getImageReference;
typedef ThunkFunc2<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineIndexAtPoint, long, double, double>
    TFunc_Instances_TextField_getLineIndexAtPoint;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineIndexOfChar, long, long>
    TFunc_Instances_TextField_getLineIndexOfChar;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineLength, long, long>
    TFunc_Instances_TextField_getLineLength;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineMetrics,
                    SPtr<Instances::fl_text::TextLineMetrics>, long> TFunc_Instances_TextField_getLineMetrics;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineOffset, long, long>
    TFunc_Instances_TextField_getLineOffset;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getLineText, ASString, long>
    TFunc_Instances_TextField_getLineText;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getParagraphLength, long, long>
    TFunc_Instances_TextField_getParagraphLength;
typedef ThunkFunc2<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_getTextFormat,
                    SPtr<Instances::fl_text::TextFormat>, long, long> TFunc_Instances_TextField_getTextFormat;
typedef ThunkFunc1<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_replaceSelectedText, const Value, const ASString &>
    TFunc_Instances_TextField_replaceSelectedText;
typedef ThunkFunc3<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_replaceText, const Value, long, long,
                    const ASString &> TFunc_Instances_TextField_replaceText;
typedef ThunkFunc2<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_setSelection, const Value, long, long>
    TFunc_Instances_TextField_setSelection;
typedef ThunkFunc3<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_setTextFormat, const Value,
                    Instances::fl_text::TextFormat *, long, long> TFunc_Instances_TextField_setTextFormat;
typedef ThunkFunc0<Instances::fl_text::TextField, Instances::fl_text::TextField::mid_contextMenuGet,
                    SPtr<Instances::fl_display::NativeMenu>>
    TFunc_Instances_TextField_contextMenuGet;

template <> const TFunc_Instances_TextField_alwaysShowSelectionGet::TMethod TFunc_Instances_TextField_alwaysShowSelectionGet::Method
    = &Instances::fl_text::TextField::alwaysShowSelectionGet;
template <> const TFunc_Instances_TextField_alwaysShowSelectionSet::TMethod TFunc_Instances_TextField_alwaysShowSelectionSet::Method
    = &Instances::fl_text::TextField::alwaysShowSelectionSet;
template <> const TFunc_Instances_TextField_antiAliasTypeGet::TMethod TFunc_Instances_TextField_antiAliasTypeGet::Method
    = &Instances::fl_text::TextField::antiAliasTypeGet;
template <> const TFunc_Instances_TextField_antiAliasTypeSet::TMethod TFunc_Instances_TextField_antiAliasTypeSet::Method
    = &Instances::fl_text::TextField::antiAliasTypeSet;
template <> const TFunc_Instances_TextField_autoSizeGet::TMethod TFunc_Instances_TextField_autoSizeGet::Method
    = &Instances::fl_text::TextField::autoSizeGet;
template <> const TFunc_Instances_TextField_autoSizeSet::TMethod TFunc_Instances_TextField_autoSizeSet::Method
    = &Instances::fl_text::TextField::autoSizeSet;
template <> const TFunc_Instances_TextField_backgroundGet::TMethod TFunc_Instances_TextField_backgroundGet::Method
    = &Instances::fl_text::TextField::backgroundGet;
template <> const TFunc_Instances_TextField_backgroundSet::TMethod TFunc_Instances_TextField_backgroundSet::Method
    = &Instances::fl_text::TextField::backgroundSet;
template <> const TFunc_Instances_TextField_backgroundColorGet::TMethod TFunc_Instances_TextField_backgroundColorGet::Method
    = &Instances::fl_text::TextField::backgroundColorGet;
template <> const TFunc_Instances_TextField_backgroundColorSet::TMethod TFunc_Instances_TextField_backgroundColorSet::Method
    = &Instances::fl_text::TextField::backgroundColorSet;
template <> const TFunc_Instances_TextField_borderGet::TMethod TFunc_Instances_TextField_borderGet::Method
    = &Instances::fl_text::TextField::borderGet;
template <> const TFunc_Instances_TextField_borderSet::TMethod TFunc_Instances_TextField_borderSet::Method
    = &Instances::fl_text::TextField::borderSet;
template <> const TFunc_Instances_TextField_borderColorGet::TMethod TFunc_Instances_TextField_borderColorGet::Method
    = &Instances::fl_text::TextField::borderColorGet;
template <> const TFunc_Instances_TextField_borderColorSet::TMethod TFunc_Instances_TextField_borderColorSet::Method
    = &Instances::fl_text::TextField::borderColorSet;
template <> const TFunc_Instances_TextField_bottomScrollVGet::TMethod TFunc_Instances_TextField_bottomScrollVGet::Method
    = &Instances::fl_text::TextField::bottomScrollVGet;
template <> const TFunc_Instances_TextField_caretIndexGet::TMethod TFunc_Instances_TextField_caretIndexGet::Method
    = &Instances::fl_text::TextField::caretIndexGet;
template <> const TFunc_Instances_TextField_condenseWhiteGet::TMethod TFunc_Instances_TextField_condenseWhiteGet::Method
    = &Instances::fl_text::TextField::condenseWhiteGet;
template <> const TFunc_Instances_TextField_condenseWhiteSet::TMethod TFunc_Instances_TextField_condenseWhiteSet::Method
    = &Instances::fl_text::TextField::condenseWhiteSet;
template <> const TFunc_Instances_TextField_defaultTextFormatGet::TMethod TFunc_Instances_TextField_defaultTextFormatGet::Method
    = &Instances::fl_text::TextField::defaultTextFormatGet;
template <> const TFunc_Instances_TextField_defaultTextFormatSet::TMethod TFunc_Instances_TextField_defaultTextFormatSet::Method
    = &Instances::fl_text::TextField::defaultTextFormatSet;
template <> const TFunc_Instances_TextField_displayAsPasswordGet::TMethod TFunc_Instances_TextField_displayAsPasswordGet::Method
    = &Instances::fl_text::TextField::displayAsPasswordGet;
template <> const TFunc_Instances_TextField_displayAsPasswordSet::TMethod TFunc_Instances_TextField_displayAsPasswordSet::Method
    = &Instances::fl_text::TextField::displayAsPasswordSet;
template <> const TFunc_Instances_TextField_embedFontsGet::TMethod TFunc_Instances_TextField_embedFontsGet::Method
    = &Instances::fl_text::TextField::embedFontsGet;
template <> const TFunc_Instances_TextField_embedFontsSet::TMethod TFunc_Instances_TextField_embedFontsSet::Method
    = &Instances::fl_text::TextField::embedFontsSet;
template <> const TFunc_Instances_TextField_gridFitTypeGet::TMethod TFunc_Instances_TextField_gridFitTypeGet::Method
    = &Instances::fl_text::TextField::gridFitTypeGet;
template <> const TFunc_Instances_TextField_gridFitTypeSet::TMethod TFunc_Instances_TextField_gridFitTypeSet::Method
    = &Instances::fl_text::TextField::gridFitTypeSet;
template <> const TFunc_Instances_TextField_htmlTextGet::TMethod TFunc_Instances_TextField_htmlTextGet::Method
    = &Instances::fl_text::TextField::htmlTextGet;
template <> const TFunc_Instances_TextField_htmlTextSet::TMethod TFunc_Instances_TextField_htmlTextSet::Method
    = &Instances::fl_text::TextField::htmlTextSet;
template <> const TFunc_Instances_TextField_lengthGet::TMethod TFunc_Instances_TextField_lengthGet::Method
    = &Instances::fl_text::TextField::lengthGet;
template <> const TFunc_Instances_TextField_maxCharsGet::TMethod TFunc_Instances_TextField_maxCharsGet::Method
    = &Instances::fl_text::TextField::maxCharsGet;
template <> const TFunc_Instances_TextField_maxCharsSet::TMethod TFunc_Instances_TextField_maxCharsSet::Method
    = &Instances::fl_text::TextField::maxCharsSet;
template <> const TFunc_Instances_TextField_maxScrollHGet::TMethod TFunc_Instances_TextField_maxScrollHGet::Method
    = &Instances::fl_text::TextField::maxScrollHGet;
template <> const TFunc_Instances_TextField_maxScrollVGet::TMethod TFunc_Instances_TextField_maxScrollVGet::Method
    = &Instances::fl_text::TextField::maxScrollVGet;
template <> const TFunc_Instances_TextField_mouseWheelEnabledGet::TMethod TFunc_Instances_TextField_mouseWheelEnabledGet::Method
    = &Instances::fl_text::TextField::mouseWheelEnabledGet;
template <> const TFunc_Instances_TextField_mouseWheelEnabledSet::TMethod TFunc_Instances_TextField_mouseWheelEnabledSet::Method
    = &Instances::fl_text::TextField::mouseWheelEnabledSet;
template <> const TFunc_Instances_TextField_multilineGet::TMethod TFunc_Instances_TextField_multilineGet::Method
    = &Instances::fl_text::TextField::multilineGet;
template <> const TFunc_Instances_TextField_multilineSet::TMethod TFunc_Instances_TextField_multilineSet::Method
    = &Instances::fl_text::TextField::multilineSet;
template <> const TFunc_Instances_TextField_numLinesGet::TMethod TFunc_Instances_TextField_numLinesGet::Method
    = &Instances::fl_text::TextField::numLinesGet;
template <> const TFunc_Instances_TextField_restrictGet::TMethod TFunc_Instances_TextField_restrictGet::Method
    = &Instances::fl_text::TextField::restrictGet;
template <> const TFunc_Instances_TextField_restrictSet::TMethod TFunc_Instances_TextField_restrictSet::Method
    = &Instances::fl_text::TextField::restrictSet;
template <> const TFunc_Instances_TextField_scrollHGet::TMethod TFunc_Instances_TextField_scrollHGet::Method
    = &Instances::fl_text::TextField::scrollHGet;
template <> const TFunc_Instances_TextField_scrollHSet::TMethod TFunc_Instances_TextField_scrollHSet::Method
    = &Instances::fl_text::TextField::scrollHSet;
template <> const TFunc_Instances_TextField_scrollVGet::TMethod TFunc_Instances_TextField_scrollVGet::Method
    = &Instances::fl_text::TextField::scrollVGet;
template <> const TFunc_Instances_TextField_scrollVSet::TMethod TFunc_Instances_TextField_scrollVSet::Method
    = &Instances::fl_text::TextField::scrollVSet;
template <> const TFunc_Instances_TextField_selectableGet::TMethod TFunc_Instances_TextField_selectableGet::Method
    = &Instances::fl_text::TextField::selectableGet;
template <> const TFunc_Instances_TextField_selectableSet::TMethod TFunc_Instances_TextField_selectableSet::Method
    = &Instances::fl_text::TextField::selectableSet;
template <> const TFunc_Instances_TextField_selectionBeginIndexGet::TMethod TFunc_Instances_TextField_selectionBeginIndexGet::Method
    = &Instances::fl_text::TextField::selectionBeginIndexGet;
template <> const TFunc_Instances_TextField_selectionEndIndexGet::TMethod TFunc_Instances_TextField_selectionEndIndexGet::Method
    = &Instances::fl_text::TextField::selectionEndIndexGet;
template <> const TFunc_Instances_TextField_sharpnessGet::TMethod TFunc_Instances_TextField_sharpnessGet::Method
    = &Instances::fl_text::TextField::sharpnessGet;
template <> const TFunc_Instances_TextField_sharpnessSet::TMethod TFunc_Instances_TextField_sharpnessSet::Method
    = &Instances::fl_text::TextField::sharpnessSet;
template <> const TFunc_Instances_TextField_styleSheetGet::TMethod TFunc_Instances_TextField_styleSheetGet::Method
    = &Instances::fl_text::TextField::styleSheetGet;
template <> const TFunc_Instances_TextField_styleSheetSet::TMethod TFunc_Instances_TextField_styleSheetSet::Method
    = &Instances::fl_text::TextField::styleSheetSet;
template <> const TFunc_Instances_TextField_textGet::TMethod TFunc_Instances_TextField_textGet::Method
    = &Instances::fl_text::TextField::textGet;
template <> const TFunc_Instances_TextField_textSet::TMethod TFunc_Instances_TextField_textSet::Method
    = &Instances::fl_text::TextField::textSet;
template <> const TFunc_Instances_TextField_textColorGet::TMethod TFunc_Instances_TextField_textColorGet::Method
    = &Instances::fl_text::TextField::textColorGet;
template <> const TFunc_Instances_TextField_textColorSet::TMethod TFunc_Instances_TextField_textColorSet::Method
    = &Instances::fl_text::TextField::textColorSet;
template <> const TFunc_Instances_TextField_textHeightGet::TMethod TFunc_Instances_TextField_textHeightGet::Method
    = &Instances::fl_text::TextField::textHeightGet;
template <> const TFunc_Instances_TextField_textWidthGet::TMethod TFunc_Instances_TextField_textWidthGet::Method
    = &Instances::fl_text::TextField::textWidthGet;
template <> const TFunc_Instances_TextField_thicknessGet::TMethod TFunc_Instances_TextField_thicknessGet::Method
    = &Instances::fl_text::TextField::thicknessGet;
template <> const TFunc_Instances_TextField_thicknessSet::TMethod TFunc_Instances_TextField_thicknessSet::Method
    = &Instances::fl_text::TextField::thicknessSet;
template <> const TFunc_Instances_TextField_typeGet::TMethod TFunc_Instances_TextField_typeGet::Method
    = &Instances::fl_text::TextField::typeGet;
template <> const TFunc_Instances_TextField_typeSet::TMethod TFunc_Instances_TextField_typeSet::Method
    = &Instances::fl_text::TextField::typeSet;
template <> const TFunc_Instances_TextField_useRichTextClipboardGet::TMethod TFunc_Instances_TextField_useRichTextClipboardGet::Method
    = &Instances::fl_text::TextField::useRichTextClipboardGet;
template <> const TFunc_Instances_TextField_useRichTextClipboardSet::TMethod TFunc_Instances_TextField_useRichTextClipboardSet::Method
    = &Instances::fl_text::TextField::useRichTextClipboardSet;
template <> const TFunc_Instances_TextField_wordWrapGet::TMethod TFunc_Instances_TextField_wordWrapGet::Method
    = &Instances::fl_text::TextField::wordWrapGet;
template <> const TFunc_Instances_TextField_wordWrapSet::TMethod TFunc_Instances_TextField_wordWrapSet::Method
    = &Instances::fl_text::TextField::wordWrapSet;
template <> const TFunc_Instances_TextField_appendText::TMethod TFunc_Instances_TextField_appendText::Method
    = &Instances::fl_text::TextField::appendText;
template <> const TFunc_Instances_TextField_getCharBoundaries::TMethod TFunc_Instances_TextField_getCharBoundaries::Method
    = &Instances::fl_text::TextField::getCharBoundaries;
template <> const TFunc_Instances_TextField_getCharIndexAtPoint::TMethod TFunc_Instances_TextField_getCharIndexAtPoint::Method
    = &Instances::fl_text::TextField::getCharIndexAtPoint;
template <> const TFunc_Instances_TextField_getFirstCharInParagraph::TMethod TFunc_Instances_TextField_getFirstCharInParagraph::Method
    = &Instances::fl_text::TextField::getFirstCharInParagraph;
template <> const TFunc_Instances_TextField_getImageReference::TMethod TFunc_Instances_TextField_getImageReference::Method
    = &Instances::fl_text::TextField::getImageReference;
template <> const TFunc_Instances_TextField_getLineIndexAtPoint::TMethod TFunc_Instances_TextField_getLineIndexAtPoint::Method
    = &Instances::fl_text::TextField::getLineIndexAtPoint;
template <> const TFunc_Instances_TextField_getLineIndexOfChar::TMethod TFunc_Instances_TextField_getLineIndexOfChar::Method
    = &Instances::fl_text::TextField::getLineIndexOfChar;
template <> const TFunc_Instances_TextField_getLineLength::TMethod TFunc_Instances_TextField_getLineLength::Method
    = &Instances::fl_text::TextField::getLineLength;
template <> const TFunc_Instances_TextField_getLineMetrics::TMethod TFunc_Instances_TextField_getLineMetrics::Method
    = &Instances::fl_text::TextField::getLineMetrics;
template <> const TFunc_Instances_TextField_getLineOffset::TMethod TFunc_Instances_TextField_getLineOffset::Method
    = &Instances::fl_text::TextField::getLineOffset;
template <> const TFunc_Instances_TextField_getLineText::TMethod TFunc_Instances_TextField_getLineText::Method
    = &Instances::fl_text::TextField::getLineText;
template <> const TFunc_Instances_TextField_getParagraphLength::TMethod TFunc_Instances_TextField_getParagraphLength::Method
    = &Instances::fl_text::TextField::getParagraphLength;
template <> const TFunc_Instances_TextField_getTextFormat::TMethod TFunc_Instances_TextField_getTextFormat::Method
    = &Instances::fl_text::TextField::getTextFormat;
template <> const TFunc_Instances_TextField_replaceSelectedText::TMethod TFunc_Instances_TextField_replaceSelectedText::Method
    = &Instances::fl_text::TextField::replaceSelectedText;
template <> const TFunc_Instances_TextField_replaceText::TMethod TFunc_Instances_TextField_replaceText::Method
    = &Instances::fl_text::TextField::replaceText;
template <> const TFunc_Instances_TextField_setSelection::TMethod TFunc_Instances_TextField_setSelection::Method
    = &Instances::fl_text::TextField::setSelection;
template <> const TFunc_Instances_TextField_setTextFormat::TMethod TFunc_Instances_TextField_setTextFormat::Method
    = &Instances::fl_text::TextField::setTextFormat;
template <> const TFunc_Instances_TextField_contextMenuGet::TMethod TFunc_Instances_TextField_contextMenuGet::Method = &Instances::fl_text::TextField::contextMenuGet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

TextField::TextField(InstanceTraits::Traits &t) : InteractiveObject(t) {}

void TextField::contextMenuGet(SPtr<fl_display::NativeMenu> &) {
    WARN_NOT_IMPLEMENTED("instance::TextField::contextMenuGet");
}

void TextField::gridFitTypeGet(ASString &) {
    WARN_NOT_IMPLEMENTED("TextField::gridFitTypeGet");
}

void TextField::gridFitTypeSet(const Value &, const ASString &) {
    WARN_NOT_IMPLEMENTED("TextField::gridFitTypeSet");
}

void TextField::sharpnessGet(double &) {
    WARN_NOT_IMPLEMENTED("TextField::sharpnessGet");
}

void TextField::sharpnessSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("TextField::sharpnessSet");
}

void TextField::thicknessGet(double &) {
    WARN_NOT_IMPLEMENTED("TextField::thicknessGet");
}

void TextField::thicknessSet(const Value &, double) {
    WARN_NOT_IMPLEMENTED("TextField::thicknessSet");
}

void TextField::getImageReference(SPtr<fl_display::DisplayObject> &, const ASString &) {
    WARN_NOT_IMPLEMENTED("TextField::getImageReference");
}

SPtr<fl_geom::Rectangle> TextField::getCharBoundaries(long value) {
    SPtr<fl_geom::Rectangle> result;
    getCharBoundaries(result, value);
    return result;
}

SPtr<fl_display::DisplayObject> TextField::getImageReference(const ASString &) {
    SPtr<fl_display::DisplayObject> result;
    WARN_NOT_IMPLEMENTED("TextField::getImageReference");
    return result;
}

SPtr<TextLineMetrics> TextField::getLineMetrics(long value) {
    SPtr<TextLineMetrics> result;
    getLineMetrics(result, value);
    return result;
}

SPtr<TextFormat> TextField::getTextFormat(long a1, long a2) {
    SPtr<TextFormat> result;
    getTextFormat(result, a1, a2);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *TextField::tit[136] = {
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl_text::TextFormatTI,
    NULL, &AS3::fl_text::TextFormatTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    NULL, &AS3::fl::int_TI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::int_TI,
    &AS3::fl::int_TI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_text::StyleSheetTI,
    NULL, &AS3::fl_text::StyleSheetTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::BooleanTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl_display::DisplayObjectTI, &AS3::fl::StringTI,
    &AS3::fl::int_TI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl_text::TextLineMetricsTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::StringTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl_text::TextFormatTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::StringTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI,
    NULL, &AS3::fl_text::TextFormatTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
};

const Abc::ConstValue TextField::dva[4] = {
    {Abc::CONSTANT_Int, 4}, {Abc::CONSTANT_Int, 4}, {Abc::CONSTANT_Int, 4}, {Abc::CONSTANT_Int, 4},
};

const ThunkInfo TextField::ti[83] = {
    {TFunc_Instances_TextField_alwaysShowSelectionGet::Func, &TextField::tit[0], "alwaysShowSelection", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_TextField_alwaysShowSelectionSet::Func, &TextField::tit[1], "alwaysShowSelection", NULL, Abc::NS_Public, CT_Set, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TextField_antiAliasTypeGet::Func, &TextField::tit[3], "antiAliasType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_antiAliasTypeSet::Func, &TextField::tit[4], "antiAliasType", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_autoSizeGet::Func, &TextField::tit[6], "autoSize", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_autoSizeSet::Func, &TextField::tit[7], "autoSize", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_backgroundGet::Func, &TextField::tit[9], "background", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_backgroundSet::Func, &TextField::tit[10], "background", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_backgroundColorGet::Func, &TextField::tit[12], "backgroundColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0,
     0, NULL},
    {TFunc_Instances_TextField_backgroundColorSet::Func, &TextField::tit[13], "backgroundColor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_TextField_borderGet::Func, &TextField::tit[15], "border", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_borderSet::Func, &TextField::tit[16], "border", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_borderColorGet::Func, &TextField::tit[18], "borderColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_borderColorSet::Func, &TextField::tit[19], "borderColor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_bottomScrollVGet::Func, &TextField::tit[21], "bottomScrollV", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_TextField_caretIndexGet::Func, &TextField::tit[22], "caretIndex", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_condenseWhiteGet::Func, &TextField::tit[23], "condenseWhite", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_TextField_condenseWhiteSet::Func, &TextField::tit[24], "condenseWhite", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TextField_defaultTextFormatGet::Func, &TextField::tit[26], "defaultTextFormat", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TextField_defaultTextFormatSet::Func, &TextField::tit[27], "defaultTextFormat", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_TextField_displayAsPasswordGet::Func, &TextField::tit[29], "displayAsPassword", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TextField_displayAsPasswordSet::Func, &TextField::tit[30], "displayAsPassword", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_TextField_embedFontsGet::Func, &TextField::tit[32], "embedFonts", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_embedFontsSet::Func, &TextField::tit[33], "embedFonts", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_gridFitTypeGet::Func, &TextField::tit[35], "gridFitType", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_gridFitTypeSet::Func, &TextField::tit[36], "gridFitType", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_htmlTextGet::Func, &TextField::tit[38], "htmlText", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_htmlTextSet::Func, &TextField::tit[39], "htmlText", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_lengthGet::Func, &TextField::tit[41], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_maxCharsGet::Func, &TextField::tit[42], "maxChars", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_maxCharsSet::Func, &TextField::tit[43], "maxChars", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_maxScrollHGet::Func, &TextField::tit[45], "maxScrollH", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_maxScrollVGet::Func, &TextField::tit[46], "maxScrollV", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_mouseWheelEnabledGet::Func, &TextField::tit[47], "mouseWheelEnabled", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TextField_mouseWheelEnabledSet::Func, &TextField::tit[48], "mouseWheelEnabled", NULL, Abc::NS_Public, CT_Set, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_TextField_multilineGet::Func, &TextField::tit[50], "multiline", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_multilineSet::Func, &TextField::tit[51], "multiline", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_numLinesGet::Func, &TextField::tit[53], "numLines", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_restrictGet::Func, &TextField::tit[54], "restrict", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_restrictSet::Func, &TextField::tit[55], "restrict", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_scrollHGet::Func, &TextField::tit[57], "scrollH", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_scrollHSet::Func, &TextField::tit[58], "scrollH", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_scrollVGet::Func, &TextField::tit[60], "scrollV", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_scrollVSet::Func, &TextField::tit[61], "scrollV", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_selectableGet::Func, &TextField::tit[63], "selectable", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_selectableSet::Func, &TextField::tit[64], "selectable", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_selectionBeginIndexGet::Func, &TextField::tit[66], "selectionBeginIndex", NULL, Abc::NS_Public, CT_Get, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_TextField_selectionEndIndexGet::Func, &TextField::tit[67], "selectionEndIndex", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_TextField_sharpnessGet::Func, &TextField::tit[68], "sharpness", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_sharpnessSet::Func, &TextField::tit[69], "sharpness", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_styleSheetGet::Func, &TextField::tit[71], "styleSheet", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_styleSheetSet::Func, &TextField::tit[72], "styleSheet", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_textGet::Func, &TextField::tit[74], "text", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_textSet::Func, &TextField::tit[75], "text", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_textColorGet::Func, &TextField::tit[77], "textColor", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_textColorSet::Func, &TextField::tit[78], "textColor", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_textHeightGet::Func, &TextField::tit[80], "textHeight", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_textWidthGet::Func, &TextField::tit[81], "textWidth", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_thicknessGet::Func, &TextField::tit[82], "thickness", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_thicknessSet::Func, &TextField::tit[83], "thickness", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_typeGet::Func, &TextField::tit[85], "type", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_typeSet::Func, &TextField::tit[86], "type", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_useRichTextClipboardGet::Func, &TextField::tit[88], "useRichTextClipboard", NULL, Abc::NS_Public, CT_Get,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_useRichTextClipboardSet::Func, &TextField::tit[89], "useRichTextClipboard", NULL, Abc::NS_Public, CT_Set,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_wordWrapGet::Func, &TextField::tit[91], "wordWrap", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextField_wordWrapSet::Func, &TextField::tit[92], "wordWrap", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_appendText::Func, &TextField::tit[94], "appendText", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_getCharBoundaries::Func, &TextField::tit[96], "getCharBoundaries", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_TextField_getCharIndexAtPoint::Func, &TextField::tit[98], "getCharIndexAtPoint", NULL, Abc::NS_Public, CT_Method, 2,
     2, 0, 0, NULL},
    {TFunc_Instances_TextField_getFirstCharInParagraph::Func, &TextField::tit[101], "getFirstCharInParagraph", NULL, Abc::NS_Public,
     CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_getImageReference::Func, &TextField::tit[103], "getImageReference", NULL, Abc::NS_Public, CT_Method, 1, 1,
     0, 0, NULL},
    {TFunc_Instances_TextField_getLineIndexAtPoint::Func, &TextField::tit[105], "getLineIndexAtPoint", NULL, Abc::NS_Public, CT_Method,
     2, 2, 0, 0, NULL},
    {TFunc_Instances_TextField_getLineIndexOfChar::Func, &TextField::tit[108], "getLineIndexOfChar", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TextField_getLineLength::Func, &TextField::tit[110], "getLineLength", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TextField_getLineMetrics::Func, &TextField::tit[112], "getLineMetrics", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TextField_getLineOffset::Func, &TextField::tit[114], "getLineOffset", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TextField_getLineText::Func, &TextField::tit[116], "getLineText", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_getParagraphLength::Func, &TextField::tit[118], "getParagraphLength", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_TextField_getTextFormat::Func, &TextField::tit[120], "getTextFormat", NULL, Abc::NS_Public, CT_Method, 0, 2, 0, 2,
     &TextField::dva[0]},
    {TFunc_Instances_TextField_replaceSelectedText::Func, &TextField::tit[123], "replaceSelectedText", NULL, Abc::NS_Public, CT_Method,
     1, 1, 0, 0, NULL},
    {TFunc_Instances_TextField_replaceText::Func, &TextField::tit[125], "replaceText", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_TextField_setSelection::Func, &TextField::tit[129], "setSelection", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_TextField_setTextFormat::Func, &TextField::tit[132], "setTextFormat", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 2,
     &TextField::dva[2]},
};

TextField::TextField(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {}

void TextField::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextField &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextField::TextField(VM &vm, const ClassInfo &ci) : fl_display::InteractiveObject(vm, ci) {}

Pickable<Traits> TextField::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextField(vm, AS3::fl_text::TextFieldCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextFieldCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextFieldTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_text::TextField::InstanceType),
    0, 0, 83, 0,
    "TextField", "flash.text", &AS3::fl_display::InteractiveObjectTI,
    TypeInfo::None
};

const ClassInfo TextFieldCI = {
    &TextFieldTI,
    ClassTraits::fl_text::TextField::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_text::TextField::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextFieldAutoSize::TextFieldAutoSize(ClassTraits::Traits &t) :
    Class(t), CENTER("center"), LEFT("left"), NONE("none"), RIGHT("right") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo TextFieldAutoSize::mi[4] = {
    {"CENTER", NULL, offsetof(Classes::fl_text::TextFieldAutoSize, CENTER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LEFT", NULL, offsetof(Classes::fl_text::TextFieldAutoSize, LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"NONE", NULL, offsetof(Classes::fl_text::TextFieldAutoSize, NONE), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT", NULL, offsetof(Classes::fl_text::TextFieldAutoSize, RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextFieldAutoSize::TextFieldAutoSize(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextFieldAutoSize::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextFieldAutoSize(vm, AS3::fl_text::TextFieldAutoSizeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextFieldAutoSizeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextFieldAutoSizeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::TextFieldAutoSize::InstanceType),
    0, 4, 0, 0,
    "TextFieldAutoSize", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextFieldAutoSizeCI = {
    &TextFieldAutoSizeTI,
    ClassTraits::fl_text::TextFieldAutoSize::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::TextFieldAutoSize::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextFieldType::TextFieldType(ClassTraits::Traits &t) :
    Class(t), DYNAMIC("dynamic"), INPUT("input") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo TextFieldType::mi[2] = {
    {"DYNAMIC", NULL, offsetof(Classes::fl_text::TextFieldType, DYNAMIC), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"INPUT", NULL, offsetof(Classes::fl_text::TextFieldType, INPUT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextFieldType::TextFieldType(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextFieldType::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextFieldType(vm, AS3::fl_text::TextFieldTypeCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextFieldTypeCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextFieldTypeTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::TextFieldType::InstanceType),
    0, 2, 0, 0,
    "TextFieldType", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextFieldTypeCI = {
    &TextFieldTypeTI,
    ClassTraits::fl_text::TextFieldType::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::TextFieldType::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_alignGet, ASString>
    TFunc_Instances_TextFormat_alignGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_alignSet, const Value, const ASString &>
    TFunc_Instances_TextFormat_alignSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_blockIndentGet, Value>
    TFunc_Instances_TextFormat_blockIndentGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_blockIndentSet, const Value, const Value &>
    TFunc_Instances_TextFormat_blockIndentSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_boldGet, Value> TFunc_Instances_TextFormat_boldGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_boldSet, const Value, const Value &>
    TFunc_Instances_TextFormat_boldSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_bulletGet, Value>
    TFunc_Instances_TextFormat_bulletGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_bulletSet, const Value, const Value &>
    TFunc_Instances_TextFormat_bulletSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_colorGet, Value> TFunc_Instances_TextFormat_colorGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_colorSet, const Value, const Value &>
    TFunc_Instances_TextFormat_colorSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_fontGet, ASString>
    TFunc_Instances_TextFormat_fontGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_fontSet, const Value, const ASString &>
    TFunc_Instances_TextFormat_fontSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_indentGet, Value>
    TFunc_Instances_TextFormat_indentGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_indentSet, const Value, const Value &>
    TFunc_Instances_TextFormat_indentSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_italicGet, Value>
    TFunc_Instances_TextFormat_italicGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_italicSet, const Value, const Value &>
    TFunc_Instances_TextFormat_italicSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_kerningGet, Value>
    TFunc_Instances_TextFormat_kerningGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_kerningSet, const Value, const Value &>
    TFunc_Instances_TextFormat_kerningSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_leadingGet, Value>
    TFunc_Instances_TextFormat_leadingGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_leadingSet, const Value, const Value &>
    TFunc_Instances_TextFormat_leadingSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_leftMarginGet, Value>
    TFunc_Instances_TextFormat_leftMarginGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_leftMarginSet, const Value, const Value &>
    TFunc_Instances_TextFormat_leftMarginSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_letterSpacingGet, Value>
    TFunc_Instances_TextFormat_letterSpacingGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_letterSpacingSet, const Value, const Value &>
    TFunc_Instances_TextFormat_letterSpacingSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_rightMarginGet, Value>
    TFunc_Instances_TextFormat_rightMarginGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_rightMarginSet, const Value, const Value &>
    TFunc_Instances_TextFormat_rightMarginSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_sizeGet, Value> TFunc_Instances_TextFormat_sizeGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_sizeSet, const Value, const Value &>
    TFunc_Instances_TextFormat_sizeSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_tabStopsGet, SPtr<Instances::fl::Array>>
    TFunc_Instances_TextFormat_tabStopsGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_tabStopsSet, const Value, Instances::fl::Array *>
    TFunc_Instances_TextFormat_tabStopsSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_targetGet, ASString>
    TFunc_Instances_TextFormat_targetGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_targetSet, const Value, const ASString &>
    TFunc_Instances_TextFormat_targetSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_underlineGet, Value>
    TFunc_Instances_TextFormat_underlineGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_underlineSet, const Value, const Value &>
    TFunc_Instances_TextFormat_underlineSet;
typedef ThunkFunc0<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_urlGet, ASString> TFunc_Instances_TextFormat_urlGet;
typedef ThunkFunc1<Instances::fl_text::TextFormat, Instances::fl_text::TextFormat::mid_urlSet, const Value, const ASString &>
    TFunc_Instances_TextFormat_urlSet;

template <> const TFunc_Instances_TextFormat_alignGet::TMethod TFunc_Instances_TextFormat_alignGet::Method
    = &Instances::fl_text::TextFormat::alignGet;
template <> const TFunc_Instances_TextFormat_alignSet::TMethod TFunc_Instances_TextFormat_alignSet::Method
    = &Instances::fl_text::TextFormat::alignSet;
template <> const TFunc_Instances_TextFormat_blockIndentGet::TMethod TFunc_Instances_TextFormat_blockIndentGet::Method
    = &Instances::fl_text::TextFormat::blockIndentGet;
template <> const TFunc_Instances_TextFormat_blockIndentSet::TMethod TFunc_Instances_TextFormat_blockIndentSet::Method
    = &Instances::fl_text::TextFormat::blockIndentSet;
template <> const TFunc_Instances_TextFormat_boldGet::TMethod TFunc_Instances_TextFormat_boldGet::Method
    = &Instances::fl_text::TextFormat::boldGet;
template <> const TFunc_Instances_TextFormat_boldSet::TMethod TFunc_Instances_TextFormat_boldSet::Method
    = &Instances::fl_text::TextFormat::boldSet;
template <> const TFunc_Instances_TextFormat_bulletGet::TMethod TFunc_Instances_TextFormat_bulletGet::Method
    = &Instances::fl_text::TextFormat::bulletGet;
template <> const TFunc_Instances_TextFormat_bulletSet::TMethod TFunc_Instances_TextFormat_bulletSet::Method
    = &Instances::fl_text::TextFormat::bulletSet;
template <> const TFunc_Instances_TextFormat_colorGet::TMethod TFunc_Instances_TextFormat_colorGet::Method
    = &Instances::fl_text::TextFormat::colorGet;
template <> const TFunc_Instances_TextFormat_colorSet::TMethod TFunc_Instances_TextFormat_colorSet::Method
    = &Instances::fl_text::TextFormat::colorSet;
template <> const TFunc_Instances_TextFormat_fontGet::TMethod TFunc_Instances_TextFormat_fontGet::Method
    = &Instances::fl_text::TextFormat::fontGet;
template <> const TFunc_Instances_TextFormat_fontSet::TMethod TFunc_Instances_TextFormat_fontSet::Method
    = &Instances::fl_text::TextFormat::fontSet;
template <> const TFunc_Instances_TextFormat_indentGet::TMethod TFunc_Instances_TextFormat_indentGet::Method
    = &Instances::fl_text::TextFormat::indentGet;
template <> const TFunc_Instances_TextFormat_indentSet::TMethod TFunc_Instances_TextFormat_indentSet::Method
    = &Instances::fl_text::TextFormat::indentSet;
template <> const TFunc_Instances_TextFormat_italicGet::TMethod TFunc_Instances_TextFormat_italicGet::Method
    = &Instances::fl_text::TextFormat::italicGet;
template <> const TFunc_Instances_TextFormat_italicSet::TMethod TFunc_Instances_TextFormat_italicSet::Method
    = &Instances::fl_text::TextFormat::italicSet;
template <> const TFunc_Instances_TextFormat_kerningGet::TMethod TFunc_Instances_TextFormat_kerningGet::Method
    = &Instances::fl_text::TextFormat::kerningGet;
template <> const TFunc_Instances_TextFormat_kerningSet::TMethod TFunc_Instances_TextFormat_kerningSet::Method
    = &Instances::fl_text::TextFormat::kerningSet;
template <> const TFunc_Instances_TextFormat_leadingGet::TMethod TFunc_Instances_TextFormat_leadingGet::Method
    = &Instances::fl_text::TextFormat::leadingGet;
template <> const TFunc_Instances_TextFormat_leadingSet::TMethod TFunc_Instances_TextFormat_leadingSet::Method
    = &Instances::fl_text::TextFormat::leadingSet;
template <> const TFunc_Instances_TextFormat_leftMarginGet::TMethod TFunc_Instances_TextFormat_leftMarginGet::Method
    = &Instances::fl_text::TextFormat::leftMarginGet;
template <> const TFunc_Instances_TextFormat_leftMarginSet::TMethod TFunc_Instances_TextFormat_leftMarginSet::Method
    = &Instances::fl_text::TextFormat::leftMarginSet;
template <> const TFunc_Instances_TextFormat_letterSpacingGet::TMethod TFunc_Instances_TextFormat_letterSpacingGet::Method
    = &Instances::fl_text::TextFormat::letterSpacingGet;
template <> const TFunc_Instances_TextFormat_letterSpacingSet::TMethod TFunc_Instances_TextFormat_letterSpacingSet::Method
    = &Instances::fl_text::TextFormat::letterSpacingSet;
template <> const TFunc_Instances_TextFormat_rightMarginGet::TMethod TFunc_Instances_TextFormat_rightMarginGet::Method
    = &Instances::fl_text::TextFormat::rightMarginGet;
template <> const TFunc_Instances_TextFormat_rightMarginSet::TMethod TFunc_Instances_TextFormat_rightMarginSet::Method
    = &Instances::fl_text::TextFormat::rightMarginSet;
template <> const TFunc_Instances_TextFormat_sizeGet::TMethod TFunc_Instances_TextFormat_sizeGet::Method
    = &Instances::fl_text::TextFormat::sizeGet;
template <> const TFunc_Instances_TextFormat_sizeSet::TMethod TFunc_Instances_TextFormat_sizeSet::Method
    = &Instances::fl_text::TextFormat::sizeSet;
template <> const TFunc_Instances_TextFormat_tabStopsGet::TMethod TFunc_Instances_TextFormat_tabStopsGet::Method
    = &Instances::fl_text::TextFormat::tabStopsGet;
template <> const TFunc_Instances_TextFormat_tabStopsSet::TMethod TFunc_Instances_TextFormat_tabStopsSet::Method
    = &Instances::fl_text::TextFormat::tabStopsSet;
template <> const TFunc_Instances_TextFormat_targetGet::TMethod TFunc_Instances_TextFormat_targetGet::Method
    = &Instances::fl_text::TextFormat::targetGet;
template <> const TFunc_Instances_TextFormat_targetSet::TMethod TFunc_Instances_TextFormat_targetSet::Method
    = &Instances::fl_text::TextFormat::targetSet;
template <> const TFunc_Instances_TextFormat_underlineGet::TMethod TFunc_Instances_TextFormat_underlineGet::Method
    = &Instances::fl_text::TextFormat::underlineGet;
template <> const TFunc_Instances_TextFormat_underlineSet::TMethod TFunc_Instances_TextFormat_underlineSet::Method
    = &Instances::fl_text::TextFormat::underlineSet;
template <> const TFunc_Instances_TextFormat_urlGet::TMethod TFunc_Instances_TextFormat_urlGet::Method
    = &Instances::fl_text::TextFormat::urlGet;
template <> const TFunc_Instances_TextFormat_urlSet::TMethod TFunc_Instances_TextFormat_urlSet::Method
    = &Instances::fl_text::TextFormat::urlSet;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::alignSet(const Value &result, const ASString &value) {
    mAlign.Assign(value);
}

void TextFormat::blockIndentGet(Value &result) {
    result.Assign(mBlockIndent);
}

void TextFormat::blockIndentSet(const Value &result, const Value &value) {
    mBlockIndent.Assign(value);
}

void TextFormat::boldGet(Value &result) {
    result.Assign(mBold);
}

void TextFormat::boldSet(const Value &result, const Value &value) {
    mBold.Assign(value);
}

void TextFormat::bulletGet(Value &result) {
    result.Assign(mBullet);
}

void TextFormat::bulletSet(const Value &result, const Value &value) {
    mBullet.Assign(value);
}

void TextFormat::colorGet(Value &result) {
    result.Assign(mColor);
}

void TextFormat::colorSet(const Value &result, const Value &value) {
    mColor.Assign(value);
}

void TextFormat::fontSet(const Value &result, const ASString &value) {
    mFont.Assign(value);
}

void TextFormat::indentGet(Value &result) {
    result.Assign(mIndent);
}

void TextFormat::indentSet(const Value &result, const Value &value) {
    mIndent.Assign(value);
}

void TextFormat::italicGet(Value &result) {
    result.Assign(mItalic);
}

void TextFormat::italicSet(const Value &result, const Value &value) {
    mItalic.Assign(value);
}

void TextFormat::kerningGet(Value &result) {
    result.Assign(mKerning);
}

void TextFormat::kerningSet(const Value &result, const Value &value) {
    mKerning.Assign(value);
}

void TextFormat::leadingGet(Value &result) {
    result.Assign(mLeading);
}

void TextFormat::leadingSet(const Value &result, const Value &value) {
    mLeading.Assign(value);
}

void TextFormat::leftMarginGet(Value &result) {
    result.Assign(mLeftMargin);
}

void TextFormat::leftMarginSet(const Value &result, const Value &value) {
    mLeftMargin.Assign(value);
}

void TextFormat::letterSpacingGet(Value &result) {
    result.Assign(mLetterSpacing);
}

void TextFormat::letterSpacingSet(const Value &result, const Value &value) {
    mLetterSpacing.Assign(value);
}

void TextFormat::rightMarginGet(Value &result) {
    result.Assign(mRightMargin);
}

void TextFormat::rightMarginSet(const Value &result, const Value &value) {
    mRightMargin.Assign(value);
}

void TextFormat::sizeGet(Value &result) {
    result.Assign(mSize);
}

void TextFormat::sizeSet(const Value &result, const Value &value) {
    mSize.Assign(value);
}

void TextFormat::tabStopsSet(const Value &result, fl::Array *value) {
    mTabStops = value;
}

void TextFormat::targetSet(const Value &result, const ASString &value) {
    mTarget.Assign(value);
}

void TextFormat::underlineGet(Value &result) {
    result.Assign(mUnderline);
}

void TextFormat::underlineSet(const Value &result, const Value &value) {
    mUnderline.Assign(value);
}

void TextFormat::urlSet(const Value &result, const ASString &value) {
    mUrl.Assign(value);
}

SPtr<fl::Array> TextFormat::tabStopsGet() {
    SPtr<fl::Array> result;
    tabStopsGet(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *TextFormat::tit[54] = {
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    NULL,
    NULL, NULL,
    &AS3::fl::ArrayTI,
    NULL, &AS3::fl::ArrayTI,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
    NULL,
    NULL, NULL,
    &AS3::fl::StringTI,
    NULL, &AS3::fl::StringTI,
};

const ThunkInfo TextFormat::ti[36] = {
    {TFunc_Instances_TextFormat_alignGet::Func, &TextFormat::tit[0], "align", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_alignSet::Func, &TextFormat::tit[1], "align", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_blockIndentGet::Func, &TextFormat::tit[3], "blockIndent", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_blockIndentSet::Func, &TextFormat::tit[4], "blockIndent", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_boldGet::Func, &TextFormat::tit[6], "bold", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_boldSet::Func, &TextFormat::tit[7], "bold", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_bulletGet::Func, &TextFormat::tit[9], "bullet", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_bulletSet::Func, &TextFormat::tit[10], "bullet", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_colorGet::Func, &TextFormat::tit[12], "color", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_colorSet::Func, &TextFormat::tit[13], "color", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_fontGet::Func, &TextFormat::tit[15], "font", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_fontSet::Func, &TextFormat::tit[16], "font", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_indentGet::Func, &TextFormat::tit[18], "indent", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_indentSet::Func, &TextFormat::tit[19], "indent", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_italicGet::Func, &TextFormat::tit[21], "italic", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_italicSet::Func, &TextFormat::tit[22], "italic", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_kerningGet::Func, &TextFormat::tit[24], "kerning", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_kerningSet::Func, &TextFormat::tit[25], "kerning", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_leadingGet::Func, &TextFormat::tit[27], "leading", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_leadingSet::Func, &TextFormat::tit[28], "leading", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_leftMarginGet::Func, &TextFormat::tit[30], "leftMargin", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_leftMarginSet::Func, &TextFormat::tit[31], "leftMargin", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_letterSpacingGet::Func, &TextFormat::tit[33], "letterSpacing", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_TextFormat_letterSpacingSet::Func, &TextFormat::tit[34], "letterSpacing", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_TextFormat_rightMarginGet::Func, &TextFormat::tit[36], "rightMargin", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_rightMarginSet::Func, &TextFormat::tit[37], "rightMargin", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_sizeGet::Func, &TextFormat::tit[39], "size", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_sizeSet::Func, &TextFormat::tit[40], "size", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_tabStopsGet::Func, &TextFormat::tit[42], "tabStops", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_tabStopsSet::Func, &TextFormat::tit[43], "tabStops", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_targetGet::Func, &TextFormat::tit[45], "target", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_targetSet::Func, &TextFormat::tit[46], "target", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_underlineGet::Func, &TextFormat::tit[48], "underline", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_underlineSet::Func, &TextFormat::tit[49], "underline", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_TextFormat_urlGet::Func, &TextFormat::tit[51], "url", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextFormat_urlSet::Func, &TextFormat::tit[52], "url", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

TextFormat::TextFormat(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void TextFormat::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextFormat &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextFormat::TextFormat(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextFormat::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextFormat(vm, AS3::fl_text::TextFormatCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextFormatCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextFormatTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_text::TextFormat::InstanceType),
    0, 0, 36, 0,
    "TextFormat", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextFormatCI = {
    &TextFormatTI,
    ClassTraits::fl_text::TextFormat::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_text::TextFormat::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextFormatAlign::TextFormatAlign(ClassTraits::Traits &t) :
    Class(t), CENTER("center"), JUSTIFY("justify"), LEFT("left"), RIGHT("right") {
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const MemberInfo TextFormatAlign::mi[4] = {
    {"CENTER", NULL, offsetof(Classes::fl_text::TextFormatAlign, CENTER), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"JUSTIFY", NULL, offsetof(Classes::fl_text::TextFormatAlign, JUSTIFY), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"LEFT", NULL, offsetof(Classes::fl_text::TextFormatAlign, LEFT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
    {"RIGHT", NULL, offsetof(Classes::fl_text::TextFormatAlign, RIGHT), Abc::NS_Public, SlotInfo::BT_ConstChar, 1},
};

TextFormatAlign::TextFormatAlign(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextFormatAlign::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextFormatAlign(vm, AS3::fl_text::TextFormatAlignCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextFormatAlignCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextFormatAlignTI = {
    TypeInfo::CompileTime | TypeInfo::Final,
    sizeof(ClassTraits::fl_text::TextFormatAlign::InstanceType),
    0, 4, 0, 0,
    "TextFormatAlign", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextFormatAlignCI = {
    &TextFormatAlignTI,
    ClassTraits::fl_text::TextFormatAlign::MakeClassTraits,
    NULL,
    ClassTraits::fl_text::TextFormatAlign::mi,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

TextLineMetrics::TextLineMetrics(InstanceTraits::Traits &t) :
    Object(t), ascent(0), descent(0), height(0), leading(0), width(0), x(0) {
}

void TextLineMetrics::AS3Constructor(unsigned int auiValue, const Value *apValue) {
    if (auiValue != 0) {
        if (auiValue >= 1)
            apValue->Convert2Number(ascent);
        if (auiValue >= 2)
            apValue[1].Convert2Number(descent);
        if (auiValue >= 3)
            apValue[2].Convert2Number(height);
        if (auiValue >= 4)
            apValue[3].Convert2Number(leading);
        if (auiValue >= 5)
            apValue[4].Convert2Number(width);
        if (auiValue >= 6)
            apValue[5].Convert2Number(x);
    }
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const MemberInfo TextLineMetrics::mi[6] = {
    {"ascent", NULL, offsetof(Instances::fl_text::TextLineMetrics, ascent), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"descent", NULL, offsetof(Instances::fl_text::TextLineMetrics, descent), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"height", NULL, offsetof(Instances::fl_text::TextLineMetrics, height), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"leading", NULL, offsetof(Instances::fl_text::TextLineMetrics, leading), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"width", NULL, offsetof(Instances::fl_text::TextLineMetrics, width), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"x", NULL, offsetof(Instances::fl_text::TextLineMetrics, x), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

TextLineMetrics::TextLineMetrics(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void TextLineMetrics::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextLineMetrics &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextLineMetrics::TextLineMetrics(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextLineMetrics::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextLineMetrics(vm, AS3::fl_text::TextLineMetricsCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextLineMetricsCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextLineMetricsTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_text::TextLineMetrics::InstanceType),
    0, 0, 0, 6,
    "TextLineMetrics", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextLineMetricsCI = {
    &TextLineMetricsTI,
    ClassTraits::fl_text::TextLineMetrics::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    InstanceTraits::fl_text::TextLineMetrics::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextRenderer::TextRenderer(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextRenderer::TextRenderer(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextRenderer::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextRenderer(vm, AS3::fl_text::TextRendererCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextRendererCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *TextRenderer_tit[4] = {
    NULL, &AS3::fl::StringTI,
    NULL, &AS3::fl::int_TI,
};

const ThunkInfo TextRenderer_ti[2] = {
    {&ThunkInfo::EmptyFunc, &TextRenderer_tit[0], "displayMode", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {&ThunkInfo::EmptyFunc, &TextRenderer_tit[2], "maxLevel", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

const TypeInfo *TextRenderer_tit[5] = {
    NULL, &AS3::fl::StringTI, &AS3::fl::StringTI, &AS3::fl::StringTI, &AS3::fl::ArrayTI,
};

const ThunkInfo TextRenderer_ti[1] = {
    {&ThunkInfo::EmptyFunc, &TextRenderer_tit[0], "setAdvancedAntiAliasingTable", NULL, Abc::NS_Public, CT_Method, 4, 4, 0, 0, NULL},
};

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextRendererTI = {
    TypeInfo::CompileTime | TypeInfo::Final | TypeInfo::NotImplemented,
    sizeof(ClassTraits::fl_text::TextRenderer::InstanceType),
    1, 0, 2, 0,
    "TextRenderer", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextRendererCI = {
    &TextRendererTI,
    ClassTraits::fl_text::TextRenderer::MakeClassTraits,
    ClassTraits::fl_text::TextRenderer_ti,
    NULL,
    InstanceTraits::fl_text::TextRenderer_ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
double GetMethodDefArg<Instances::fl_text::TextSnapshot, 6, 2, double>(StringManager &) {
    return 0;
}

template <>
unsigned long GetMethodDefArg<Instances::fl_text::TextSnapshot, 7, 0, unsigned long>(StringManager &) {
    return 0xFFFF00;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_charCountGet, long>
    TFunc_Instances_TextSnapshot_charCountGet;
typedef ThunkFunc3<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_findText, long, long, const ASString &, bool>
    TFunc_Instances_TextSnapshot_findText;
typedef ThunkFunc2<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_getSelected, bool, long, long>
    TFunc_Instances_TextSnapshot_getSelected;
typedef ThunkFunc1<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_getSelectedText, ASString, bool>
    TFunc_Instances_TextSnapshot_getSelectedText;
typedef ThunkFunc3<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_getText, ASString, long, long, bool>
    TFunc_Instances_TextSnapshot_getText;
typedef ThunkFunc2<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_getTextRunInfo, SPtr<Instances::fl::Array>,
                    long, long> TFunc_Instances_TextSnapshot_getTextRunInfo;
typedef ThunkFunc3<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_hitTestTextNearPos, double, double, double,
                    double> TFunc_Instances_TextSnapshot_hitTestTextNearPos;
typedef ThunkFunc1<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_setSelectColor, const Value, unsigned long>
    TFunc_Instances_TextSnapshot_setSelectColor;
typedef ThunkFunc3<Instances::fl_text::TextSnapshot, Instances::fl_text::TextSnapshot::mid_setSelected, const Value, long, long, bool>
    TFunc_Instances_TextSnapshot_setSelected;

template <> const TFunc_Instances_TextSnapshot_charCountGet::TMethod TFunc_Instances_TextSnapshot_charCountGet::Method
    = &Instances::fl_text::TextSnapshot::charCountGet;
template <> const TFunc_Instances_TextSnapshot_findText::TMethod TFunc_Instances_TextSnapshot_findText::Method
    = &Instances::fl_text::TextSnapshot::findText;
template <> const TFunc_Instances_TextSnapshot_getSelected::TMethod TFunc_Instances_TextSnapshot_getSelected::Method
    = &Instances::fl_text::TextSnapshot::getSelected;
template <> const TFunc_Instances_TextSnapshot_getSelectedText::TMethod TFunc_Instances_TextSnapshot_getSelectedText::Method
    = &Instances::fl_text::TextSnapshot::getSelectedText;
template <> const TFunc_Instances_TextSnapshot_getText::TMethod TFunc_Instances_TextSnapshot_getText::Method
    = &Instances::fl_text::TextSnapshot::getText;
template <> const TFunc_Instances_TextSnapshot_getTextRunInfo::TMethod TFunc_Instances_TextSnapshot_getTextRunInfo::Method
    = &Instances::fl_text::TextSnapshot::getTextRunInfo;
template <> const TFunc_Instances_TextSnapshot_hitTestTextNearPos::TMethod TFunc_Instances_TextSnapshot_hitTestTextNearPos::Method
    = &Instances::fl_text::TextSnapshot::hitTestTextNearPos;
template <> const TFunc_Instances_TextSnapshot_setSelectColor::TMethod TFunc_Instances_TextSnapshot_setSelectColor::Method
    = &Instances::fl_text::TextSnapshot::setSelectColor;
template <> const TFunc_Instances_TextSnapshot_setSelected::TMethod TFunc_Instances_TextSnapshot_setSelected::Method
    = &Instances::fl_text::TextSnapshot::setSelected;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

TextSnapshot::TextSnapshot(InstanceTraits::Traits &t) : Object(t) {}

void TextSnapshot::charCountGet(long &result) {
    result = SnapshotData.GetCharCount();
}

void TextSnapshot::getSelected(bool &arValue, long aiValue, long aiValue2) {
    arValue = SnapshotData.IsSelected(aiValue, aiValue2 <= aiValue ? aiValue + 1 : aiValue2);
}

void TextSnapshot::hitTestTextNearPos(double &arValue, double adValue, double adValue2, double adValue3) {
    arValue = static_cast<double>(SnapshotData.HitTestTextNearPos(static_cast<float>(adValue * 20.0), static_cast<float>(adValue2 * 20.0),
        static_cast<float>(adValue3 * 20.0)));
}

void TextSnapshot::setSelectColor(const Value &result, unsigned long aiValue) {
    Render::Color kColor;
    kColor.Raw = aiValue;
    kColor.Channels.Alpha = 255;
    SnapshotData.SetSelectColor(kColor);
}

void TextSnapshot::setSelected(const Value &result, long aiValue, long aiValue2, bool abValue) {
    SnapshotData.SetSelected(aiValue, aiValue2 <= aiValue ? aiValue + 1 : aiValue2, abValue);
}

SPtr<fl::Array> TextSnapshot::getTextRunInfo(long a1, long a2) {
    SPtr<fl::Array> result;
    getTextRunInfo(result, a1, a2);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

const TypeInfo *TextSnapshot::tit[27] = {
    &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::StringTI, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::StringTI, &AS3::fl::BooleanTI,
    &AS3::fl::StringTI, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
    &AS3::fl::ArrayTI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::BooleanTI,
};

const Abc::ConstValue TextSnapshot::dva[2] = {
    {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_UInt, 6},
};

const ThunkInfo TextSnapshot::ti[9] = {
    {TFunc_Instances_TextSnapshot_charCountGet::Func, &TextSnapshot::tit[0], "charCount", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_TextSnapshot_findText::Func, &TextSnapshot::tit[1], "findText", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_TextSnapshot_getSelected::Func, &TextSnapshot::tit[5], "getSelected", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0,
     NULL},
    {TFunc_Instances_TextSnapshot_getSelectedText::Func, &TextSnapshot::tit[8], "getSelectedText", NULL, Abc::NS_Public, CT_Method, 0, 1,
     0, 0, NULL},
    {TFunc_Instances_TextSnapshot_getText::Func, &TextSnapshot::tit[10], "getText", NULL, Abc::NS_Public, CT_Method, 2, 3, 0, 0, NULL},
    {TFunc_Instances_TextSnapshot_getTextRunInfo::Func, &TextSnapshot::tit[14], "getTextRunInfo", NULL, Abc::NS_Public, CT_Method, 2, 2,
     0, 0, NULL},
    {TFunc_Instances_TextSnapshot_hitTestTextNearPos::Func, &TextSnapshot::tit[17], "hitTestTextNearPos", NULL, Abc::NS_Public,
     CT_Method, 2, 3, 0, 1, &TextSnapshot::dva[0]},
    {TFunc_Instances_TextSnapshot_setSelectColor::Func, &TextSnapshot::tit[21], "setSelectColor", NULL, Abc::NS_Public, CT_Method, 0, 1,
     0, 1, &TextSnapshot::dva[1]},
    {TFunc_Instances_TextSnapshot_setSelected::Func, &TextSnapshot::tit[23], "setSelected", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0,
     NULL},
};

TextSnapshot::TextSnapshot(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void TextSnapshot::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<TextSnapshot &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextSnapshot::TextSnapshot(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> TextSnapshot::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) TextSnapshot(vm, AS3::fl_text::TextSnapshotCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_text::TextSnapshotCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_text {

const TypeInfo TextSnapshotTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_text::TextSnapshot::InstanceType),
    0, 0, 9, 0,
    "TextSnapshot", "flash.text", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TextSnapshotCI = {
    &TextSnapshotTI,
    ClassTraits::fl_text::TextSnapshot::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_text::TextSnapshot::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_text
