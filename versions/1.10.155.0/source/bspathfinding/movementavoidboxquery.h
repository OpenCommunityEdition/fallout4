#pragma once
#include "bspathfinding/bspathinglocation.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementAvoidBoxQuery;

class MovementAvoidBoxQuery {
public:
    MovementAvoidBoxQuery(const MovementAvoidBoxQuery & arAvoidBoxQuery) :
        Location(arAvoidBoxQuery.Location),
        fRadius(arAvoidBoxQuery.fRadius),
        fHeightOffset(arAvoidBoxQuery.fHeightOffset),
        fZAngle(arAvoidBoxQuery.fZAngle) {
    }
    MovementAvoidBoxQuery(const BSPathingLocation &, float, float, float);
    MovementAvoidBoxQuery() : fRadius(FLT_MAX), fHeightOffset(FLT_MAX), fZAngle(FLT_MAX) {}
    ~MovementAvoidBoxQuery() {}
    const MovementAvoidBoxQuery & operator=(const MovementAvoidBoxQuery &);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    BSPathingLocation Location;  // 0x0
    float fRadius;  // 0x30
    float fHeightOffset;  // 0x34
    float fZAngle;  // 0x38
};
