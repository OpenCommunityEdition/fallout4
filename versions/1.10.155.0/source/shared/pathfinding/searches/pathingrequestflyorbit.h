#pragma once
#include "shared/pathfinding/searches/pathingrequestfly.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFlyOrbit;

class PathingRequestFlyOrbit : public PathingRequestFly {
public:
    enum DIRECTION {
        DIR_BEST_FIT,
        DIR_CW,
        DIR_CCW,
    };
    PathingRequestFlyOrbit(const PathingRequestFlyOrbit & aRequest);
    PathingRequestFlyOrbit(float afRadius, PathingRequestFlyOrbit::DIRECTION aeDirection);
    PathingRequestFlyOrbit();
    PathingRequestFlyOrbit & operator=(const PathingRequestFlyOrbit & aRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    float QRadius() const { return fRadius; }
    void SetRadius(float afRadius) { fRadius = afRadius; }
    PathingRequestFlyOrbit::DIRECTION QDirection() const { return eDirection; }
private:
    float fRadius;  // 0x160
    PathingRequestFlyOrbit::DIRECTION eDirection;  // 0x164
};
