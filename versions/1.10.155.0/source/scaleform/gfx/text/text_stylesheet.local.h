#pragma once
#include "scaleform/kernel/sf_array.h"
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
public:
    virtual ~CSSHandler() { }
    virtual void OpenCSSSelectorBlock(const Scaleform::GFx::Text::CSSToken<T> &, void *) = 0;
    virtual void CloseCSSSelectorBlock(void *) = 0;
    virtual void PushCSSSelectorProperty(const Scaleform::GFx::Text::CSSToken<T> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &, void *) = 0;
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
    CSSParser();
    bool Parse(const T *, unsigned __int64, Scaleform::GFx::Text::CSSHandler<T> *, void *);
private:
    Scaleform::GFx::Text::CSSToken<T> SelectorName;
    Scaleform::GFx::Text::CSSToken<T> PropertyName;
    Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > PropertyValue;
    bool bPseudoClass;
    bool bPropValSpool;
    unsigned __int64 PropValLinePos;
    unsigned __int64 PropValColPos;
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
public:
    TextStyleParserHandler(Scaleform::GFx::Text::StyleManager *);
    virtual ~TextStyleParserHandler();
    virtual void OpenCSSSelectorBlock(const Scaleform::GFx::Text::CSSToken<T> &, void *);
    virtual void CloseCSSSelectorBlock(void *);
    virtual void PushCSSSelectorProperty(const Scaleform::GFx::Text::CSSToken<T> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &, void *);

private:
    void HandleColor(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleDisplay(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleFontFamily(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleFontSize(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleFontStyle(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleFontWeight(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleKerning(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleLeading(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleLetterSpacing(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleMarginLeft(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleMarginRight(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleTextAlign(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleTextDecoration(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    void HandleTextIndent(const Scaleform::Array<Scaleform::Render::Text::Style *> &,
        const Scaleform::Array<Scaleform::GFx::Text::CSSToken<T> > &);
    int StrNCmpChar(const char *, const T *, unsigned __int64);
};

}  // namespace Text

}  // namespace GFx

}  // namespace Scaleform
