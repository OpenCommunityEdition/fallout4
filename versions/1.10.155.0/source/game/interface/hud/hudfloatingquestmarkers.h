#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmarkerdata.h"

class BSTArrayHeapAllocator;
namespace Scaleform { namespace GFx { class Value; }}

class HUDFloatingQuestMarkers : public HUDComponentBase {
public:
    class QuestMarker : public BSGFxShaderFXTarget {
    public:
        QuestMarker(BSGFxDisplayObject &arParentObject, const BSGFxDisplayObject::DisplayObjectInit &arObjectInit);
        void SetCompassMarkerData(const HUDMarkerData &arMarkerData);
        void SetCompassMarkerDataInvalid();
        const HUDMarkerData &QCompassMarkerData() const;
        void SetCompassMarkerColor();
    protected:
        HUDMarkerData CompassMarkerData;
        BSFixedStringCS MajorFrameLabel;
        bool bShowHUDWarningColor;
    };
    HUDFloatingQuestMarkers(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
    void UpdateFloatingQuestMarkers();
    BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker, std::default_delete<HUDFloatingQuestMarkers::QuestMarker> >, BSTArrayHeapAllocator> FloatingQuestMarkersA;
    bool ShowFQMSettingEnabled;
};
