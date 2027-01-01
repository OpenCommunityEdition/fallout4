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
    HUDMarkerData(TESObjectREFR & arTargetREFR, MarkerIconTypes aeMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);
    HUDMarkerData();
    const BSFixedStringCS & GetMajorFrame() const;
    const BSFixedStringCS & GetMinorFrame() const;
    const BSFixedStringCS & GetFlashSymbolNameForMapMarker() const;
    float QQuestMarkerDisplayDistance() const;
    float CalculateQuestMarkerDisplayScale() const;
    float CalculateLocationMarkerScale() const;
    float CalculateLocationMarkerAlpha() const;
    bool IsMatchFor(const HUDMarkerData & arRHS) const;
    bool CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float> & visibleRect);
    bool FloatingMarkerCanBeVisible(float fdist) const;
    float CalculateFloatingQuestMarkerAlpha() const;
    bool IsQuestMarker() const;
    bool IsEnemyMarker() const;
    bool QIsHostile() const;
    bool IsLocationMarker() const;
    bool IsTargetTypeValid() const;
    void SetMarkerDataInvalid();
    bool DisplaysMarkerDistance() const;
    bool IgnoreHeightDifference() const;
    static float fMarkerRevealDistSqr;
    static float fMarkerFullAlphaDistanceSqr;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;  // 0x0
    NiPoint3 tMarkerLocation;  // 0x4
    NiPoint2 MovieCoords;  // 0x10
    float fHeading;  // 0x18
    float fDistanceToPlayerSqr;  // 0x1c
    float fMarkerDisplayDistance;  // 0x20
    MarkerIconTypes eMarkerIconType;  // 0x24
    RelativeMarkerHeight eRelativeMarkerHeight;  // 0x28
    MapMarkerSubCategories eMapMarkerSubCategories;  // 0x2c
    MARKER_TYPE eMapMarkerType;  // 0x30
    bool bShowFloatingQuestMarker;  // 0x34
    bool bHostile;  // 0x35
};
