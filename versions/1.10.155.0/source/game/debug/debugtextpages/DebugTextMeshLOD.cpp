#include "game/debug/debugtextpages/debugtextmeshlod.h"
#include "game/debug/debugtextpages/debugtextmeshlod.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextMeshLOD, "MeshLOD")

DebugTextMeshLOD::DebugTextMeshLOD(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

unsigned int DoPrintMeshLODGeom::QCount() const {
    return uiCount;
}
