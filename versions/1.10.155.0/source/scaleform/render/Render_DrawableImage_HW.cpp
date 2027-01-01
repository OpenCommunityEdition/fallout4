#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render {

void DICommand_Draw::ExecuteDiscard() {
    pImage->GetContext()->AddTreeRootToKillList(pRoot);
}

void DICommand_Compare::ExecuteHWCopyAction(DICommandContext &arDICommandContext, Texture **apTexture,
                                            const Matrix2x4<float> *apMatrix2x4) const {
    *apTexture = pSource->GetRenderTarget()->GetTexture();
    apTexture[1] = pImageCompare1->GetRenderTarget()->GetTexture();
    arDICommandContext.pHAL->DrawableCompare(apTexture, apMatrix2x4);
}

void DICommand_Threshold::ExecuteHWCopyAction(DICommandContext &arDICommandContext, Texture **apTexture,
                                              const Matrix2x4<float> *apMatrix2x4) const {}

}}  // namespace Scaleform::Render
