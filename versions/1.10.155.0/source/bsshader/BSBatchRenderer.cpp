#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsbatchrenderer.local.h"

BSBatchRenderer::CommandBufferPassesDataEntry::CommandBufferPassesDataEntry() : pData(0), uiGroupAndPass(0) {}

BSBatchRenderer::CommandBufferPassesData::~CommandBufferPassesData() {}

BSBatchRenderer::CommandBufferPassesDataEntry::~CommandBufferPassesDataEntry() {}

int IndexIntCompare(unsigned int apitem1, unsigned int apitem2) {
    return apitem1 < apitem2 ? -1 : 1;
}

void BSBatchRenderer::RenderPersistentPassList(PersistentPassList &arPassList, bool abAlphaPass) {
    if (arPassList.pHead)
        RenderPersistentPassListImpl(arPassList, abAlphaPass);
}

namespace {

RenderPassDepthSortFunctor::~RenderPassDepthSortFunctor() {}

}  // namespace

void BSBatchRenderer::ResetShadowState() {
    pLastShader = 0;
    uiLastPass = 0;
    pLastMaterial = 0;
}
