#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#ifdef BS_ALT_BGSWORLDLOCATION   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/TESForms/World/BGSWorldLocation.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\world\\BGSWorldLocation.h"
#endif

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingLocation;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class BGSWorldLocation {
public:
    BGSWorldLocation(const BSPathingLocation &arPathingLocation);
    BGSWorldLocation(const NiPoint3 &arPoint, TESForm *apSpace) : Point(arPoint), pSpace(apSpace) {
        BSASSERT(36, CheckSpace(pSpace), "Space on BGSWorldLocation is invalid");
    }
    BGSWorldLocation() : Point(NiPoint3::ZERO), pSpace(0) {}
    void Clear() {
        Point = NiPoint3::ZERO;
        pSpace = 0;
    }
    void SetPoint(const NiPoint3 &arPoint) {
        Point.x = arPoint.x;
        Point.y = arPoint.y;
        Point.z = arPoint.z;
    }
    void SetSpace(TESForm *);
    void SetLocation(const NiPoint3 &arPoint, TESForm *apSpace) {
        BSASSERT(43, CheckSpace(apSpace), "Space on BGSWorldLocation is invalid");
        Point = arPoint;
        pSpace = apSpace;
    }
    const NiPoint3 &GetPoint() const { return Point; }
    TESForm *GetSpace() const { return pSpace; }
    TESObjectCELL *GetCell() const;
    bool GetCellOrWorld(TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld) const;
    bool IsValid() const { return pSpace != 0; }
    bool IsLocationLoaded() const;
    bool IsLocationAttached() const;
    float GetDistanceSquared(const BGSWorldLocation &arWorldLocation) const;
    float GetDistance(const BGSWorldLocation &arWorldLocation) const;
    float GetModifiedDistanceSquared(const BGSWorldLocation &arWorldLocation, const NiPoint3 &arCoordMult) const;
    float GetModifiedDistance(const BGSWorldLocation &arWorldLocation, const NiPoint3 &arCoordMult) const;
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    static bool CheckSpace(TESForm *apSpace);
    static BGSWorldLocation INVALID;
protected:
    NiPoint3 Point;
    TESForm *pSpace;
};
