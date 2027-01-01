#include "scaleform/render/render_color.h"
#include "scaleform/render/render_treetext.h"

namespace Scaleform { namespace Render {

TreeText::NodeData::~NodeData() {}

void TreeText::SetBorderColor(const Color &arColor) {
    SetBorderColor(arColor.Raw);
}

void TreeText::SetBackgroundColor(const Color &arColor) {
    SetBackgroundColor(arColor.Raw);
}

}}  // namespace Scaleform::Render
