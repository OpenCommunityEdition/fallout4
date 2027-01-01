#include <intrin.h>
#include <math.h>
#include "bscore/bscoremath.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bssystem/bstcreatefactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
extern TESObjectSTAT *pXMarker;

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> &aspRef,
    float afRadius) : hRef(aspRef->GetHandle()) {
    fRadius = 0.0f;
    fHeight = BSMAX(afRadius, fAIMinLocationHeight.uValue.f);
    TESBoundObject *pbound = aspRef->GetObjectReference();
    bPreferSoftPathing = true;
    if (pbound->IsHeadingMarker() || pbound == pXMarker) {
        fRadius = BSMAX(afRadius, fAIMarkerDestinationRadius.uValue.f);
        fAngleTolerance = DEG_TO_RAD * fHeadingMarkerAngleTolerance.uValue.f;
    } else if (aspRef->IsFurniture()) {
        fRadius = BSMAX(afRadius, fAIFurnitureDestinationRadius.uValue.f);
        fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
    } else {
        bool bpadRadius = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
        fAngleTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD;
        fRadius = bpadRadius ? fAIDistanceRadiusMinLocation.uValue.f : afRadius;
        bPreferSoftPathing = bpadRadius;
    }
}

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> &aspRef, float afRadius,
    float afHeight) : hRef(aspRef->GetHandle()) {
    fRadius = 0.0f;
    fHeight = BSMAX(afHeight, fAIMinLocationHeight.uValue.f);
    TESBoundObject *pbound = aspRef->GetObjectReference();
    if (!pbound->IsHeadingMarker() && pbound != pXMarker) {
        if (aspRef->IsFurniture()) {
            fRadius = BSMAX(afRadius, fAIFurnitureDestinationRadius.uValue.f);
            fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * 0.017453292f;
            bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
        } else {
            bool bpadRadius = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
            fAngleTolerance = fDefaultAngleTolerance.uValue.f * 0.017453292f;
            if (bpadRadius)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
            fRadius = afRadius;
            bPreferSoftPathing = bpadRadius;
        }
    } else {
        fRadius = BSMAX(afRadius, fAIMarkerDestinationRadius.uValue.f);
        fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * 0.017453292f;
        bPreferSoftPathing = true;
    }
}

BGSAIWorldLocationRefRadius *BGSAIWorldLocationRefRadius::Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) {
    BGSAIWorldLocationRefRadius *presult = static_cast<BGSAIWorldLocationRefRadius *>(const_cast<IBSTCreator<IAIWorldLocation> *>(LocFactory)->Create());
    presult->hRef = aspRef->GetHandle();
    float height = fAIMinLocationHeight.uValue.f;
    if (afRadius > fAIMinLocationHeight.uValue.f)
        height = afRadius;
    presult->fHeight = height;
    TESBoundObject *pbound = aspRef->GetObjectReference();
    if (!(!pbound->IsHeadingMarker() && pbound != pXMarker)) {
        if (afRadius <= fAIMarkerDestinationRadius.uValue.f)
            afRadius = fAIMarkerDestinationRadius.uValue.f;
        presult->fRadius = afRadius;
        float angleTolerance = DEG_TO_RAD * fHeadingMarkerAngleTolerance.uValue.f;
        bool *pData = &presult->bPreferSoftPathing;
        *pData = true;
        presult->fAngleTolerance = angleTolerance;
    } else {
        if (aspRef->IsFurniture()) {
            float radius = fAIFurnitureDestinationRadius.uValue.f;
            if (afRadius > fAIFurnitureDestinationRadius.uValue.f)
                radius = afRadius;
            presult->fRadius = radius;
            presult->fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
            presult->bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
            return presult;
        }
        bool bpadRadius = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
        presult->fAngleTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD;
        if (bpadRadius)
            afRadius = fAIDistanceRadiusMinLocation.uValue.f;
        presult->fRadius = afRadius;
        presult->bPreferSoftPathing = bpadRadius;
    }
    return presult;
}

BGSAIWorldLocationRefRadius *BGSAIWorldLocationRefRadius::Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius, float afHeight) {
    BGSAIWorldLocationRefRadius *presult = static_cast<BGSAIWorldLocationRefRadius *>(const_cast<IBSTCreator<IAIWorldLocation> *>(LocFactory)->Create());
    presult->hRef = aspRef->GetHandle();
    presult->fHeight = BSMAX(afHeight, fAIMinLocationHeight.uValue.f);
    TESBoundObject *pbound = aspRef->GetObjectReference();
    if (pbound->IsHeadingMarker() || pbound == pXMarker) {
        presult->fRadius = BSMAX(afRadius, fAIMarkerDestinationRadius.uValue.f);
        presult->fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * (3.1415927f / 180.0f);
        presult->bPreferSoftPathing = true;
    } else if (aspRef->IsFurniture()) {
        presult->fRadius = BSMAX(afRadius, fAIFurnitureDestinationRadius.uValue.f);
        presult->fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * (3.1415927f / 180.0f);
        presult->bPreferSoftPathing = afRadius <= fAIFurnitureDestinationRadius.uValue.f;
    } else {
        bool bpadRadius = afRadius < fAIDistanceRadiusForceToMinLocation.uValue.f;
        presult->fAngleTolerance = fDefaultAngleTolerance.uValue.f * (3.1415927f / 180.0f);
        presult->fRadius = bpadRadius ? fAIDistanceRadiusMinLocation.uValue.f : afRadius;
        presult->bPreferSoftPathing = bpadRadius;
    }
    return presult;
}

bool BGSAIWorldLocationRefRadius::IsRefAt(TESObjectREFR *apThatRef) const {
    bool batLocation = false;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
    if (spref && IsInSameSpaceAs(apThatRef)) {
        if (fabsf(apThatRef->GetLocationOnReference().z - spref->GetLocationOnReference().z) <= fHeight) {
            float dx = apThatRef->GetLocationOnReference().x - spref->GetLocationOnReference().x;
            float dy = apThatRef->GetLocationOnReference().y - spref->GetLocationOnReference().y;
            batLocation = dx * dx + dy * dy <= fRadius * fRadius;
        }
    }
    return batLocation;
}

const NiPoint3 &BGSAIWorldLocationRefRadius::GetLocationCoord() const {
    NiPointer<TESObjectREFR> object;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, object);
    if (object) {
        TESObjectREFR *base = object;
        return base->GetLocationOnReference();
    }
    return NiPoint3::INFINITY_POINT3;
}

bool BGSAIWorldLocationRefRadius::IsMobile() const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
    return spref && spref->CanBeMoved();
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSAIWorldLocationRefRadius::GetAsRef() const {
    return hRef;
}

float BGSAIWorldLocationRefRadius::GetPathingOrientAtEndTolerance() const {
    return fAngleTolerance;
}

bool BGSAIWorldLocationRefRadius::IsValid() const {
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(hRef) && (GetWorldSpace() || GetParentCell());
}

bool BGSAIWorldLocationRefRadius::GetPreferSoftPathing() const {
    return bPreferSoftPathing;
}

void BGSAIWorldLocationRefRadius::SetRadius(float afRadius) {
    fRadius = afRadius;
}

void BGSAIWorldLocationRefRadius::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hRef);
    apLoadGameBuffer->LoadDataEndian(&fRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fHeight, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fAngleTolerance, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bPreferSoftPathing, 1, 1);
}

void BGSAIWorldLocationRefRadius::InitLoadGame(BGSLoadFormBuffer *) {
}
