#pragma once
#include "bsmenu/bsscaleformexternaltexture.h"
#include "game/interface/mapmarker.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/extradata/mapmarkerdata.h"

class PipboyObject;
namespace Scaleform { namespace GFx { class Movie; }}

namespace LocalMapCameraUpdate {

struct Event {
};

}  // namespace LocalMapCameraUpdate

namespace LocalMapRendered {

struct Event {
};

}  // namespace LocalMapRendered

namespace LocalMapPostRendered {

struct Event {
    Event(NiPoint3 & arTopLeft, NiPoint3 & arTopRight, NiPoint3 & arBottomLeft);
    NiPoint3 TopLeft;  // 0x0
    NiPoint3 TopRight;  // 0xc
    NiPoint3 BottomLeft;  // 0x18
};

}  // namespace LocalMapPostRendered

class PipboyMapMenu : public PipboySubMenu {
public:
    PipboyMapMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    virtual ~PipboyMapMenu();
    void SetMapPageObj(Scaleform::GFx::Value & arObj);
    void ClearMapPageObj();
    bool CheckFastTravel(unsigned int auiMarkerId);
    void CheckPlayerMarker();
    virtual void UpdateData();
    void UpdateMarkers(Scaleform::GFx::Value & arMarkerArray, MapMarker::MARKER_SCOPE aeScope);
    void UpdateTravelLocationMarkers(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie);
    void UpdateDoorMarkers(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie);
    void UpdateQuestMarkers(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie, MapMarker::MARKER_SCOPE aeScope);
    void UpdatePlayerMarker(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie, MapMarker::MARKER_SCOPE aeScope);
    void UpdateCustomMarker(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie, MapMarker::MARKER_SCOPE aeScope);
    void UpdatePowerArmorMarker(Scaleform::GFx::Value & arMarkerArray, Scaleform::GFx::Movie * apMovie, MapMarker::MARKER_SCOPE aeScope);
    static void UpdateMarker(Scaleform::GFx::Value & arSfMarker, const PipboyObject & arMarkerData, const char * strName, MARKER_TYPE aeType);
    void InitMapTextures();
    void CheckForMapTexturesLoaded();
    void SetCenteredQuestMarker(unsigned int auiFormID);
    void SetCenteredMapMarker(unsigned int auiFormID);
    void GetCenterMarker(bool abWorldMap);
    void ClearPlayerMarker();
    void SetPlayerMarker(float afMapX, float afMapY);
    void OnLeftStickInput(float afXDelta, float afYDelta);
    void OnRightStickInput(float afXDelta, float afYDelta);
protected:
    BSScaleformExternalTexture WorldMapTexture;  // 0x18
    Scaleform::GFx::Value MapPageObj;  // 0x30
    unsigned int CenteredQuestMarkerID;  // 0x50
    unsigned int CenteredMapMarkerID;  // 0x54
    unsigned int uiQueuedFastTravelId;  // 0x58
    bool bMapTexturesSentToMenu;  // 0x5c
    bool bRequestedDelayedLocalMapRender;  // 0x5d
};
