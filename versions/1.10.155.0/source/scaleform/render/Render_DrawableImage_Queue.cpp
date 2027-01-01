#include "scaleform/render/render_drawableimage_queue.h"
#include "scaleform/render/render_drawableimage_queue.local.h"

namespace Scaleform { namespace Render {

void DICommandQueue::unlockCommandSet() {
    CommandSetMutex.Unlock();
}

void DICommandQueue::OnShutdown() {}

ExecuteCommandsRTSceneManagement::ExecuteCommandsRTSceneManagement(HAL &arHAL) : hal(arHAL), SceneHandled(false), WasInFrame(true), WasInScene(false) {}

}}  // namespace Scaleform::Render
