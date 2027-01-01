#include <intrin.h>
#include <math.h>
#include "bscore/bscoremath.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bssystem/bstcreatefactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

BGSAIWorldLocationPrimitive *BGSAIWorldLocationPrimitive::Allocate(const NiPointer<TESObjectREFR> &aspRef) {
    IAIWorldLocation *task = const_cast<IBSTCreator<IAIWorldLocation> *>(LocFactory)->Create();
    static_cast<BGSAIWorldLocationPrimitive *>(task)->hRef = aspRef->GetHandle();
    static_cast<BGSAIWorldLocationPrimitive *>(task)->Setup();
    return static_cast<BGSAIWorldLocationPrimitive *>(task);
}

const NiPoint3 &BGSAIWorldLocationPrimitive::GetLocationCoord() const {
    if (!bResolved)
        const_cast<BGSAIWorldLocationPrimitive *>(this)->Resolve();
    return Point;
}

float BGSAIWorldLocationPrimitive::GetOuterBoundRadius() const {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    TESObjectREFR *pRef = spref;
    if (pRef) {
        float fRadius = pPrim->QRadii().Length();
        return fRadius;
    }
    return 0.0f;
}

float BGSAIWorldLocationPrimitive::GetRadius() const {
    NiPointer<TESObjectREFR> ref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, ref);
    if (ref) {
        float fradius = pPrim->QRadii().y;
        float extent = pPrim->QRadii().x;
        if (extent >= fradius)
            extent = fradius;
        return extent;
    }
    return 0.0f;
}

bool BGSAIWorldLocationPrimitive::IsMobile() const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
    return spref && spref->CanBeMoved();
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSAIWorldLocationPrimitive::GetAsRef() const {
    return hRef;
}

float BGSAIWorldLocationPrimitive::GetPathingOrientAtEndTolerance() const {
    return DEG_TO_RAD * fDefaultAngleTolerance.uValue.f;
}

bool BGSAIWorldLocationPrimitive::IsValid() const {
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(hRef) && (GetWorldSpace() || GetParentCell()) && pPrim;
}

bool BGSAIWorldLocationPrimitive::IsSpherical() const {
    return false;
}

bool BGSAIWorldLocationPrimitive::GetPreferSoftPathing() const {
    return true;
}

float BGSAIWorldLocationPrimitive::GetHeight() const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
    if (spref)
        return pPrim->QRadii().z * 2.0f;
    return 0.0f;
}

void BGSAIWorldLocationPrimitive::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hRef);
    apLoadGameBuffer->LoadData(&bResolved, 1);
}

void BGSAIWorldLocationPrimitive::InitLoadGame(BGSLoadFormBuffer *) {
    Setup();
}
