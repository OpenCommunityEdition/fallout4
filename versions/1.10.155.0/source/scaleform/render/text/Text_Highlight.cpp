#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_highlight.local.h"

namespace Scaleform { namespace Render { namespace Text {

int IdComparator::Compare(const HighlightDesc &arHighlightDesc, unsigned int auiValue) {
    return arHighlightDesc.Id - auiValue;
}

}}}  // namespace Scaleform::Render::Text
