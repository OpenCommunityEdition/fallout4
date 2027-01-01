#pragma once

namespace Scaleform { namespace Render { class ExecuteCommandsRTSceneManagement; class HAL; }}

namespace Scaleform {

namespace Render {

class ExecuteCommandsRTSceneManagement {
public:
    ExecuteCommandsRTSceneManagement(Scaleform::Render::HAL &);
    void OpenScene();
    void CloseScene();
private:
    Scaleform::Render::ExecuteCommandsRTSceneManagement & operator=(const Scaleform::Render::ExecuteCommandsRTSceneManagement &);
    Scaleform::Render::HAL & hal;  // 0x0
    bool SceneHandled;  // 0x8
    bool WasInFrame;  // 0x9
    bool WasInScene;  // 0xa
};

}  // namespace Render

}  // namespace Scaleform
