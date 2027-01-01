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
    HUDCompassMarkerBase(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
    bool bShowHUDWarningColor;  // 0xb0
};

class HUDCompassDirectionMarker : public HUDCompassMarkerBase {
public:
    HUDCompassDirectionMarker(BSGFxDisplayObject & arParentObject, float afDirection, const char * apLocalizationString);
private:
    virtual bool CanBeVisible() const;
    virtual float QHeading() const;
    virtual bool CanStickToSides() const;
    virtual bool IsDirectionMarker() const;
    BSGFxDisplayObject Direction_tf;  // 0xb8
    float fHeading;  // 0x108
};

class HUDCompassMarker : public HUDCompassMarkerBase {
public:
    HUDCompassMarker(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
    void SetCompassMarkerData(const HUDMarkerData & arMarkerData);
    void SetCompassMarkerDataInvalid();
    const HUDMarkerData & QCompassMarkerData() const;
private:
    virtual bool CanBeVisible() const;
    virtual float QHeading() const;
    virtual bool CanStickToSides() const;
    virtual bool IsDirectionMarker() const;
    HUDMarkerData CompassMarkerData;  // 0xb8
    BSFixedStringCS MajorFrameLabel;  // 0xf0
    BSFixedStringCS MinorFrameLabel;  // 0xf8
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spLocationIcon_mc;  // 0x100
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spMarkerShape_mc;  // 0x108
    float MarkerDistanceSqr;  // 0x110
    MARKER_TYPE eMapMarkerType;  // 0x114
};
