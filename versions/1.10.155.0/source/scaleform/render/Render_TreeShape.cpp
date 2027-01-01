#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treeshape.local.h"

namespace Scaleform { namespace Render {

bool TreeCacheShapeLayer::HasParentShapeCache() const {
    return !pNode;
}

void TreeCacheShapeLayer::UpdateCache(TreeCacheContainer *apTreeCacheContainer, unsigned short ausValue) {
    Depth = ausValue;
    pRoot = apTreeCacheContainer->pRoot;
}

}}  // namespace Scaleform::Render
