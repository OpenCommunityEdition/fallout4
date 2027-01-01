#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

extern IOManager *pIOManager;
int BSsprintf(char *, unsigned __int64, const char *, ...);

SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);

CELL_LOAD_DATA::CELL_LOAD_DATA() : pWorld(0), pCell(0), iX(0), iY(0), uiState(0), bFull3D(false), bInterior(false), bPreload(false) {}

CELL_LOAD_DATA::CELL_LOAD_DATA(int aiX, int aiY, TESWorldSpace *apWorld, bool abFull3D, bool abPreload) : pWorld(apWorld), pCell(0),
                               iX(aiX), iY(aiY), uiState(0), bFull3D(abFull3D), bInterior(false), bPreload(abPreload) {}

CELL_LOAD_DATA::CELL_LOAD_DATA(TESObjectCELL *apInterior, bool abFull3D) : pWorld(0), pCell(apInterior), iX(0), iY(0), uiState(0),
                               bFull3D(abFull3D), bInterior(true), bPreload(false) {}

CellLoaderTask::~CellLoaderTask() {}

void CellLoaderTask::CancelAuxLoad() {
    if (spAuxLoadTask)
        pIOManager->TryCancelTask(spAuxLoadTask, 0);
}

bool CellLoaderTask::GetDescription(char *apDescription, unsigned int aiBufferSize) const {
    if (CellData.bInterior) {
        if (CellData.pCell)
            BSsprintf(apDescription, aiBufferSize, "CellLoaderTask for interior cell '%s' (%08X)", CellData.pCell->GetFormEditorID(),
                CellData.pCell->GetFormID());
        else
            BSsprintf(apDescription, aiBufferSize, "CellLoaderTask for interior cell NONE (canceled)");
    } else {
        BSsprintf(apDescription, aiBufferSize, "CellLoaderTask for cell ( %i, %i )", CellData.iX, CellData.iY);
    }
    return true;
}

ExteriorCellLoader::~ExteriorCellLoader() {
    ClearData();
}

void ExteriorCellLoader::QueueCellLoad(TESWorldSpace *apWorld, short aiCellX, short aiCellY, bool abFull3D) {
    QueueCellLoad(0, apWorld, aiCellX, aiCellY, abFull3D, IO_TASK_PRIORITY_CRITICAL, false);
}

void ExteriorCellLoader::CancelAllCellLoads() {
    ClearData();
}
