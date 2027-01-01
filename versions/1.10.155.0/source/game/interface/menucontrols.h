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
    virtual void PerformInputProcessing(const InputEvent *apQueueHead);
    void RegisterHandler(BSInputEventUser *apHandler);
    void UnregisterHandler(BSInputEventUser *apHandler);
    void PerFrameReset();
    bool ShouldProcessMenuInput();
private:
    void RegisterHandlers();
    void UnregisterHandlers();
protected:
    BSTArray<BSInputEventUser *, BSTArrayHeapAllocator> HandlersA;
private:
    GFxConvertHandler *pConvertHandler;
    DisconnectHandler *pDisconnectHandler;
    ClickHandler *pClickHandler;
    QuickSaveLoadHandler *pQuickSaveLoadHandler;
    MenuOpenHandler *pMenuOpenHandler;
    ScreenshotHandler *pScreenshotHandler;
    CameraZoomHandler *pCameraZoomHandler;
    PipboyHandler *pPipboyHandler;
};
