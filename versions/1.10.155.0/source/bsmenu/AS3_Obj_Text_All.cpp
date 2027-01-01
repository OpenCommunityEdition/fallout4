#include "scaleform/gfx/as3/as3_value.h"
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
#include "scaleform/gfx/text/text_stylesheet.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

AntiAliasType::AntiAliasType(ClassTraits::Traits &arTraits) : Class(arTraits), ADVANCED("advanced"), NORMAL("normal") {}

FontType::FontType(ClassTraits::Traits &arTraits) : Class(arTraits), DEVICE("device"), EMBEDDED("embedded") {}

TextColorType::TextColorType(ClassTraits::Traits &arTraits) : Class(arTraits), DARK_COLOR("dark"), LIGHT_COLOR("light") {}

TextFieldType::TextFieldType(ClassTraits::Traits &arTraits) : Class(arTraits), DYNAMIC("dynamic"), INPUT("input") {}

GridFitType::GridFitType(ClassTraits::Traits &arTraits) : Class(arTraits), NONE("none"), PIXEL("pixel"), SUBPIXEL("subpixel") {}

TextDisplayMode::TextDisplayMode(ClassTraits::Traits &arTraits) : Class(arTraits), CRT("crt"), DEFAULT("default"), LCD("lcd") {}

FontStyle::FontStyle(ClassTraits::Traits &arTraits) : Class(arTraits), BOLD("bold"), BOLD_ITALIC("boldItalic"), ITALIC("italic"),
                     REGULAR("regular") {}

TextFieldAutoSize::TextFieldAutoSize(ClassTraits::Traits &arTraits) : Class(arTraits), CENTER("center"), LEFT("left"), NONE("none"),
                                     RIGHT("right") {}

TextFormatAlign::TextFormatAlign(ClassTraits::Traits &arTraits) : Class(arTraits), CENTER("center"), JUSTIFY("justify"), LEFT("left"),
                                 RIGHT("right") {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

CSMSettings::CSMSettings(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), fontSize(0.0), insideCutoff(0.0), outsideCutoff(0.0) {}

StaticText::StaticText(InstanceTraits::Traits &arTraits) : fl_display::DisplayObject(arTraits) {}

TextLineMetrics::TextLineMetrics(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), ascent(0.0), descent(0.0), height(0.0),
                                 leading(0.0), width(0.0), x(0.0) {}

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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

TextRenderer::TextRenderer(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

AntiAliasType::AntiAliasType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

FontType::FontType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextColorType::TextColorType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextFieldType::TextFieldType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

GridFitType::GridFitType(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextDisplayMode::TextDisplayMode(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

FontStyle::FontStyle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextFieldAutoSize::TextFieldAutoSize(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextFormatAlign::TextFormatAlign(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

CSMSettings::CSMSettings(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextRenderer::TextRenderer(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

TextLineMetrics::TextLineMetrics(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StaticText::StaticText(VM &arVM, const ClassInfo &arClassInfo) : fl_display::DisplayObject(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

CSMSettings::CSMSettings(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

TextLineMetrics::TextLineMetrics(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

StaticText::StaticText(VM &arVM, const ClassInfo &arClassInfo) : fl_display::DisplayObject(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void Font::InitInstance(bool abValue) {
    if (!abValue)
        Font::CreateLibraryObject();
}

void TextFormat::alignSet(const Value &arValue, const ASString &arASString) {
    mAlign.Assign(arASString);
}

TextSnapshot::TextSnapshot(InstanceTraits::Traits &arTraits) : fl::Object(arTraits) {}

void TextFormat::blockIndentGet(Value &arValue) {
    arValue.Assign(mBlockIndent);
}

void TextSnapshot::charCountGet(long &arValue) {
    arValue = SnapshotData.GetCharCount();
}

void TextFormat::blockIndentSet(const Value &arValue, const Value &arValue2) {
    mBlockIndent.Assign(arValue2);
}

void TextFormat::boldGet(Value &arValue) {
    arValue.Assign(mBold);
}

void TextFormat::boldSet(const Value &arValue, const Value &arValue2) {
    mBold.Assign(arValue2);
}

void TextSnapshot::getSelected(bool &arValue, long aiValue, long aiValue2) {
    arValue = SnapshotData.IsSelected(aiValue, aiValue2 <= aiValue ? aiValue + 1 : aiValue2);
}

void TextFormat::bulletGet(Value &arValue) {
    arValue.Assign(mBullet);
}

void TextFormat::bulletSet(const Value &arValue, const Value &arValue2) {
    mBullet.Assign(arValue2);
}

void TextFormat::colorGet(Value &arValue) {
    arValue.Assign(mColor);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

Font::Font(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::colorSet(const Value &arValue, const Value &arValue2) {
    mColor.Assign(arValue2);
}

void TextFormat::fontSet(const Value &arValue, const ASString &arASString) {
    mFont.Assign(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text {

Font::Font(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::indentGet(Value &arValue) {
    arValue.Assign(mIndent);
}

void TextSnapshot::hitTestTextNearPos(double &arValue, double adValue, double adValue2, double adValue3) {
    arValue = static_cast<double>(SnapshotData.HitTestTextNearPos(static_cast<float>(adValue * 20.0), static_cast<float>(adValue2 * 20.0),
        static_cast<float>(adValue3 * 20.0)));
}

StyleSheet::StyleSheet(InstanceTraits::Traits &arTraits) : fl_events::EventDispatcher(arTraits) {}

void TextFormat::indentSet(const Value &arValue, const Value &arValue2) {
    mIndent.Assign(arValue2);
}

void TextFormat::italicGet(Value &arValue) {
    arValue.Assign(mItalic);
}

void TextSnapshot::setSelectColor(const Value &arValue, unsigned long aiValue) {
    Render::Color kColor;
    kColor.Raw = aiValue;
    kColor.Channels.Alpha = 255;
    SnapshotData.SetSelectColor(kColor);
}

void TextFormat::italicSet(const Value &arValue, const Value &arValue2) {
    mItalic.Assign(arValue2);
}

void TextSnapshot::setSelected(const Value &arValue, long aiValue, long aiValue2, bool abValue) {
    SnapshotData.SetSelected(aiValue, aiValue2 <= aiValue ? aiValue + 1 : aiValue2, abValue);
}

TextField::TextField(InstanceTraits::Traits &arTraits) : fl_display::InteractiveObject(arTraits) {}

void TextFormat::kerningGet(Value &arValue) {
    arValue.Assign(mKerning);
}

void TextFormat::kerningSet(const Value &arValue, const Value &arValue2) {
    mKerning.Assign(arValue2);
}

void StyleSheet::clear(const Value &arValue) {
    CSS.ClearStyles();
}

void TextFormat::leadingGet(Value &arValue) {
    arValue.Assign(mLeading);
}

void TextFormat::leadingSet(const Value &arValue, const Value &arValue2) {
    mLeading.Assign(arValue2);
}

void TextFormat::leftMarginGet(Value &arValue) {
    arValue.Assign(mLeftMargin);
}

void TextFormat::leftMarginSet(const Value &arValue, const Value &arValue2) {
    mLeftMargin.Assign(arValue2);
}

void TextFormat::letterSpacingGet(Value &arValue) {
    arValue.Assign(mLetterSpacing);
}

void TextFormat::letterSpacingSet(const Value &arValue, const Value &arValue2) {
    mLetterSpacing.Assign(arValue2);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

TextSnapshot::TextSnapshot(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::rightMarginGet(Value &arValue) {
    arValue.Assign(mRightMargin);
}

void TextFormat::rightMarginSet(const Value &arValue, const Value &arValue2) {
    mRightMargin.Assign(arValue2);
}

void TextFormat::sizeGet(Value &arValue) {
    arValue.Assign(mSize);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextSnapshot::TextSnapshot(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {

void TextFormat::sizeSet(const Value &arValue, const Value &arValue2) {
    mSize.Assign(arValue2);
}

void TextFormat::targetSet(const Value &arValue, const ASString &arASString) {
    mTarget.Assign(arASString);
}

void TextFormat::underlineGet(Value &arValue) {
    arValue.Assign(mUnderline);
}

void TextFormat::underlineSet(const Value &arValue, const Value &arValue2) {
    mUnderline.Assign(arValue2);
}

void TextFormat::urlSet(const Value &arValue, const ASString &arASString) {
    mUrl.Assign(arASString);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

Font::Font(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

StyleSheet::StyleSheet(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

StyleSheet::StyleSheet(VM &arVM, const ClassInfo &arClassInfo) : fl_events::EventDispatcher(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

TextFormat::TextFormat(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextFormat::TextFormat(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {

TextField::TextField(VM &arVM, const ClassInfo &arClassInfo) : fl_display::InteractiveObject(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text {

TextField::TextField(VM &arVM, const ClassInfo &arClassInfo) : fl_display::InteractiveObject(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_text
