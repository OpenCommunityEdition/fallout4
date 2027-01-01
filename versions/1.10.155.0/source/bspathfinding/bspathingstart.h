#pragma once
#include "bspathfinding/bspathinglocation.h"

class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;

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
    BSPathingStart(const BSPathingStart & arStart);
    BSPathingStart(const BSPathingLocation & arLocation, BSPathingStart::START_TANGENT_TYPE aeType, float aTangent);
    BSPathingStart(BSPathingStart::START_TANGENT_TYPE aeType, float aTangent);
    ~BSPathingStart();
    const BSPathingStart & operator=(const BSPathingStart & arStart);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void SetLocation(const BSPathingLocation & arDestination);
    BSPathingLocation & QLocation();
    const BSPathingLocation & QLocation() const;
    float QTangent() const;
    void SetTangent(const float aTangent);
    BSPathingStart::START_TANGENT_TYPE QTangentType() const;
    void SetTangentType(BSPathingStart::START_TANGENT_TYPE aeType);
    bool QSelected() const;
    void SetSelected(bool aValue);
    bool QStartsMoving() const;
    void SetStartsMoving(bool aValue);
    bool ResolveNavMeshInfo();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter & arFilter);
    bool ResolveToClosestNavmeshAndTriangle();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter);
    void ClearLocationTriangleData();
private:
    BSPathingLocation Location;  // 0x0
    float Tangent;  // 0x30
};
