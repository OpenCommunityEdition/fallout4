#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"

extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pRoomMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pSplineEndpointMarker;

bool TESBoundObject::GetRequiresHelperObject() const {
    return this == pBoundMarker || this == pPlaneMarker || this == pRoomMarker || this == pPortalMarker || this == pCollisionMarker || this == pWaterCurrentMarker || this == pWaterCurrentZoneMarker || this == pSplineEndpointMarker;
}
