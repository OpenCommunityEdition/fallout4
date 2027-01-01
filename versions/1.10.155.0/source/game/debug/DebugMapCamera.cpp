#include "bscore/bsassert.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bssubindextrishape.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bstinterpolator.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/worldcamerastates.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/debug/debugmapcamera.h"
#include "game/interface/buildabot.h"
#include "game/interface/mapmarker.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/world/tesweather.h"

namespace UserEvents { const BSFixedString &QLook(); }
namespace UserEvents { const BSFixedString &QMapLookMode(); }
namespace UserEvents { const BSFixedString &QMove(); }
namespace UserEvents { const BSFixedString &QZoomIn(); }
namespace UserEvents { const BSFixedString &QZoomOut(); }
namespace UserEvents { const BSFixedString &QLook(); }
namespace UserEvents { const BSFixedString &QMove(); }
namespace UserEvents { const BSFixedString &QZoomIn(); }
namespace UserEvents { const BSFixedString &QZoomOut(); }
extern BSPointerHandle<Actor> hPlayer;
#undef BS_FILE
#define BS_FILE "Debug\\DebugMapCamera.cpp"
extern SettingT<INISettingCollection> fWorldMinHeight_G;

SettingT<INISettingCollection> fDebugMapLookMouseSpeed_G("fDebugMapLookMouseSpeed:MapMenu", 3.0f);

SettingT<INISettingCollection> fDebugMapLookGamepadSpeed_G("fDebugMapLookGamepadSpeed:MapMenu", 1.5f);

SettingT<INISettingCollection> fDebugMapZoomMouseSpeed_G("fDebugMapZoomMouseSpeed:MapMenu", 2.0f);

SettingT<INISettingCollection> fDebugMapCameraNearClip_G("fDebugMapCameraNearClip:MapMenu", 128.0f);

SettingT<INISettingCollection> fDebugMapCameraWorldMinHeight_G("fDebugMapCameraWorldMinHeight:MapMenu", 5000.0f);

bool DebugMapCamera::InputHandler::ShouldHandleEvent(const InputEvent *apEvent) {
    return apEvent && (UserEvents::QMapLookMode() == apEvent->QUserEvent() || UserEvents::QLook() == apEvent->QUserEvent() ||
                       UserEvents::QZoomIn() == apEvent->QUserEvent() || UserEvents::QZoomOut() == apEvent->QUserEvent() ||
                       UserEvents::QMove() == apEvent->QUserEvent());
}

void DebugMapCamera::InputHandler::HandleEvent(const MouseMoveEvent *apEvent) {
    if (apEvent) {
        if (pCamera) {
            NiPoint2 input(static_cast<float>(apEvent->QMouseInputX()), static_cast<float>(apEvent->QMouseInputY()));
            PlayerControls::QInstance().ProcessLookInput(input, nullptr);
            input *= fDebugMapLookMouseSpeed_G.Float();
            pCamera->AddRotationInput(-input.y, input.x);
        }
        apEvent->SetHandled_Stop();
    }
}

void DebugMapCamera::InputHandler::HandleEvent(const ThumbstickEvent *apEvent) {
    if (apEvent) {
        if (pCamera) {
            if (UserEvents::QMapLookMode() == apEvent->QUserEvent() || UserEvents::QLook() == apEvent->QUserEvent()) {
                NiPoint2 input(apEvent->QXValue(), apEvent->QYValue());
                PlayerControls::QInstance().ProcessLookInput(input, nullptr);
                input *= fDebugMapLookGamepadSpeed_G.Float();
                pCamera->AddRotationInput(-input.y, input.x);
            } else if (UserEvents::QMove() == apEvent->QUserEvent()) {
                pCamera->AddTranslationInput(appTimer.QRealTimeDeltaSeconds() * apEvent->QXValue(), appTimer.QRealTimeDeltaSeconds() * apEvent->QYValue(), 0.0f);
            }
        }
        apEvent->SetHandled_Stop();
    }
}

void DebugMapCamera::InputHandler::HandleEvent(const ButtonEvent *apEvent) {
    if (apEvent) {
        if (pCamera) {
            float fzoomValue;
            if (apEvent->QDevice() == ID_MOUSE)
                fzoomValue = fDebugMapZoomMouseSpeed_G.Float() * apEvent->QAnalogValue() * appTimer.QRealTimeDeltaSeconds();
            else
                fzoomValue = appTimer.QRealTimeDeltaSeconds() * apEvent->QAnalogValue();

            if (UserEvents::QZoomOut() == apEvent->QUserEvent())
                fzoomValue *= -1.0f;
            pCamera->AddZoomInput(fzoomValue);
        }
        apEvent->SetHandled_Stop();
    }
}

DebugMapCamera::DebugMapCamera()
    : pPreviousWeather(nullptr), iPreviousSkyMode(0), fPreviousMapCameraMinHeight(0.0f), bTreesCulled(false), bLODCulled(false),
      bFirstPersonCulled(false), bIsActive(false) {
}

DebugMapCamera::~DebugMapCamera() {
}

void DebugMapCamera::Update() {
    if (bIsActive) {
        BSInputEventQueue::QInstance().StartInputProcessing(Handler);
        Camera.Update();
    }
}
