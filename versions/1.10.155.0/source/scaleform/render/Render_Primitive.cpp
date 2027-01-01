#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_vertex.h"

namespace Scaleform { namespace Render {

bool PrimitiveFill::IsSolid(PrimitiveFillType aePrimitiveFillType) {
    return aePrimitiveFillType >= PrimFill_None && aePrimitiveFillType <= PrimFill_SolidColor;
}

bool PrimitiveFill::HasTexture(PrimitiveFillType aePrimitiveFillType) {
    return aePrimitiveFillType >= PrimFill_Texture;
}

FillData::FillData(FillType aeFillType) : Type(aeFillType), Color(0), PrimFill(PrimFill_VColor_EAlpha) {
    FillMode.Fill = 0;
    pVFormat = &VertexXY16iCF32::Format;
    if (aeFillType == Fill_Mask) {
        PrimFill = static_cast<PrimitiveFillType>(aeFillType);
        pVFormat = &VertexXY16i::Format;
    }
}

FillData::FillData(unsigned long aiValue) : Type(Fill_SolidColor), Color(aiValue), PrimFill(PrimFill_SolidColor) {
    FillMode.Fill = 0;
    pVFormat = &VertexXY16i::Format;
}

FillData::FillData(GradientData *apGradientData) : Type(Fill_Gradient), pGradient(apGradientData), PrimFill(PrimFill_Texture_EAlpha) {
    FillMode.Fill = 3;
    pVFormat = &VertexXY16iCF32::Format;
}

void MaskPrimitive::Insert(unsigned __int64 aiValue, const MatrixPoolImpl::HMatrix &arHMatrix) {
    MaskAreas.InsertAt(aiValue, arHMatrix);
}

void MaskPrimitive::Remove(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    MaskAreas.RemoveMultipleAt(aiValue, aiValue2);
}

void MaskPrimitive::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    if (arRenderQueueProcessor.GetQueueEmitFilter() == RenderQueueProcessor::QPF_All)
        arRenderQueueProcessor.GetHAL()->PushMask_BeginSubmit(this);
}

void CacheablePrimitive::Insert(unsigned __int64 aiValue, const MatrixPoolImpl::HMatrix &arHMatrix) {
    PrimitiveArea.InsertAt(aiValue, arHMatrix);
}

RenderQueueItem::QIPrepareResult FilterPrimitive::Prepare(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor,
                                                          bool abValue) {
    if (arRenderQueueProcessor.GetHAL()->shouldRenderFilters(this))
        arRenderQueueProcessor.GetHAL()->PrepareCacheable(this, !pFilters);
    return RenderQueueItem::QIP_Done;
}

RenderQueueItem::QIPrepareResult BlendPrimitive::Prepare(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor,
                                                         bool abValue) {
    if (BlendModeValue == Blend_Invalid)
        arRenderQueueProcessor.GetHAL()->PrepareCacheable(this, true);
    else if (BlendState::IsTargetAllocationNeededForBlendMode(BlendModeValue))
        arRenderQueueProcessor.GetHAL()->PrepareCacheable(this, false);
    return RenderQueueItem::QIP_Done;
}

void ViewMatrix3DPrimitive::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    if (bHasViewMatrix)
        arRenderQueueProcessor.GetHAL()->PushView3D(ViewMatrix);
    else
        arRenderQueueProcessor.GetHAL()->PopView3D();
}

void ProjectionMatrix3DPrimitive::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    if (bHasProjectionMatrix)
        arRenderQueueProcessor.GetHAL()->PushProj3D(ProjectionMatrix);
    else
        arRenderQueueProcessor.GetHAL()->PopProj3D();
}

void UserDataPrimitive::EmitToHAL(RenderQueueItem &arRenderQueueItem, RenderQueueProcessor &arRenderQueueProcessor) {
    if (pUserData)
        arRenderQueueProcessor.GetHAL()->PushUserData(pUserData);
    else
        arRenderQueueProcessor.GetHAL()->PopUserData();
}

}}  // namespace Scaleform::Render
