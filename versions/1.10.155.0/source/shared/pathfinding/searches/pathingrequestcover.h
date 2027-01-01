#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSNavmeshInfo;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingCoverLocation;
class PathingRequestCover;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class PathingRequestCover : public PathingRequest {
public:
    PathingRequestCover(const PathingRequestCover &);
    PathingRequestCover();
    PathingRequestCover & operator=(const PathingRequestCover &);
    void SetThreat(TESObjectREFR * apRef);
    void SetThreat(const NiPoint3 & apRef);
    void SetCrouchHeight(float afCrouch);
    void SetCanCrouch(bool abCanCrouch);
    void SetMaxCoverDistance(float afDistance);
    void SetMaxHeightChange(float afHeightChange);
    void SetMaxResults(unsigned int aiResults);
    NiPoint3 GetThreat() const;
    float GetCrouchHeight() const;
    bool GetCanCrouch() const;
    float GetMaxCoverDistance() const;
    float GetMaxHeightChange() const;
    unsigned int GetMaxResults() const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest * apDest) const;
    void SetFindBothSides(bool abValue);
    void SetFindBehindTarget(bool abValue);
    void SetSortFarthestFirst(bool abValue);
    void SetSortDistanceFromTarget(bool abValue);
    void SetHideCover(bool abValue);
    void SetDistanceProjectionVector(const NiPoint3 & arVector);
    void SetActorLocation(const NiPoint3 &);
    bool GetFindBothSides();
    bool GetFindBehindTarget();
    bool GetSortFarthestFirst();
    bool GetSortDistanceFromTarget();
    bool GetHideCover();
    NiPoint3 & GetDistanceProjectionVector();
    NiPoint3 & GetActorLocation();
protected:
    NiPoint3 Threat;  // 0x140
    float fMaxCoverDistance;  // 0x14c
    float fActorCrouchHeight;  // 0x150
    float fMaxHeightChange;  // 0x154
    unsigned int iMaxResults;  // 0x158
    bool bCanCrouch;  // 0x15c
    bool bFindBothSides;  // 0x15d
    bool bFindBehindTarget;  // 0x15e
    bool bSortFarthestFirst;  // 0x15f
    bool bSortDistanceFromTarget;  // 0x160
    bool bHideCover;  // 0x161
    NiPoint3 DistanceProjectionVector;  // 0x164
    NiPoint3 ActorLocation;  // 0x170
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual ~PathingCoverLocation();
    virtual void Read(BSPathingStreamRead & aStream);
    virtual void Write(BSPathingStreamWrite & aStream) const;
    PathingCoverLocation(const NiPoint3 & aLocation, const BSNavmeshInfo * apNavMeshInfo, unsigned short ausTriangleIndex);
    PathingCoverLocation(const NiPoint3 & aLocation, TESWorldSpace * apCell);
    PathingCoverLocation(const NiPoint3 & aLocation, TESObjectCELL * apCell);
    PathingCoverLocation(TESObjectREFR * apRef);
    PathingCoverLocation(const BSPathingLocation & apRef);
    PathingCoverLocation();
    void SetEdgeOrientation(const NiPoint3 & aLeftVertex, const NiPoint3 & aRightVertex, const NiPoint3 & aDirection);
    void SetCoverData(unsigned short aiCoverVal, unsigned short aiStandVal, unsigned short aiCrouchVal, bool abLeftOpen, bool abRightOpen, unsigned char acEdge);
    PathingCoverLocation & operator=(const PathingCoverLocation & aLoc);
    unsigned char GetHeight();
    bool IsLeftSideClosest(const NiPoint3 & arPoint) const;
    unsigned int GetKey();
    static unsigned int ComputeKey(unsigned int aiNavMeshID, unsigned short aiTriangle, unsigned char aiEdge);
    unsigned __int64 GetDynamicCoverObstacleTimeStamp();
    bool CheckDynamicCoverValid(unsigned int aiLastMovedTime);
    bool IsCrouchCover() const;
    bool IsStandCover() const;
    bool IsLedgeCover() const;
    NiPoint3 LeftVertex;  // 0x38
    NiPoint3 RightVertex;  // 0x44
    NiPoint3 EdgeDirection;  // 0x50
    unsigned char cCoverHeight;  // 0x5c
    bool bStandCover;  // 0x5d
    bool bHigherThanCrouch;  // 0x5e
    bool bLeftEdgeOpen;  // 0x5f
    bool bRightEdgeOpen;  // 0x60
    unsigned char cEdge;  // 0x61
    unsigned char cState;  // 0x62
};
