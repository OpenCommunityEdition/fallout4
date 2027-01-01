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
    void SetLandingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahLandingRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLandingRef() const;
    void SetGroundLocation(const NiPoint3 & arLocation);
    const NiPoint3 & QGroundLocation() const;
    void SetLandingType(LANDING_TYPE aeLandingType);
    LANDING_TYPE QLandingType() const;
    void SetSearchParams(float aSearchRadius, float aSphereRadius);
    float QSearchRadius() const;
    float QSphereRadius() const;
    void SetSearchOverrideGoalAngle(bool abOverride);
    bool QSearchOverrideGoalAngle();
    void SetSearchMaxAttempts(unsigned short aMaxSearchAttempts);
    unsigned short QSearchMaxAttempts() const;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // 0x160
    NiPoint3 GroundLocation;  // 0x164
    LANDING_TYPE eLandingType;  // 0x170
    float SearchRadius;  // 0x174
    float SphereRadius;  // 0x178
    unsigned short MaxSearchAttempts;  // 0x17c
    bool bSearchOverrideGoalAngle;  // 0x17e
};
