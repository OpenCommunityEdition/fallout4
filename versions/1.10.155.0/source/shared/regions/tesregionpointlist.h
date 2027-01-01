#pragma once
#include "bscore/bssimplelist.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/regions/tesregionpoint.h"

class TESFile;
class TESRegionPointList;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
    struct ScaleResult {
        bool Matches(const TESRegionPoint * apPoint, float afDistance) const;
        TESRegionPoint point;  // 0x0
        float fdist;  // 0x8
        float fscale;  // 0xc
    };
private:
    TESRegionPointList(const TESRegionPointList & abOwnsPointMemory);
public:
    TESRegionPointList(bool abOwnsPointMemory);
    ~TESRegionPointList();
    bool LoadPoints(TESFile * apFile);
    unsigned int GetDistanceInsideAtMax() const;
    void SetDistanceInsideAtMax(unsigned int aiDistance);
    bool Add(TESRegionPoint * apPoint, float afMaxDelta);
    bool AddBetweenPoints(TESRegionPoint * apPoint, float afDelta);
    bool RemoveRPL(TESRegionPoint * apPoint, float afMaxDelta);
    void Clear();
    bool Move(TESRegionPoint * apOldPointToFind, TESRegionPoint * apNewPoint, float afMaxDeltaFind, float afMaxDeltaSet);
    void MoveList(TESRegionPoint * apMove);
    bool Find(const TESRegionPoint *apFind, float afMaxDelta) const { return Find(const_cast<TESRegionPoint *>(apFind), afMaxDelta) != 0; }
    TESRegionPoint * Find(TESRegionPoint * apFind, float afMaxDelta) const;
    void RecalculateExtents();
    float GetMinX() const;
    float GetMaxX() const;
    float GetMinY() const;
    float GetMaxY() const;
    unsigned int ItemsInList() const { return iCount; }
    bool IntersectsRect(const NiPoint2 & aRectMin, const NiPoint2 & aRectMax) const;
    TESRegionPointList * Copy(TESRegionPointList * apCopyInto);
    bool Validate(bool abMinPointsTest) const;
    bool CanAddBetweenPoints(const TESRegionPoint * apPoint, float afDelta) const;
    bool SelfIntersects(bool abClosePolygon) const;
    bool IsInsideRegion(const TESRegionPoint * apTest) const;
    float GetScaleBasedOnLocation(const TESRegionPoint * apTest, float afDistInsideAtMax);
    TESRegionPoint * GetNearestPoint(const TESRegionPoint * apTest) const;
    bool SegmentIntersects(const TESRegionPoint * apVertice1, const TESRegionPoint * apVertice2) const;
    float CalcDistanceToPoint(const TESRegionPoint * apTest) const;
private:
    void operator=(const TESRegionPointList &);
protected:
    TESRegionPointList::ScaleResult * pLastScaleResult;  // 0x10
    bool bOwnsPointMemory;  // 0x18
    NiPoint2 Minimums;  // 0x1c
    NiPoint2 Maximums;  // 0x24
    unsigned int iDistanceInsideAtMax;  // 0x2c
    unsigned int iCount;  // 0x30
};
