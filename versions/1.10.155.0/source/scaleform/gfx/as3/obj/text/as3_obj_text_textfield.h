#pragma once
#include "scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h"
#include "scaleform/gfx/gfx_textfield.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; class DisplayObject; class TextField; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { struct ConstValue; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class TextField; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class TextField; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class DisplayObject; class NativeMenu; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom { class Rectangle; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class StyleSheet; class TextField; class TextFormat; class TextLineMetrics; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class TextField; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo TextFieldTI;
extern const Scaleform::GFx::AS3::ClassInfo TextFieldCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class TextField : public Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject {
public:
    enum MethodID {
        mid_alwaysShowSelectionGet,
        mid_alwaysShowSelectionSet,
        mid_antiAliasTypeGet,
        mid_antiAliasTypeSet,
        mid_autoSizeGet,
        mid_autoSizeSet,
        mid_backgroundGet,
        mid_backgroundSet,
        mid_backgroundColorGet,
        mid_backgroundColorSet,
        mid_borderGet,
        mid_borderSet,
        mid_borderColorGet,
        mid_borderColorSet,
        mid_bottomScrollVGet,
        mid_caretIndexGet,
        mid_condenseWhiteGet,
        mid_condenseWhiteSet,
        mid_contextMenuGet,
        mid_defaultTextFormatGet,
        mid_defaultTextFormatSet,
        mid_displayAsPasswordGet,
        mid_displayAsPasswordSet,
        mid_embedFontsGet,
        mid_embedFontsSet,
        mid_gridFitTypeGet,
        mid_gridFitTypeSet,
        mid_htmlTextGet,
        mid_htmlTextSet,
        mid_lengthGet,
        mid_maxCharsGet,
        mid_maxCharsSet,
        mid_maxScrollHGet,
        mid_maxScrollVGet,
        mid_mouseWheelEnabledGet,
        mid_mouseWheelEnabledSet,
        mid_multilineGet,
        mid_multilineSet,
        mid_numLinesGet,
        mid_restrictGet,
        mid_restrictSet,
        mid_scrollHGet,
        mid_scrollHSet,
        mid_scrollVGet,
        mid_scrollVSet,
        mid_selectableGet,
        mid_selectableSet,
        mid_selectionBeginIndexGet,
        mid_selectionEndIndexGet,
        mid_sharpnessGet,
        mid_sharpnessSet,
        mid_styleSheetGet,
        mid_styleSheetSet,
        mid_textGet,
        mid_textSet,
        mid_textColorGet,
        mid_textColorSet,
        mid_textHeightGet,
        mid_textWidthGet,
        mid_thicknessGet,
        mid_thicknessSet,
        mid_typeGet,
        mid_typeSet,
        mid_useRichTextClipboardGet,
        mid_useRichTextClipboardSet,
        mid_wordWrapGet,
        mid_wordWrapSet,
        mid_appendText,
        mid_getCharBoundaries,
        mid_getCharIndexAtPoint,
        mid_getFirstCharInParagraph,
        mid_getImageReference,
        mid_getLineIndexAtPoint,
        mid_getLineIndexOfChar,
        mid_getLineLength,
        mid_getLineMetrics,
        mid_getLineOffset,
        mid_getLineText,
        mid_getParagraphLength,
        mid_getTextFormat,
        mid_replaceSelectedText,
        mid_replaceText,
        mid_setSelection,
        mid_setTextFormat,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextField SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextField ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::TextFieldTI; }
protected:
    TextField(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void InitInstance(bool);
    virtual Scaleform::GFx::DisplayObject * CreateStageObject();
    void UpdateAutosizeSettings();
public:
    Scaleform::GFx::TextField * GetTextField() const { return static_cast<GFx::TextField *>(pDispObj.GetPtr()); }
    bool alwaysShowSelectionGet();
    void alwaysShowSelectionGet(bool &);
    void alwaysShowSelectionSet(bool);
    void alwaysShowSelectionSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString antiAliasTypeGet();
    void antiAliasTypeGet(Scaleform::GFx::ASString &);
    void antiAliasTypeSet(const Scaleform::GFx::ASString &);
    void antiAliasTypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString autoSizeGet();
    void autoSizeGet(Scaleform::GFx::ASString &);
    void autoSizeSet(const Scaleform::GFx::ASString &);
    void autoSizeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool backgroundGet();
    void backgroundGet(bool &);
    void backgroundSet(bool);
    void backgroundSet(const Scaleform::GFx::AS3::Value &, bool);
    unsigned long backgroundColorGet();
    void backgroundColorGet(unsigned long &);
    void backgroundColorSet(unsigned long);
    void backgroundColorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    bool borderGet();
    void borderGet(bool &);
    void borderSet(bool);
    void borderSet(const Scaleform::GFx::AS3::Value &, bool);
    unsigned long borderColorGet();
    void borderColorGet(unsigned long &);
    void borderColorSet(unsigned long);
    void borderColorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    long bottomScrollVGet();
    void bottomScrollVGet(long &);
    long caretIndexGet();
    void caretIndexGet(long &);
    bool condenseWhiteGet();
    void condenseWhiteGet(bool &);
    void condenseWhiteSet(bool);
    void condenseWhiteSet(const Scaleform::GFx::AS3::Value &, bool);
    void contextMenuGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeMenu> &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> defaultTextFormatGet();
    void defaultTextFormatGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> &);
    void defaultTextFormatSet(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *);
    void defaultTextFormatSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *);
    bool displayAsPasswordGet();
    void displayAsPasswordGet(bool &);
    void displayAsPasswordSet(bool);
    void displayAsPasswordSet(const Scaleform::GFx::AS3::Value &, bool);
    bool embedFontsGet();
    void embedFontsGet(bool &);
    void embedFontsSet(bool);
    void embedFontsSet(const Scaleform::GFx::AS3::Value &, bool);
    Scaleform::GFx::ASString gridFitTypeGet();
    void gridFitTypeGet(Scaleform::GFx::ASString &);
    void gridFitTypeSet(const Scaleform::GFx::ASString &);
    void gridFitTypeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::ASString htmlTextGet();
    void htmlTextGet(Scaleform::GFx::ASString &);
    void htmlTextSet(const Scaleform::GFx::ASString &);
    void htmlTextSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    long lengthGet();
    void lengthGet(long &);
    long maxCharsGet();
    void maxCharsGet(long &);
    void maxCharsSet(long);
    void maxCharsSet(const Scaleform::GFx::AS3::Value &, long);
    long maxScrollHGet();
    void maxScrollHGet(long &);
    long maxScrollVGet();
    void maxScrollVGet(long &);
    bool mouseWheelEnabledGet();
    void mouseWheelEnabledGet(bool &);
    void mouseWheelEnabledSet(bool);
    void mouseWheelEnabledSet(const Scaleform::GFx::AS3::Value &, bool);
    bool multilineGet();
    void multilineGet(bool &);
    void multilineSet(bool);
    void multilineSet(const Scaleform::GFx::AS3::Value &, bool);
    long numLinesGet();
    void numLinesGet(long &);
    Scaleform::GFx::ASString restrictGet();
    void restrictGet(Scaleform::GFx::ASString &);
    void restrictSet(const Scaleform::GFx::ASString &);
    void restrictSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    long scrollHGet();
    void scrollHGet(long &);
    void scrollHSet(long);
    void scrollHSet(const Scaleform::GFx::AS3::Value &, long);
    long scrollVGet();
    void scrollVGet(long &);
    void scrollVSet(long);
    void scrollVSet(const Scaleform::GFx::AS3::Value &, long);
    bool selectableGet();
    void selectableGet(bool &);
    void selectableSet(bool);
    void selectableSet(const Scaleform::GFx::AS3::Value &, bool);
    long selectionBeginIndexGet();
    void selectionBeginIndexGet(long &);
    long selectionEndIndexGet();
    void selectionEndIndexGet(long &);
    double sharpnessGet();
    void sharpnessGet(double &);
    void sharpnessSet(double);
    void sharpnessSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> styleSheetGet();
    void styleSheetGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> &);
    void styleSheetSet(Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
    void styleSheetSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *);
    Scaleform::GFx::ASString textGet();
    void textGet(Scaleform::GFx::ASString &);
    void textSet(const Scaleform::GFx::ASString &);
    void textSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    unsigned long textColorGet();
    void textColorGet(unsigned long &);
    void textColorSet(unsigned long);
    void textColorSet(const Scaleform::GFx::AS3::Value &, unsigned long);
    double textHeightGet();
    void textHeightGet(double &);
    double textWidthGet();
    void textWidthGet(double &);
    double thicknessGet();
    void thicknessGet(double &);
    void thicknessSet(double);
    void thicknessSet(const Scaleform::GFx::AS3::Value &, double);
    Scaleform::GFx::ASString typeGet();
    void typeGet(Scaleform::GFx::ASString &);
    void typeSet(const Scaleform::GFx::ASString &);
    void typeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    bool useRichTextClipboardGet();
    void useRichTextClipboardGet(bool &);
    void useRichTextClipboardSet(bool);
    void useRichTextClipboardSet(const Scaleform::GFx::AS3::Value &, bool);
    bool wordWrapGet();
    void wordWrapGet(bool &);
    void wordWrapSet(bool);
    void wordWrapSet(const Scaleform::GFx::AS3::Value &, bool);
    void appendText(const Scaleform::GFx::ASString &);
    void appendText(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> getCharBoundaries(long);
    void getCharBoundaries(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> &, long);
    long getCharIndexAtPoint(double, double);
    void getCharIndexAtPoint(long &, double, double);
    long getFirstCharInParagraph(long);
    void getFirstCharInParagraph(long &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> getImageReference(const Scaleform::GFx::ASString &);
    void getImageReference(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> &, const Scaleform::GFx::ASString &);
    long getLineIndexAtPoint(double, double);
    void getLineIndexAtPoint(long &, double, double);
    long getLineIndexOfChar(long);
    void getLineIndexOfChar(long &, long);
    long getLineLength(long);
    void getLineLength(long &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> getLineMetrics(long);
    void getLineMetrics(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> &, long);
    long getLineOffset(long);
    void getLineOffset(long &, long);
    Scaleform::GFx::ASString getLineText(long);
    void getLineText(Scaleform::GFx::ASString &, long);
    long getParagraphLength(long);
    void getParagraphLength(long &, long);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> getTextFormat(long, long);
    void getTextFormat(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> &, long, long);
    void replaceSelectedText(const Scaleform::GFx::ASString &);
    void replaceSelectedText(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    void replaceText(long, long, const Scaleform::GFx::ASString &);
    void replaceText(const Scaleform::GFx::AS3::Value &, long, long, const Scaleform::GFx::ASString &);
    void setSelection(long, long);
    void setSelection(const Scaleform::GFx::AS3::Value &, long, long);
    void setTextFormat(Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long);
    void setTextFormat(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl_text::TextFormat *, long, long);
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class TextField : public Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextField InstanceType;
    TextField(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextField> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextField> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[83];
    static const Scaleform::GFx::AS3::TypeInfo * tit[136];
    static const Scaleform::GFx::AS3::Abc::ConstValue dva[4];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class TextField : public Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextField InstanceType;
    TextField(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
