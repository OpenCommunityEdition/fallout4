#pragma once

class IMovementDebugRenderingInterface {
public:
    virtual ~IMovementDebugRenderingInterface() {}
    virtual void EnableDebugRendering() = 0;
    virtual void DisableDebugRendering() = 0;
    IMovementDebugRenderingInterface() {}
};
