#pragma once

namespace Scaleform { namespace Render { namespace Text { struct HighlightDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct IdComparator {
    static int Compare(const Scaleform::Render::Text::HighlightDesc &, unsigned int);
    static int Less(const Scaleform::Render::Text::HighlightDesc &, unsigned int);
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
