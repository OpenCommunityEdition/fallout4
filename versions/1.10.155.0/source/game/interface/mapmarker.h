#pragma once

class NiAVObject;
class NiPoint3;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
template <class T, class U> class BSPointerHandle;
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
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const TeleportPath *apPathToRef,
            MapMarker::MARKER_SCOPE aeScope, bool abValidatePath);
    static bool GetPlayerMapPosition(NiPoint3 &arPlayerPos, TESWorldSpace *apWorldSpace, NiAVObject *apCameraRoot);
    static void CreatePlayerMarker();
    static void DeletePlayerMarker();
private:
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMarkerLoc_S;
};
