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
    BGSWorldLocation(const BSPathingLocation & arPathingLocation);
    BGSWorldLocation(const NiPoint3 & arPoint, TESForm * apSpace);
    BGSWorldLocation();
    void Clear();
    void SetPoint(const NiPoint3 & arPoint);
    void SetSpace(TESForm *);
    void SetLocation(const NiPoint3 & arPoint, TESForm * apSpace);
    const NiPoint3 & GetPoint() const;
    TESForm * GetSpace() const;
    TESObjectCELL * GetCell() const;
    bool GetCellOrWorld(TESObjectCELL *& arpCell, TESWorldSpace *& arpWorld) const;
    bool IsValid() const;
    bool IsLocationLoaded() const;
    bool IsLocationAttached() const;
    float GetDistanceSquared(const BGSWorldLocation & arWorldLocation) const;
    float GetDistance(const BGSWorldLocation & arWorldLocation) const;
    float GetModifiedDistanceSquared(const BGSWorldLocation & arWorldLocation, const NiPoint3 & arCoordMult) const;
    float GetModifiedDistance(const BGSWorldLocation & arWorldLocation, const NiPoint3 & arCoordMult) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static bool CheckSpace(TESForm * apSpace);
    static BGSWorldLocation INVALID;
protected:
    NiPoint3 Point;  // 0x0
    TESForm * pSpace;  // 0x10
};
