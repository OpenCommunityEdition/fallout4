#pragma once
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { namespace Text { class StyleManager; struct StyleKey; template <class T> struct CSSToken; }}}
namespace Scaleform { namespace Render { namespace Text { struct Style; }}}

namespace Scaleform {

namespace GFx {

namespace Text {

template <class T>
struct CSSToken {
    enum TokenType {
        TT_Name,
        TT_QString,
        TT_WhiteSpace,
        TT_Number,
        TT_HexNumber,
        TT_Comma,
        TT_OpenBrace,
        TT_CloseBrace,
        TT_SemiColon,
        TT_Colon,
        TT_EOF,
        TT_Unknown,
    };
    CSSToken(typename Scaleform::GFx::Text::CSSToken<T>::TokenType, const T *, unsigned __int64);
    CSSToken(typename Scaleform::GFx::Text::CSSToken<T>::TokenType);
    CSSToken();
    bool operator==(typename Scaleform::GFx::Text::CSSToken<T>::TokenType);
    void operator+=(const Scaleform::GFx::Text::CSSToken<T> &);
    typename Scaleform::GFx::Text::CSSToken<T>::TokenType Type;
    const T * pBase;
    unsigned __int64 Length;
};

template <class T>
class CSSTokenizer {
public:
    CSSTokenizer(const T *, unsigned __int64);
    Scaleform::GFx::Text::CSSToken<T> GetNextToken();
    unsigned __int64 GetLineNo();
    unsigned __int64 GetColNo();
private:
    int IsSpace(T);
    int IsDigit(T);
    int IsXDigit(T);
    int IsAlpha(T);
    int IsAlNum(T);
    const T * pCurr;
    const T * pEnd;
    Scaleform::GFx::Text::CSSToken<T> CurrentToken;
    unsigned __int64 LineNo;
    unsigned __int64 ColNo;
    unsigned __int64 LineDev;
    unsigned __int64 ColDev;
};

template <class T>
class CSSHandler {
    // TODO ~CSSHandler: DEPENDENT ~CSSHandler()
    // TODO OpenCSSSelectorBlock: DEPENDENT OpenCSSSelectorBlock(const Scaleform::GFx::Text::CSSToken<T> &, DEPENDENT *)
    // TODO CloseCSSSelectorBlock: DEPENDENT CloseCSSSelectorBlock(DEPENDENT *)
    // TODO PushCSSSelectorProperty: DEPENDENT PushCSSSelectorProperty(const Scaleform::GFx::Text::CSSToken<T> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, DEPENDENT *)
};

template <class T>
class CSSParser {
public:
    enum ParseState {
        PS_ReadStyleName,
        PS_ReadPropertyName,
        PS_ReadPropertyValue,
        PS_Success,
        PS_Error,
    };
    // TODO CSSParser: DEPENDENT CSSParser()
    // TODO Parse: DEPENDENT Parse(const T *, DEPENDENT, Scaleform::GFx::Text::CSSHandler<T> *, DEPENDENT *)
    // TODO PropertyValue: its type differs between instantiations, such as ?
    // TODO bPseudoClass: its type differs between instantiations, such as bool
    // TODO bPropValSpool: its type differs between instantiations, such as bool
    // TODO PropValLinePos: its type differs between instantiations, such as unsigned __int64
    // TODO PropValColPos: its type differs between instantiations, such as unsigned __int64
private:
    Scaleform::GFx::Text::CSSToken<T> SelectorName;
    Scaleform::GFx::Text::CSSToken<T> PropertyName;
};

class TextStyleParserHandlerBase {
protected:
    TextStyleParserHandlerBase(Scaleform::GFx::Text::StyleManager *);
    Scaleform::Render::Text::Style * GetStyle(const Scaleform::GFx::Text::StyleKey &);
    void AddStyle(const Scaleform::GFx::Text::StyleKey &, Scaleform::Render::Text::Style *);
    const Scaleform::GFx::Text::StyleKey & GetTempStyleKey(Scaleform::Render::Text::StyleManagerBase::KeyType, const Scaleform::String &);
    Scaleform::GFx::Text::StyleManager * GetTextStyleManager() const;
private:
    Scaleform::GFx::Text::StyleManager * pManager;  // 0x0
};

template <class T>
class TextStyleParserHandler : public Scaleform::GFx::Text::CSSHandler<T>, public Scaleform::GFx::Text::TextStyleParserHandlerBase {
    // TODO TextStyleParserHandler: DEPENDENT TextStyleParserHandler(Scaleform::GFx::Text::StyleManager *)
    // TODO ~TextStyleParserHandler: DEPENDENT ~TextStyleParserHandler()
    // TODO OpenCSSSelectorBlock: DEPENDENT OpenCSSSelectorBlock(const Scaleform::GFx::Text::CSSToken<T> &, DEPENDENT *)
    // TODO CloseCSSSelectorBlock: DEPENDENT CloseCSSSelectorBlock(DEPENDENT *)
    // TODO PushCSSSelectorProperty: DEPENDENT PushCSSSelectorProperty(const Scaleform::GFx::Text::CSSToken<T> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, DEPENDENT *)
    // TODO HandleColor: DEPENDENT HandleColor(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleDisplay: DEPENDENT HandleDisplay(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleFontFamily: DEPENDENT HandleFontFamily(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleFontSize: DEPENDENT HandleFontSize(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleFontStyle: DEPENDENT HandleFontStyle(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleFontWeight: DEPENDENT HandleFontWeight(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleKerning: DEPENDENT HandleKerning(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleLeading: DEPENDENT HandleLeading(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleLetterSpacing: DEPENDENT HandleLetterSpacing(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleMarginLeft: DEPENDENT HandleMarginLeft(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleMarginRight: DEPENDENT HandleMarginRight(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleTextAlign: DEPENDENT HandleTextAlign(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleTextDecoration: DEPENDENT HandleTextDecoration(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO HandleTextIndent: DEPENDENT HandleTextIndent(const Scaleform::Array<Scaleform::Render::Text::Style *, DEPENDENT, Scaleform::ArrayDefaultPolicy> &, const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, DEPENDENT, Scaleform::ArrayDefaultPolicy> &)
    // TODO StrNCmpChar: DEPENDENT StrNCmpChar(const DEPENDENT *, const T *, DEPENDENT)
};

}  // namespace Text

}  // namespace GFx

}  // namespace Scaleform
