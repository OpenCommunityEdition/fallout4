#include <math.h>
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern TESObjectSTAT *pXMarker;
namespace TESObjectREFR_Util { bool ExistInSameSpace(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2, bool abSameIfSameLandData); }

namespace BGSAIWorldLocationUtils {

bool IsRefAtLocationRef(TESObjectREFR &arTestRef, TESObjectREFR &arLocRef, float afRadius) {
    bool bresult = false;
    if (TESObjectREFR_Util::ExistInSameSpace(&arTestRef, &arLocRef, true)) {
        float fradius = fAIMinLocationHeight.uValue.f;
        if (afRadius > fradius)
            fradius = afRadius;
        TESBoundObject *pbound = arLocRef.GetObjectReference();
        if (pbound->IsHeadingMarker() || pbound == pXMarker) {
            if (afRadius <= fAIMarkerDestinationRadius.uValue.f)
                afRadius = fAIMarkerDestinationRadius.uValue.f;
        } else if (arLocRef.IsFurniture()) {
            if (afRadius <= fAIFurnitureDestinationRadius.uValue.f)
                afRadius = fAIFurnitureDestinationRadius.uValue.f;
        } else if (afRadius <= fAIDistanceRadiusMinLocation.uValue.f)
            afRadius = fAIDistanceRadiusMinLocation.uValue.f;
        float fheight = arTestRef.GetLocationOnReference().z - arLocRef.GetLocationOnReference().z;
        if ((fheight < 0.0f ? -fheight : fheight) <= fradius) {
            float fradiusSqr = arTestRef.GetLocationOnReference().x - arLocRef.GetLocationOnReference().x;
            float dy = arTestRef.GetLocationOnReference().y - arLocRef.GetLocationOnReference().y;
            bresult = fradiusSqr * fradiusSqr + dy * dy <= afRadius * afRadius;
        }
    }
    return bresult;
}

bool IsRefAtLocationPoint(TESObjectREFR &arTestRef, const NiPoint3 &arLocPoint, TESObjectCELL *apLocCell,
    TESWorldSpace *apLocWorldSpace, float afRadius) {
    bool bresult = false;
    TESObjectCELL *plocCell = arTestRef.GetParentCell();
    if (apLocCell && !apLocCell->GetInterior())
        apLocCell = 0;
    if (plocCell && !plocCell->GetInterior())
        plocCell = 0;
    bool bsameSpace = false;
    if (plocCell || apLocCell) {
        bsameSpace = plocCell == apLocCell;
    } else if (apLocWorldSpace)
        bsameSpace = arTestRef.GetWorldSpace() == apLocWorldSpace;
    if (bsameSpace) {
        float fradiusSqr = afRadius;
        float fheight = afRadius * afRadius;
        if (fradiusSqr <= fAIMinLocationHeight.uValue.f)
            fradiusSqr = fAIMinLocationHeight.uValue.f;
        if (fabsf(arTestRef.GetLocationOnReference().z - arLocPoint.z) <= fradiusSqr) {
            float fX = arTestRef.GetLocationOnReference().x;
            float fY = arTestRef.GetLocationOnReference().y;
            float fSq = (fY - arLocPoint.y) * (fY - arLocPoint.y);
            fSq += (fX - arLocPoint.x) * (fX - arLocPoint.x);
            bresult = fSq <= fheight;
        }
    }
    return bresult;
}

}  // namespace BGSAIWorldLocationUtils
