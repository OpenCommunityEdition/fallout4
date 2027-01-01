#include "bsmain/xinisetting.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"

SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);

SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration",
    false);

void NavMesh::Save() {}

bool NavMesh::SavesBefore(TESForm *apForm) {
    return false;
}

bool NavMesh::SavesBefore(FORM *apForm) {
    return false;
}

bool NavMesh::ProcessBeforeSave() {
    return false;
}

void NavMesh::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::FinishLoadGame(apLoadGameBuffer);
}
