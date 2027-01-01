#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_drawableimage_queue.local.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_threadcommandqueue.h"

namespace Scaleform { namespace Render {

unsigned int DICommand::GetRenderCaps() const {
    unsigned int uiCPUCaps = GetCPUCaps();
    if (pImage && pImage->GetContext() && pImage->GetContext()->GetQueue()) {
        Interfaces kInterfaces(0, 0, 0, 0);
        pImage->GetContext()->GetQueue()->GetRenderInterfaces(&kInterfaces);
        if (kInterfaces.pHAL)
            return kInterfaces.pHAL->DrawableCommandGetFlags(this) | uiCPUCaps;
        return uiCPUCaps;
    }
    return uiCPUCaps;
}

void DICommandQueue::lockCommandSetAndWait(DICommandSet **apDICommandSet) {
    CommandSetMutex.DoLock();
    while (*apDICommandSet)
        CommandSetWC.Wait(&CommandSetMutex, 0xFFFFFFFF);
}

void DICommandQueue::unlockCommandSet() {
    CommandSetMutex.Unlock();
}

void DICommandQueue::OnNextCapture(ContextImpl::RenderNotify *apRenderNotify) {
    AddRef();
    updateCPUModifiedImagesRT();
    ExecuteNextCapture(apRenderNotify);
    Release();
}

void DICommandQueue::OnShutdown() {}

ExecuteCommandsRTSceneManagement::ExecuteCommandsRTSceneManagement(HAL &arHAL) : hal(arHAL), SceneHandled(false), WasInFrame(true),
                                                                   WasInScene(false) {}

void ExecuteCommandsRTSceneManagement::OpenScene() {
    if (!SceneHandled) {
        if ((hal.GetHALState() & 4) != 0) {
            WasInScene = true;
            hal.EndScene();
        }
        if ((hal.GetHALState() & 2) == 0) {
            hal.BeginFrame();
            WasInFrame = false;
        }
        SceneHandled = true;
    }
}

void ExecuteCommandsRTSceneManagement::CloseScene() {
    if (SceneHandled) {
        if (!WasInFrame)
            hal.EndFrame();
        if (WasInScene)
            hal.BeginScene();
    }
}

}}  // namespace Scaleform::Render
