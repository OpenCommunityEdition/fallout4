#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"

class BSInputEventUser;
class BSTArrayHeapAllocator;
class InputEvent;
class MenuControls;
struct CameraZoomHandler;
struct ClickHandler;
struct DisconnectHandler;
struct GFxConvertHandler;
struct MenuOpenHandler;
struct PipboyHandler;
struct QuickSaveLoadHandler;
struct ScreenshotHandler;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class MenuControls : public BSInputEventReceiver, public BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer> {
public:
    MenuControls();
    ~MenuControls();
    bool IsScreenshotQueued();
    bool IsMultiScreenshotQueued();
    bool QueueScreenshot();
    void ForcePauseGame();
    void ForceResumeGame();
protected:
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    void RegisterHandler(BSInputEventUser * apHandler);
    void UnregisterHandler(BSInputEventUser * apHandler);
    void PerFrameReset();
    bool ShouldProcessMenuInput();
private:
    void RegisterHandlers();
    void UnregisterHandlers();
protected:
    BSTArray<BSInputEventUser *, BSTArrayHeapAllocator> HandlersA;  // 0x18
private:
    GFxConvertHandler * pConvertHandler;  // 0x30
    DisconnectHandler * pDisconnectHandler;  // 0x38
    ClickHandler * pClickHandler;  // 0x40
    QuickSaveLoadHandler * pQuickSaveLoadHandler;  // 0x48
    MenuOpenHandler * pMenuOpenHandler;  // 0x50
    ScreenshotHandler * pScreenshotHandler;  // 0x58
    CameraZoomHandler * pCameraZoomHandler;  // 0x60
    PipboyHandler * pPipboyHandler;  // 0x68
};
