#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_cacheeffect.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/renderer2dimpl.h"

namespace Scaleform { namespace Render {

TreeCacheNode::TreeCacheNode(TreeNode *apTreeNode, Renderer2DImpl *apRenderer2DImpl, unsigned int auiValue) : pRoot(0), pNode(apTreeNode),
                             pRenderer2D(apRenderer2DImpl), pParent(0), pMask(0), Depth(0), Flags(static_cast<unsigned short>(auiValue)),
                             UpdateFlags(0x7E0000), pNextUpdate(0) {
    pNext = 0;
    pPrev = 0;
}

HAL *TreeCacheNode::GetHAL() const {
    return pRenderer2D->GetHAL();
}

PrimitiveFillManager &TreeCacheNode::GetPrimitiveFillManager() const {
    return pRenderer2D->GetPrimitiveFillManager();
}

MatrixPoolImpl::MatrixPool &TreeCacheNode::GetMatrixPool() const {
    return pRenderer2D->GetMatrixPool();
}

void TreeCacheNode::HandleRemoveNode() {
    pRoot = 0;
    if (pMask)
        pMask->HandleRemoveNode();
}

void TreeCacheNode::propagateMaskFlag(unsigned int auiValue) {
    Flags &= ~0x40;
    Flags |= static_cast<unsigned short>(auiValue);
}

void TreeCacheNode::propagate3DFlag(unsigned int auiValue) {}

void SnapRectToPixels(Rect<float> &arRect, float afValue) {
    arRect.x1 = floorf(arRect.x1 - afValue * 20.0f);
    arRect.y1 = floorf(arRect.y1 - afValue * 20.0f);
    arRect.x2 = ceilf(afValue * 20.0f + arRect.x2);
    arRect.y2 = ceilf(afValue * 20.0f + arRect.y2);
}

void TreeCacheNode::UpdateBundlePattern(unsigned int auiValue) {}

void FixedSizeArrayRect2F::Clear() {
    Size = 0;
    HalfRect = false;
}

TreeCacheMeshBase::~TreeCacheMeshBase() {}

void TreeCacheMeshBase::HandleChanges(unsigned int auiValue) {}

}}  // namespace Scaleform::Render
