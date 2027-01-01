#include <math.h>
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/builders/pathbuilderflight.local.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"

namespace PathBuilderFlight { bool ValidateFlightPathLocation(const PathingRequestFly &arRequest, NiPoint3 &arLocation, float afRadius); }
namespace PathBuilderFlight { bool BuildFlightActionPath(const BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
namespace PathBuilderFlight { bool BuildFlightHoverPath(const BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
namespace PathBuilderFlight { bool BuildFlightLandPath(const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
namespace PathBuilderFlight { bool BuildFlightOrbitPath(const BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
namespace PathBuilderFlight { bool BuildFlightPath(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
namespace PathBuilderFlight { bool BuildFlightTakeOffPath(const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &); }
extern const float DEG_90;

SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);

namespace {

const float fFlightPathDefaultTurnSpeed = DEG_90;
SettingT<INISettingCollection> bFlightFavorXYCorrectionOnPathFailure("bFlightFavorXYCorrectionOnPathFailure:Pathfinding", true);

}  // namespace

namespace PathBuilderFlight {

ActionInfo::ActionInfo() : pIdle(0), Translation(NiPoint3::ZERO), fDuration(0.0f), fAverageSpeed(0.0f) {}

ActionPathData::ActionPathData() : EntryDir(NiPoint3::ZERO), EntryPos(NiPoint3::ZERO), ActionDir(NiPoint3::ZERO),
                               ActionEndPos(NiPoint3::ZERO), fEntryDist(0.0f) {}

bool PathBuilderFlyPath::BuildPath(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                   BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightPath(aspRequest, aspRetSolution);
}

bool PathBuilderFlyActionPath::BuildPath(const BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                         BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightActionPath(aspRequest, aspRetSolution);
}

bool PathBuilderFlyHoverPath::BuildPath(const BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightHoverPath(aspRequest, aspRetSolution);
}

bool PathBuilderFlyOrbitPath::BuildPath(const BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightOrbitPath(aspRequest, aspRetSolution);
}

bool PathBuilderFlyLandPath::BuildPath(const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                       BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightLandPath(aspRequest, aspRetSolution);
}

bool PathBuilderFlyTakeOffPath::BuildPath(const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                          BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &aspRetSolution) const {
    return BuildFlightTakeOffPath(aspRequest, aspRetSolution);
}

unsigned int GetNextOrbitPoint(PathingRequestFlyOrbit::DIRECTION aeDirectionC, unsigned int auiNumPointsC, unsigned int auiCurPointC) {
    if (aeDirectionC == PathingRequestFlyOrbit::DIR_CCW) {
        if (auiCurPointC == 0)
            return auiNumPointsC - 1;
        return auiCurPointC - 1;
    }
    return (auiCurPointC + 1) % auiNumPointsC;
}

bool ValidateVector(const PathingRequestFly &arRequest, const NiPoint3 &arOrigin, const NiPoint3 &arDest, float afRadius) {
    NiPoint3 destValidated = arDest;
    ValidateFlightPathLocation(arRequest, destValidated, afRadius);
    bool btenable = arDest == destValidated;
    if (btenable) {
        NiPoint3 vec = arDest - arOrigin;
        float fnewHeight = vec.Length();
        if (fnewHeight > 1e-06f) {
            float fLength = 1.0f / fnewHeight;
            vec.x *= fLength;
            vec.y *= fLength;
            vec.z *= fLength;
        } else {
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = 0.0f;
            fnewHeight = 0.0f;
        }
        float fRecip = fnewHeight;
        unsigned int i = static_cast<unsigned int>(fRecip / afRadius);
        for (unsigned int j = 0; j <= i && btenable; ++j) {
            float scalar = j * afRadius;
            NiPoint3 samplePosCorrected = arOrigin + NiPoint3(vec.x * scalar, vec.y * scalar, vec.z * scalar);
            NiPoint3 samplePos = samplePosCorrected;
            ValidateFlightPathLocation(arRequest, samplePos, afRadius);
            btenable = samplePosCorrected == samplePos;
        }
    }
    return btenable;
}

}  // namespace PathBuilderFlight
