#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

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
    BGSWorldLocation(const NiPoint3 &arPoint, TESForm *apSpace) : Point(arPoint), pSpace(apSpace) {}
    BGSWorldLocation() : Point(NiPoint3::ZERO), pSpace(0) {}
    void Clear();
    void SetPoint(const NiPoint3 &arPoint) {
        Point.x = arPoint.x;
        Point.y = arPoint.y;
        Point.z = arPoint.z;
    }
    void SetSpace(TESForm *);
    void SetLocation(const NiPoint3 &arPoint, TESForm *apSpace) {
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
