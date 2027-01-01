#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_hal.local.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_viewport.h"

namespace Scaleform { namespace Render {

void MatrixState::SetUserMatrix(const Matrix2x4<float> &arMatrix2x4) {
    SetUserMatrix(arMatrix2x4, arMatrix2x4);
}

void MatrixState::CopyFrom(MatrixState *apMatrixState) {
    Copy(this, apMatrixState);
}

void MatrixState::CopyTo(MatrixState *apMatrixState) {
    Copy(apMatrixState, this);
}

void Viewport::SetStereoViewport(unsigned int auiValue) {
    switch (Flags & 0xC0) {
    case 128:
        Width >>= 1;
        Left >>= 1;
        if (auiValue == 2)
            Left += BufferWidth >> 1;
        break;
    case 64:
        Height >>= 1;
        Top >>= 1;
        if (auiValue == 2)
            Top += BufferHeight >> 1;
        break;
    }
}

Matrix2x4<float> &MatrixState::GetFullViewportMatrix(const Size<int> &arSize) {
    return FullViewportMVP;
}

const Matrix4x4<float> &MatrixState::GetUVP() const {
    recalculateUVPOC();
    return UVPO;
}

void HAL::FinishFrame() {}

void HALBeginDisplayItem::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    arRenderQueueProcessor.GetHAL()->beginDisplay(static_cast<BeginDisplayData *>(arRenderQueueItem.GetData()));
}

void HALEndDisplayItem::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    arRenderQueueProcessor.GetHAL()->endDisplay();
}

void HAL::EndDisplay() {
    if ((HALState & HS_SceneInDisplay) == 0) {
        RenderQueueItem kRenderQueueItem(&HALEndDisplayItem::Instance, 0);
        Draw(kRenderQueueItem);
    } else {
        Flush();
        endDisplay();
    }
}

void HAL::Flush() {
    GetRQProcessor().Flush();
}

RenderTarget *HAL::GetDefaultRenderTarget() {
    if (RenderTargetStack.GetSize() == 0)
        return 0;
    return RenderTargetStack[0].pRenderTarget;
}

void HAL::checkState_EmitWarnings(unsigned int auiValue, const char *apString) {}

void HAL::applyBlendMode(const HAL::HALBlendState &arHALBlendState) {
    applyBlendMode(arHALBlendState.Mode, arHALBlendState.SourceAc, arHALBlendState.ForceAc);
}

void HAL::applyBlendModeEnable(bool abValue) {
    if (CurrentBlendState.BlendEnable != abValue) {
        applyBlendModeEnableImpl(abValue);
        CurrentBlendState.BlendEnable = abValue;
    }
}

void HAL::beginMaskDisplay() {
    HALState &= ~HS_DrawingMask;
    StencilChecked = false;
    StencilAvailable = false;
    MultiBitStencil = false;
    DepthBufferAvailable = false;
}

void HAL::applyRasterMode(HAL::RasterModeType aeRasterModeType) {
    if (aeRasterModeType != AppliedSceneRasterMode) {
        applyRasterModeImpl(aeRasterModeType);
        AppliedSceneRasterMode = aeRasterModeType;
    }
}

void HAL::GetStats(HAL::Stats *apStats, bool abValue) {
    *apStats = AccumulatedStats;
    if (abValue) {
        AccumulatedStats.RTChanges = 0;
        AccumulatedStats.Filters = 0;
        AccumulatedStats.Triangles = 0;
        AccumulatedStats.Masks = 0;
        AccumulatedStats.Primitives = 0;
        AccumulatedStats.Meshes = 0;
    }
}

}}  // namespace Scaleform::Render
