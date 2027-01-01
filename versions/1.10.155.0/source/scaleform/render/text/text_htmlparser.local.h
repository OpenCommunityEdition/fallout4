#pragma once
#include "scaleform/render/text/text_core.h"

namespace Scaleform { namespace Render { namespace Text { struct SGMLElementDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

enum HTMLElementsEnum {
    GFxHTML_A,
    GFxHTML_B,
    GFxHTML_BR,
    GFxHTML_FONT,
    GFxHTML_I,
    GFxHTML_IMG,
    GFxHTML_LI,
    GFxHTML_P,
    GFxHTML_SPAN,
    GFxHTML_TAB,
    GFxHTML_TEXTFORMAT,
    GFxHTML_U,
    GFxHTML_ALIGN,
    GFxHTML_ALPHA,
    GFxHTML_BASELINE,
    GFxHTML_BLOCKINDENT,
    GFxHTML_CLASS,
    GFxHTML_COLOR,
    GFxHTML_FACE,
    GFxHTML_HEIGHT,
    GFxHTML_HREF,
    GFxHTML_HSPACE,
    GFxHTML_ID,
    GFxHTML_INDENT,
    GFxHTML_KERNING,
    GFxHTML_LEADING,
    GFxHTML_LEFTMARGIN,
    GFxHTML_LETTERSPACING,
    GFxHTML_RIGHTMARGIN,
    GFxHTML_SRC,
    GFxHTML_SIZE,
    GFxHTML_TARGET,
    GFxHTML_TABSTOPS,
    GFxHTML_VSPACE,
    GFxHTML_WIDTH,
    GFxHTML_LEFT,
    GFxHTML_RIGHT,
    GFxHTML_CENTER,
    GFxHTML_JUSTIFY,
};

struct SGMLElementDesc {
    template <class T>
    struct Comparable {
        // TODO Comparable: DEPENDENT Comparable(const T *, DEPENDENT)
        // TODO Size: its type differs between instantiations, such as unsigned __int64
        const T * Str;
    };
    template <class T>
    struct Comparator {
        // TODO Compare: DEPENDENT Compare(const Scaleform::Render::Text::SGMLElementDesc &, const Scaleform::Render::Text::SGMLElementDesc::Comparable<T> &)
        // TODO Less: DEPENDENT Less(const Scaleform::Render::Text::SGMLElementDesc &, const Scaleform::Render::Text::SGMLElementDesc::Comparable<T> &)
    };
    const char * ElemName;  // 0x0
    Scaleform::Render::Text::HTMLElementsEnum ElemId;  // 0x8
    bool ReqEndElement;  // 0xc
    bool EmptyElement;  // 0xd
};

template <class T>
struct SGMLStackElemDesc {
    // TODO SGMLStackElemDesc: DEPENDENT SGMLStackElemDesc(Scaleform::MemoryHeap *, const T *, DEPENDENT, const Scaleform::Render::Text::SGMLElementDesc *, DEPENDENT)
    // TODO SGMLStackElemDesc: DEPENDENT SGMLStackElemDesc()
    // TODO ElemNameSize: its type differs between instantiations, such as unsigned __int64
    // TODO StartPos: its type differs between instantiations, such as unsigned __int64
    const T * pElemName;
    const Scaleform::Render::Text::SGMLElementDesc * pElemDesc;
    Scaleform::Render::Text::TextFormat TextFmt;
    Scaleform::Render::Text::ParagraphFormat ParaFmt;
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
