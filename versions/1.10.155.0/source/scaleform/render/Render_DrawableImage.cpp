#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage.local.h"
#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_threadcommandqueue.h"

namespace Scaleform { namespace Render {

void DrawableImageContext::GetRenderInterfacesRT(Interfaces *apInterfaces) {
    pRTCommandQueue->GetRenderInterfaces(apInterfaces);
    if (IDefaults.pTextureManager)
        apInterfaces->pTextureManager = IDefaults.pTextureManager;
    if (IDefaults.pHAL)
        apInterfaces->pHAL = IDefaults.pHAL;
    if (IDefaults.pRenderer2D)
        apInterfaces->pRenderer2D = IDefaults.pRenderer2D;
    if (IDefaults.RenderThreadID)
        apInterfaces->RenderThreadID = IDefaults.RenderThreadID;
}

void DrawableImageContext::OnCapture() {
    if (RContext)
        RContext->Capture();
    if (Queue)
        Queue->OnCapture();
    processTreeRootKillList();
}

void DrawableImageContext::OnNextCapture(ContextImpl::RenderNotify *apRenderNotify) {
    if (RContext)
        RContext->NextCapture(apRenderNotify, ContextImpl::Context::Capture_Immediate);
    if (Queue)
        Queue->OnNextCapture(apRenderNotify);
}

void DrawableImageContext::OnShutdown(bool abValue) {
    if (Queue) {
        if (abValue)
            Queue->ExecuteCommandsAndWait();
        else
            Queue->DiscardCommands();
        Queue = 0;
    }
    pControlContext = 0;
    if (RContext) {
        processTreeRootKillList();
        if (abValue) {
            RContext->~Context();
            RContext = 0;
        } else {
            RContext->Shutdown(false);
        }
    }
}

void DrawableImageContext::ExecuteNextCapture(ContextImpl::RenderNotify *apRenderNotify) {
    if (RContext)
        RContext->NextCapture(apRenderNotify, ContextImpl::Context::Capture_Immediate);
}

DestroyDrawableImageThreadCommand::DestroyDrawableImageThreadCommand(DrawableImage *apDrawableImage) : pDrawableImage(apDrawableImage) {}

void DestroyDrawableImageThreadCommand::Execute() {
    delete pDrawableImage;
}

bool DrawableImage::isMapped() const {
    return (static_cast<unsigned char>(DrawableImageState) & Operator_GE) != 0;
}

bool DrawableImage::Decode(ImageData *apImageData, void (*apValue)(unsigned char *, const unsigned char *, unsigned __int64, Palette *,
                           void *), void *apBuffer) const {
    return false;
}

void DrawableImage::TextureLost(Image::TextureLossReason aeTextureLossReason) {
    if (aeTextureLossReason == Image::TLR_DeviceLost)
        pRT = 0;
}

}}  // namespace Scaleform::Render
