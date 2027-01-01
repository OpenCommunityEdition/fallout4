#pragma once
#include <memory>
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "shared/extradata/mapmarkerdata.h"

class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
    virtual bool CanBeVisible() const = 0;
    virtual float QHeading() const = 0;
    virtual bool CanStickToSides() const = 0;
    virtual bool IsDirectionMarker() const = 0;
public:
    void UpdateCompassMarkerDisplay(float afCompassRadius, float afCompassDirection, float afCompassViewAngle);
    void SetCompassMarkerColor();
protected:
    HUDCompassMarkerBase(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit);
    bool bShowHUDWarningColor;
};

class HUDCompassDirectionMarker : public HUDCompassMarkerBase {
public:
    HUDCompassDirectionMarker(BSGFxDisplayObject &arParentObject, float afDirection, const char *apLocalizationString);
private:
    virtual bool CanBeVisible() const { return true; }
    virtual float QHeading() const { return fHeading; }
    virtual bool CanStickToSides() const { return false; }
    virtual bool IsDirectionMarker() const { return true; }
    BSGFxDisplayObject Direction_tf;
    float fHeading;
};

class HUDCompassMarker : public HUDCompassMarkerBase {
public:
    HUDCompassMarker(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit);
    void SetCompassMarkerData(const HUDMarkerData &arMarkerData);
    void SetCompassMarkerDataInvalid();
    const HUDMarkerData &QCompassMarkerData() const { return CompassMarkerData; }
private:
    virtual bool CanBeVisible() const { return CompassMarkerData.IsTargetTypeValid(); }
    virtual float QHeading() const { return CompassMarkerData.fHeading; }
    virtual bool CanStickToSides() const { return CompassMarkerData.IsQuestMarker(); }
    virtual bool IsDirectionMarker() const { return false; }
    HUDMarkerData CompassMarkerData;
    BSFixedStringCS MajorFrameLabel;
    BSFixedStringCS MinorFrameLabel;
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spLocationIcon_mc;
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spMarkerShape_mc;
    float MarkerDistanceSqr;
    MARKER_TYPE eMapMarkerType;
};
