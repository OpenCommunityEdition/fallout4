#include <float.h>
#include "bscore/bscoremath.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocationpointradius.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<GameSettingCollection> fDefaultAngleTolerance;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius() : Point(NiPoint3::INFINITY_POINT3), pParentCell(0), pWorldSpace(0),
                                                             fRadius(0.0f), fOrientation(0.0f), bShouldOrient(false),
                                                             bPreferSoftPathing(true) {}

IAIWorldLocation *BGSAIWorldLocationPointRadius::Clone() const {
    AutoMemContext memContext(MC_AI_PROCESS, true, __FILE__, __LINE__);
    return Allocate(Point, pParentCell, pWorldSpace, fRadius);
}

float BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom(TESObjectREFR *apThatRef) const {
    float fdistance = FLT_MAX;
    if (IsInSameSpaceAs(apThatRef)) {
        NiPoint3 delta = Point;
        delta -= apThatRef->GetLocationOnReference();
        fdistance = delta.SqrLength();
    }
    return fdistance;
}

bool BGSAIWorldLocationPointRadius::IsRefAt(TESObjectREFR *apThatRef) const {
    bool batLocation = false;
    if (IsInSameSpaceAs(apThatRef)) {
        float dz = apThatRef->GetLocationOnReference().z - Point.z;
        if (!((dz < 0.0f ? -dz : dz) > fRadius)) {
            float dx = apThatRef->GetLocationOnReference().x - Point.x;
            float dy = apThatRef->GetLocationOnReference().y - Point.y;
            batLocation = dx * dx + dy * dy <= fRadius * fRadius;
        }
    }
    return batLocation;
}

float BGSAIWorldLocationPointRadius::GetOrientation() const {
    return fOrientation;
}

const NiPoint3 &BGSAIWorldLocationPointRadius::GetLocationCoord() const {
    return Point;
}

TESObjectCELL *BGSAIWorldLocationPointRadius::GetParentCell() const {
    return pParentCell;
}

TESWorldSpace *BGSAIWorldLocationPointRadius::GetWorldSpace() const {
    return pWorldSpace;
}

bool BGSAIWorldLocationPointRadius::IsMobile() const {
    return false;
}

bool BGSAIWorldLocationPointRadius::GetPathingShouldOrientAtEnd() const {
    return bShouldOrient;
}

float BGSAIWorldLocationPointRadius::GetPathingOrientAtEndTolerance() const {
    return DEG_TO_RAD * fDefaultAngleTolerance.uValue.f;
}

bool BGSAIWorldLocationPointRadius::GetPreferSoftPathing() const {
    return bPreferSoftPathing;
}

void BGSAIWorldLocationPointRadius::SetRadius(float afRadius) {
    fRadius = afRadius;
}

void BGSAIWorldLocationPointRadius::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&Point, 12);
    apLoadGameBuffer->LoadFormID(pParentCell);
    apLoadGameBuffer->LoadFormID(pWorldSpace);
    apLoadGameBuffer->LoadData(&fRadius, 4);
    apLoadGameBuffer->LoadData(&fOrientation, 4);
    apLoadGameBuffer->LoadData(&bShouldOrient, 1);
    apLoadGameBuffer->LoadData(&bPreferSoftPathing, 1);
}

void BGSAIWorldLocationPointRadius::InitLoadGame(BGSLoadFormBuffer *) {
}
