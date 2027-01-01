#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "game/ai/combat/combatcoverutilities.h"

class BSGeometryConstructor;
class BSTArrayHeapAllocator;
class CombatCoverEdge;
class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverMap;
class CombatCoverReservation;
class CombatCoverSearch;
class CombatCoverSegment;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CombatCoverSegment {
public:
    CombatCoverSegment(float afStart, float afEnd) : pCoverLocation(0), fStart(afStart), fEnd(afEnd) {}
    CombatCoverSegment() {}
    bool CheckFree(float afWidth) const;
    bool CheckOffset(float afOffset, float afWidth) const;
    bool CheckOffset(float afOffset) const;
    bool CheckOverlap(const CombatCoverSegment & arSegment) const;
    float CalculateDistance(float afOffset) const;
    void SetStart(float afStart) { fStart = afStart; }
    void SetEnd(float afEnd) { fEnd = afEnd; }
    void SetData(float afStart, float afEnd, CombatCoverLocation * apCoverLocation);
    CombatCoverLocation * QCoverLocation() const { return pCoverLocation; }
    bool QFree() const { return pCoverLocation == 0; }
    float QStart() const { return fStart; }
    float QEnd() const { return fEnd; }
protected:
    CombatCoverLocation * pCoverLocation;  // 0x0
    float fStart;  // 0x8
    float fEnd;  // 0xc
};

class CombatCoverReservation {
public:
    CombatCoverReservation(const CombatCoverEdge & arCoverEdge);
    const CombatCoverEdge & QCoverEdge() const { return CoverEdge; }
    bool FindCoverReservations(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearch * apCoverSearch, BSTSmallArray<float, 32> & arOffsetArray) const;
    bool ReserveCover(CombatCoverLocation * apCoverLocation);
    CombatCoverLocation * ReserveCover(const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearch * apCoverSearch, float afCoverOffset);
    bool UnreserveCover(CombatCoverLocation * apCoverLocation);
    void FindUnreservedSegment(float afOffset, CombatCoverSegment & arSegment) const;
    bool ValidateCoverEdge();
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor);
protected:
    void ReserveCoverSegment(CombatCoverLocation * apCoverLocation, unsigned int auiSegment, float afWidth);
    unsigned int FindSegment(float afOffset) const;
    bool CheckOffset(float afOffset, float afWidth) const;
    bool FindClosestFreeSegment(const CombatCoverSegment & arSegment, float afWidth, float afCoverOffset, CombatCoverSegment & arClosestSegment) const;
    bool FindSegmentIntersection(const CombatCoverSegment & arSegment1, const CombatCoverSegment & arSegment2, float afWidth, CombatCoverSegment & arIntersectionSegment) const;
    CombatCoverEdge CoverEdge;  // 0x0
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;  // 0x58
};

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatCoverMap();
    ~CombatCoverMap();
    bool FindCoverReservations(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearch * apCoverSearch, BSTSmallArray<float, 32> & arOffsetArray) const;
    bool ReserveCover(CombatCoverLocation * apCoverLocation);
    CombatCoverLocation * ReserveCover(const CombatCoverEdge & arCoverEdge, const CombatCoverEdgeSegment & arCoverEdgeSegment, const CombatCoverSearch * apCoverSearch, float afCoverOffset);
    void UnreserveCover(CombatCoverLocation * apCoverLocation);
    void FindUnreservedSegment(const CombatCoverEdge & arCoverEdge, float afOffset, CombatCoverSegment & arSegment) const;
    void ValidateCoverEdges();
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor);
protected:
    BSTHashMap<unsigned int, CombatCoverReservation *, BSTDefaultScatterTable> CoverMap;  // 0x8
    BSReadWriteLock Lock;  // 0x38
};
