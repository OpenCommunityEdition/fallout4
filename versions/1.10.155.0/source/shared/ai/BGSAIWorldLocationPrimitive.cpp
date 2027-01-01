#include "bscore/bscoremath.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bssystem/bstcreatefactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/iaiworldlocation.h"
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

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSAIWorldLocationPrimitive::GetAsRef() const {
    return hRef;
}

float BGSAIWorldLocationPrimitive::GetPathingOrientAtEndTolerance() const {
    return DEG_TO_RAD * fDefaultAngleTolerance.uValue.f;
}

bool BGSAIWorldLocationPrimitive::IsSpherical() const {
    return false;
}

bool BGSAIWorldLocationPrimitive::GetPreferSoftPathing() const {
    return true;
}

void BGSAIWorldLocationPrimitive::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hRef);
    apLoadGameBuffer->LoadData(&bResolved, 1);
}

void BGSAIWorldLocationPrimitive::InitLoadGame(BGSLoadFormBuffer *) {
    Setup();
}
