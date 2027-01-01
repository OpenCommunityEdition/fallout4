#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/sharedenums.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequestFlyLand;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class PathingRequestFlyLand : public PathingRequestFly {
public:
    PathingRequestFlyLand(const PathingRequestFlyLand & arRequest);
    PathingRequestFlyLand();
    PathingRequestFlyLand & operator=(const PathingRequestFlyLand & arRequest);
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    void SetLandingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahLandingRef) { hLandingRef = ahLandingRef; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLandingRef() const { return hLandingRef; }
    void SetGroundLocation(const NiPoint3 & arLocation) {
        GroundLocation.x = arLocation.x;
        GroundLocation.y = arLocation.y;
        GroundLocation.z = arLocation.z;
    }
    const NiPoint3 & QGroundLocation() const { return GroundLocation; }
    void SetLandingType(LANDING_TYPE aeLandingType) { eLandingType = aeLandingType; }
    LANDING_TYPE QLandingType() const { return eLandingType; }
    void SetSearchParams(float aSearchRadius, float aSphereRadius) {
        SearchRadius = aSearchRadius;
        SphereRadius = aSphereRadius;
    }
    float QSearchRadius() const { return SearchRadius; }
    float QSphereRadius() const { return SphereRadius; }
    void SetSearchOverrideGoalAngle(bool abOverride) { bSearchOverrideGoalAngle = abOverride; }
    bool QSearchOverrideGoalAngle() { return bSearchOverrideGoalAngle; }
    void SetSearchMaxAttempts(unsigned short aMaxSearchAttempts) { MaxSearchAttempts = aMaxSearchAttempts; }
    unsigned short QSearchMaxAttempts() const { return MaxSearchAttempts; }
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // 0x160
    NiPoint3 GroundLocation;  // 0x164
    LANDING_TYPE eLandingType;  // 0x170
    float SearchRadius;  // 0x174
    float SphereRadius;  // 0x178
    unsigned short MaxSearchAttempts;  // 0x17c
    bool bSearchOverrideGoalAngle;  // 0x17e
};
