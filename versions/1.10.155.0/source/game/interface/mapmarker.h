#pragma once
#include "bsmain/bspointerhandle.h"

class NiAVObject;
class NiPoint3;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
template <int T, int U> class BSUntypedPointerHandle;

class MapMarker {
public:
    enum MARKER_SCOPE {
        MS_WORLD,
        MS_LOCAL,
    };
    enum MARKER_CLASS {
        MC_STANDARD,
        MC_QUEST,
        MC_PLAYER_SET,
        MC_CURRENT_LOCATION,
        MC_LINKED,
    };
    static BSPointerHandle<TESObjectREFR> GetTrackingRef(
            BSPointerHandle<TESObjectREFR> ahTarget, const TeleportPath *apPathToRef,
            MapMarker::MARKER_SCOPE aeScope, bool abValidatePath);
    static bool GetPlayerMapPosition(NiPoint3 &arPlayerPos, TESWorldSpace *apWorldSpace, NiAVObject *apCameraRoot);
    static void CreatePlayerMarker();
    static void DeletePlayerMarker();
private:
    static BSPointerHandle<TESObjectREFR> hPlayerMarkerLoc_S;
};
