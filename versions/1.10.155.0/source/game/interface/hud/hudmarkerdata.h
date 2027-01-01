#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/mapmarkerdata.h"

class BSFixedStringCS;
class HUDMarkerData;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;
namespace Scaleform { namespace Render { template <class T> class Rect; }}

enum MarkerIconTypes {
    MIT_MARKER_INVALID,
    MIT_MARKER_QUEST,
    MIT_MARKER_QUEST_DOOR,
    MIT_MARKER_PLAYERSET,
    MIT_MARKER_ENEMY,
    MIT_MARKER_LOCATIONS,
    MIT_MARKER_ENEMY_TARGETED,
    MIT_MARKER_POWER_ARMOR,
    MIT_MARKER_DOGMEAT,
    MIT_MARKER_TEAMMATE,
    MIT_MARKER_RECON,
};

class HUDMarkerData {
public:
    HUDMarkerData(TESObjectREFR &arTargetREFR, MarkerIconTypes aeMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);
    HUDMarkerData();
    const BSFixedStringCS &GetMajorFrame() const;
    const BSFixedStringCS &GetMinorFrame() const;
    const BSFixedStringCS &GetFlashSymbolNameForMapMarker() const;
    float QQuestMarkerDisplayDistance() const { return fMarkerDisplayDistance; }
    float CalculateQuestMarkerDisplayScale() const;
    float CalculateLocationMarkerScale() const;
    float CalculateLocationMarkerAlpha() const;
    bool IsMatchFor(const HUDMarkerData &arRHS) const;
    bool CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float> &visibleRect);
    bool FloatingMarkerCanBeVisible(float fdist) const;
    float CalculateFloatingQuestMarkerAlpha() const;

    bool IsQuestMarker() const {
        return eMarkerIconType == MIT_MARKER_QUEST || eMarkerIconType == MIT_MARKER_QUEST_DOOR;
    }

    bool IsEnemyMarker() const;
    bool QIsHostile() const { return bHostile; }
    bool IsLocationMarker() const { return eMarkerIconType == MIT_MARKER_LOCATIONS; }
    bool IsTargetTypeValid() const { return eMarkerIconType != MIT_MARKER_INVALID; }
    void SetMarkerDataInvalid() { eMarkerIconType = MIT_MARKER_INVALID; }

    bool DisplaysMarkerDistance() const {
        return eMarkerIconType == MIT_MARKER_QUEST || eMarkerIconType == MIT_MARKER_QUEST_DOOR || eMarkerIconType == MIT_MARKER_PLAYERSET;
    }

    bool IgnoreHeightDifference() const { return eMarkerIconType == MIT_MARKER_PLAYERSET; }
    static float fMarkerRevealDistSqr;
    static float fMarkerFullAlphaDistanceSqr;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
    RelativeMarkerHeight eRelativeMarkerHeight;
    MapMarkerSubCategories eMapMarkerSubCategories;
    MARKER_TYPE eMapMarkerType;
    bool bShowFloatingQuestMarker;
    bool bHostile;
};
