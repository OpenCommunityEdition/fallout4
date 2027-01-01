#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_drawableimage_queue.local.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render {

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

void ExecuteCommandsRTSceneManagement::CloseScene() {
    if (SceneHandled) {
        if (!WasInFrame)
            hal.EndFrame();
        if (WasInScene)
            hal.BeginScene();
    }
}

}}  // namespace Scaleform::Render
