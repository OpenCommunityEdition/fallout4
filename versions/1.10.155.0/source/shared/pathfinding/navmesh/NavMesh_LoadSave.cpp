#include "bscore/bstarray.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/world/tesobjectcell.h"

SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);

SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration",
    false);

void NavMesh::Save() {}

void NavMesh::GetFormDetailedString(char *apDest, unsigned int auiSize) const {
    char cellString[512];
    TESObjectCELL *pcell = const_cast<NavMesh *>(this)->GetParentCell();
    if (pcell)
        pcell->GetFormDetailedString(cellString, 512);
    else
        cellString[0] = '\0';
    BSsprintf(apDest, auiSize, "NavMesh (%08X) with %u Triangles in Cell %s", GetFormID(), Triangles.QSize(), cellString);
}

bool NavMesh::SavesBefore(TESForm *apForm) {
    return false;
}

bool NavMesh::SavesBefore(FORM *apForm) {
    return false;
}

bool NavMesh::ProcessBeforeSave() {
    return false;
}

void NavMesh::ForceSetFormID(unsigned int aiID) {
    TESForm::SetFormID(aiID, false);
    if (aiID)
        pNavmeshInfo = BSNavmeshInfoMap::QInstance().GetNavmeshInfo(aiID);
}

void NavMesh::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::FinishLoadGame(apLoadGameBuffer);
}
