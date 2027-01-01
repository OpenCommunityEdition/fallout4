#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Class; class VM; class Value; struct ClassInfo; struct ThunkInfo; struct TypeInfo; template <class T> class SPtr; template <int T> class RefCountBaseGC; template <int T> class RefCountCollector; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_text { class TextFormat; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text { class TextFormat; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text { class TextFormat; }}}}}
namespace Scaleform { namespace Render { namespace Text { class ParagraphFormat; class TextFormat; }}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_text { class TextFormat; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_text {

extern const Scaleform::GFx::AS3::TypeInfo TextFormatTI;
extern const Scaleform::GFx::AS3::ClassInfo TextFormatCI;

}  // namespace fl_text

namespace Instances {

namespace fl_text {

class TextFormat : public Scaleform::GFx::AS3::Instances::fl::Object {
public:
    enum MethodID {
        mid_alignGet,
        mid_alignSet,
        mid_blockIndentGet,
        mid_blockIndentSet,
        mid_boldGet,
        mid_boldSet,
        mid_bulletGet,
        mid_bulletSet,
        mid_colorGet,
        mid_colorSet,
        mid_fontGet,
        mid_fontSet,
        mid_indentGet,
        mid_indentSet,
        mid_italicGet,
        mid_italicSet,
        mid_kerningGet,
        mid_kerningSet,
        mid_leadingGet,
        mid_leadingSet,
        mid_leftMarginGet,
        mid_leftMarginSet,
        mid_letterSpacingGet,
        mid_letterSpacingSet,
        mid_rightMarginGet,
        mid_rightMarginSet,
        mid_sizeGet,
        mid_sizeSet,
        mid_tabStopsGet,
        mid_tabStopsSet,
        mid_targetGet,
        mid_targetSet,
        mid_underlineGet,
        mid_underlineSet,
        mid_urlGet,
        mid_urlSet,
    };
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextFormat SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_text::TextFormat ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat TraitsType;
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat;
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_text::TextFormatTI; }
protected:
    TextFormat(Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328> *, void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const;
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
public:
    void SetTextFormat(const Scaleform::Render::Text::ParagraphFormat &, const Scaleform::Render::Text::TextFormat &);
    void GetTextFormat(Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::TextFormat *);
    Scaleform::GFx::ASString alignGet();
    void alignGet(Scaleform::GFx::ASString &);
    void alignSet(const Scaleform::GFx::ASString &);
    void alignSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value blockIndentGet();
    void blockIndentGet(Scaleform::GFx::AS3::Value &);
    void blockIndentSet(const Scaleform::GFx::AS3::Value &);
    void blockIndentSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value boldGet();
    void boldGet(Scaleform::GFx::AS3::Value &);
    void boldSet(const Scaleform::GFx::AS3::Value &);
    void boldSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value bulletGet();
    void bulletGet(Scaleform::GFx::AS3::Value &);
    void bulletSet(const Scaleform::GFx::AS3::Value &);
    void bulletSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value colorGet();
    void colorGet(Scaleform::GFx::AS3::Value &);
    void colorSet(const Scaleform::GFx::AS3::Value &);
    void colorSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString fontGet();
    void fontGet(Scaleform::GFx::ASString &);
    void fontSet(const Scaleform::GFx::ASString &);
    void fontSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value indentGet();
    void indentGet(Scaleform::GFx::AS3::Value &);
    void indentSet(const Scaleform::GFx::AS3::Value &);
    void indentSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value italicGet();
    void italicGet(Scaleform::GFx::AS3::Value &);
    void italicSet(const Scaleform::GFx::AS3::Value &);
    void italicSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value kerningGet();
    void kerningGet(Scaleform::GFx::AS3::Value &);
    void kerningSet(const Scaleform::GFx::AS3::Value &);
    void kerningSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value leadingGet();
    void leadingGet(Scaleform::GFx::AS3::Value &);
    void leadingSet(const Scaleform::GFx::AS3::Value &);
    void leadingSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value leftMarginGet();
    void leftMarginGet(Scaleform::GFx::AS3::Value &);
    void leftMarginSet(const Scaleform::GFx::AS3::Value &);
    void leftMarginSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value letterSpacingGet();
    void letterSpacingGet(Scaleform::GFx::AS3::Value &);
    void letterSpacingSet(const Scaleform::GFx::AS3::Value &);
    void letterSpacingSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value rightMarginGet();
    void rightMarginGet(Scaleform::GFx::AS3::Value &);
    void rightMarginSet(const Scaleform::GFx::AS3::Value &);
    void rightMarginSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::Value sizeGet();
    void sizeGet(Scaleform::GFx::AS3::Value &);
    void sizeSet(const Scaleform::GFx::AS3::Value &);
    void sizeSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> tabStopsGet();
    void tabStopsGet(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> &);
    void tabStopsSet(Scaleform::GFx::AS3::Instances::fl::Array *);
    void tabStopsSet(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Instances::fl::Array *);
    Scaleform::GFx::ASString targetGet();
    void targetGet(Scaleform::GFx::ASString &);
    void targetSet(const Scaleform::GFx::ASString &);
    void targetSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value underlineGet();
    void underlineGet(Scaleform::GFx::AS3::Value &);
    void underlineSet(const Scaleform::GFx::AS3::Value &);
    void underlineSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);
    Scaleform::GFx::ASString urlGet();
    void urlGet(Scaleform::GFx::ASString &);
    void urlSet(const Scaleform::GFx::ASString &);
    void urlSet(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::ASString &);
    Scaleform::GFx::AS3::Value mAlign;  // 0x40
    Scaleform::GFx::AS3::Value mBlockIndent;  // 0x60
    Scaleform::GFx::AS3::Value mBullet;  // 0x80
    Scaleform::GFx::AS3::Value mBold;  // 0xa0
    Scaleform::GFx::AS3::Value mColor;  // 0xc0
    Scaleform::GFx::AS3::Value mFont;  // 0xe0
    Scaleform::GFx::AS3::Value mItalic;  // 0x100
    Scaleform::GFx::AS3::Value mIndent;  // 0x120
    Scaleform::GFx::AS3::Value mKerning;  // 0x140
    Scaleform::GFx::AS3::Value mLeading;  // 0x160
    Scaleform::GFx::AS3::Value mLeftMargin;  // 0x180
    Scaleform::GFx::AS3::Value mRightMargin;  // 0x1a0
    Scaleform::GFx::AS3::Value mLetterSpacing;  // 0x1c0
    Scaleform::GFx::AS3::Value mSize;  // 0x1e0
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> mTabStops;  // 0x200
    Scaleform::GFx::AS3::Value mTarget;  // 0x208
    Scaleform::GFx::AS3::Value mUnderline;  // 0x228
    Scaleform::GFx::AS3::Value mUrl;  // 0x248
};

}  // namespace fl_text

}  // namespace Instances

namespace InstanceTraits {

namespace fl_text {

class TextFormat : public Scaleform::GFx::AS3::InstanceTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextFormat InstanceType;
    TextFormat(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat &t) {
        InstanceType *pinst = new (t.Alloc()) InstanceType(t);
        return Scaleform::Pickable<InstanceType>(pinst);
    }

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> MakeInstanceS(Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat &t) { return MakeInstance(t); }
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    static const Scaleform::GFx::AS3::ThunkInfo ti[36];
    static const Scaleform::GFx::AS3::TypeInfo * tit[54];
};

}  // namespace fl_text

}  // namespace InstanceTraits

namespace ClassTraits {

namespace fl_text {

class TextFormat : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Class ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl_text::TextFormat InstanceType;
    TextFormat(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
};

}  // namespace fl_text

}  // namespace ClassTraits

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
