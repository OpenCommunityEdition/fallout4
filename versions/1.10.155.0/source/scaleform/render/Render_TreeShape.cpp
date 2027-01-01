#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treeshape.h"
#include "scaleform/render/render_treeshape.local.h"

namespace Scaleform { namespace Render {

TreeShape *TreeCacheShape::GetNode() const {
    return static_cast<TreeShape *>(pNode);
}

bool TreeCacheShapeLayer::HasParentShapeCache() const {
    return !pNode;
}

Bundle *TreeCacheShapeLayer::GetBundle() const {
    return SorterShapeNode.pBundle;
}

unsigned int TreeCacheShapeLayer::getLayer() const {
    return Layer;
}

TreeCacheShapeLayer::~TreeCacheShapeLayer() {}

void TreeCacheShapeLayer::UpdateCache(TreeCacheContainer *apTreeCacheContainer, unsigned short ausValue) {
    Depth = ausValue;
    pRoot = apTreeCacheContainer->pRoot;
}

void TreeCacheShapeLayer::RemoveMesh() {
    pMeshKey = 0;
}

void TreeCacheShapeLayer::propagate3DFlag(unsigned int auiValue) {
    updateSortKey();
}

}}  // namespace Scaleform::Render
