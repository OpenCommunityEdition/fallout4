#pragma once
#include <float.h>
#include "bscore/bsassert.h"
#include "bspathfinding/bspathinglocation.h"

class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bspathfinding\\BSPathingStart.h"

class BSPathingStart {
public:
    enum START_TANGENT_TYPE {
        START_TANGENT_NONE,
        START_TANGENT_SET,
        START_TANGENT_KEEP,
        START_TANGENT_MASK,
    };
    enum FLAGS {
        SELECTED = 4,
        STARTS_MOVING = 8,
    };
    BSPathingStart(const BSPathingStart & arStart) : Location(arStart.Location), Tangent(arStart.Tangent) {}
    BSPathingStart(const BSPathingLocation & arLocation, BSPathingStart::START_TANGENT_TYPE aeType = START_TANGENT_NONE, float aTangent = FLT_MAX) :
        Location(arLocation), Tangent(aTangent) {
        SetTangentType(aeType);
        BSASSERT(52, FLT_MAX == aTangent || QTangentType() == START_TANGENT_SET, "Tangent angle set, but type doesn't support it");
    }
    BSPathingStart(BSPathingStart::START_TANGENT_TYPE aeType = START_TANGENT_NONE, float aTangent = FLT_MAX) : Tangent(aTangent) {
        SetTangentType(aeType);
        BSASSERT(45, FLT_MAX == aTangent || QTangentType() == START_TANGENT_SET, "Tangent angle set, but type doesn't support it");
    }
    ~BSPathingStart() {}
    const BSPathingStart & operator=(const BSPathingStart & arStart) {
        Location = arStart.Location;
        Tangent = arStart.Tangent;
        return *this;
    }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    // The byte of the client stays: it holds the type of the tangent and the flags.
    void SetLocation(const BSPathingLocation & arDestination) {
        unsigned char ucClientByte = Location.QClientByte();
        Location = arDestination;
        Location.SetClientByte(ucClientByte);
    }
    BSPathingLocation & QLocation() { return Location; }
    const BSPathingLocation & QLocation() const { return Location; }
    float QTangent() const { return Tangent; }
    void SetTangent(const float aTangent) { Tangent = aTangent; }
    BSPathingStart::START_TANGENT_TYPE QTangentType() const {
        return static_cast<BSPathingStart::START_TANGENT_TYPE>(Location.QClientByte() & 3);
    }
    void SetTangentType(BSPathingStart::START_TANGENT_TYPE aeType) { Location.SetClientByteMasked(aeType, START_TANGENT_MASK); }
    bool QSelected() const { return ((Location.QClientByte() >> 2) & 1) != 0; }
    void SetSelected(bool aValue) { Location.SetClientByteMasked(aValue ? SELECTED : 0, SELECTED); }
    bool QStartsMoving() const { return ((Location.QClientByte() >> 3) & 1) != 0; }
    void SetStartsMoving(bool aValue) { Location.SetClientByteMasked(aValue ? STARTS_MOVING : 0, STARTS_MOVING); }
    bool ResolveNavMeshInfo();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter & arFilter) { return Location.ResolveNavMeshInfo(arFilter); }
    bool ResolveToClosestNavmeshAndTriangle();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter) {
        return Location.ResolveToClosestNavmeshAndTriangle(arFilter);
    }
    void ClearLocationTriangleData() { Location.ClearTriangleData(); }
private:
    BSPathingLocation Location;  // 0x0
    float Tangent;  // 0x30
};
