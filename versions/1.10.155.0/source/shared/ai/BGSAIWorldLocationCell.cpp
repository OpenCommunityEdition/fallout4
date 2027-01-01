#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bstcreatefactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocationcell.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell() : pCell(0), Point(NiPoint3::ZERO) {}

BGSAIWorldLocationInteriorCell *BGSAIWorldLocationInteriorCell::Allocate(TESObjectCELL *apCell) {
    IAIWorldLocation *node = const_cast<IBSTCreator<IAIWorldLocation> *>(LocFactory)->Create();
    static_cast<BGSAIWorldLocationInteriorCell *>(node)->pCell = apCell;
    NiPoint3 unusedRotationInfo;
    apCell->DetermineCOCPlacement(static_cast<BGSAIWorldLocationInteriorCell *>(node)->Point, unusedRotationInfo);
    return static_cast<BGSAIWorldLocationInteriorCell *>(node);
}

IAIWorldLocation *BGSAIWorldLocationInteriorCell::Clone() const {
    AutoMemContext memContext(MC_AI_PROCESS, true, __FILE__, __LINE__);
    TESObjectCELL *pCell2 = pCell;
    IAIWorldLocation *pCreate = LocFactory->Create();
    static_cast<BGSAIWorldLocationInteriorCell *>(pCreate)->pCell = pCell2;
    NiPoint3 kPoint3;
    pCell2->DetermineCOCPlacement(static_cast<BGSAIWorldLocationInteriorCell *>(pCreate)->Point, kPoint3);
    return pCreate;
}

float BGSAIWorldLocationInteriorCell::GetRefDistanceSqFrom(TESObjectREFR *apThatRef) const {
    if (apThatRef->GetParentCell() == pCell)
        return 0.0f;
    return FLT_MAX;
}

bool BGSAIWorldLocationInteriorCell::IsRefAt(TESObjectREFR *apThatRef) const {
    bool batLocation = false;
    if (apThatRef->GetParentCell() == pCell)
        batLocation = true;
    return batLocation;
}

bool BGSAIWorldLocationInteriorCell::IsSpherical() const {
    return false;
}

bool BGSAIWorldLocationInteriorCell::GetPreferSoftPathing() const {
    return true;
}

void BGSAIWorldLocationInteriorCell::InitLoadGame(BGSLoadFormBuffer *) {
}
