#include <intrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sky/sky.h"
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

unsigned int CellLoaderTask::GetKey() const {
    if (CellData.bInterior)
        return CellData.pCell ? CellData.pCell->GetFormID() : 0;
    return TESWorldSpace::GetKeyForCellCoord(CellData.iX, CellData.iY);
}

void CellLoaderTask::Run() {
    if (BSAtomicCompareExchange(reinterpret_cast<int *>(&CellData.uiState), 0, 1))
        return;
    ExteriorCellLoader::LoadCellData(CellData);
    if (CellData.pCell) {
        CellData.pCell->QueueReferences(!CellData.bFull3D);
        if (!CellData.pCell->GetInterior()) {
            Sky *pSky = tes->GetSky();
            if (static_cast<unsigned int>(pSky->GetMode()) <= 1) {
                NiPoint3 loc(static_cast<float>(CellData.iX), static_cast<float>(CellData.iY), 0.0f);
                pSky->Preload(CellData.pCell, loc);
            }
        }
    }
    bool bcanceled;
    if (CellData.bInterior)
        bcanceled = !CellData.pCell || !pLoader->CellIsQueued(CellData.pCell);
    else
        bcanceled = !pLoader->CellIsQueued(CellData.iX, CellData.iY);
    if (bcanceled) {
        TESObjectCELL *pCell = CellData.pCell;
        CellData.uiState = 6;
        if (pCell) {
            TESDataHandler::QInstance().UnloadCell(pCell);
            CellData.pCell = 0;
        }
    } else {
        CellData.uiState = 2;
    }
}

void CellLoaderTask::CancelAuxLoad() {
    if (spAuxLoadTask)
        pIOManager->TryCancelTask(spAuxLoadTask, nullptr);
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

bool CellLoaderTask::GetCanCancel() {
    return !BSAtomicCompareExchange(reinterpret_cast<int *>(&CellData.uiState), 0, 6);
}

bool CellLoaderTask::GetCanAttach() {
    long previous = BSAtomicCompareExchange(reinterpret_cast<int *>(&CellData.uiState), 2, 3);
    return static_cast<unsigned int>(previous - 2) <= 1;
}

ExteriorCellLoader::~ExteriorCellLoader() {
    ClearData();
}

void ExteriorCellLoader::ClearData() {
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask> > localmap;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(MapLock);
        localmap.Swap(QueuedCellMap);
    }

    // First what has not begun yet, then the others.
    localmap.ConditionalRemove([](unsigned int, const NiPointer<CellLoaderTask> &arspTask, bool &arbRemove) -> BSContainer::ForEachResult {
        arspTask->CancelAuxLoad();
        arbRemove = pIOManager->TryCancelTask(arspTask, nullptr);
        return BSContainer::Continue;
    });
    localmap.ClearEach([](unsigned int, const NiPointer<CellLoaderTask> &arspTask) -> BSContainer::ForEachResult {
        pIOManager->CancelTask(arspTask, nullptr);
        return BSContainer::Continue;
    });
}

void ExteriorCellLoader::QueueCellLoad(TESWorldSpace *apWorld, short aiCellX, short aiCellY, bool abFull3D) {
    QueueCellLoad(0, apWorld, aiCellX, aiCellY, abFull3D, IO_TASK_PRIORITY_CRITICAL, false);
}

void ExteriorCellLoader::CancelAllCellLoads() {
    ClearData();
}

unsigned int ExteriorCellLoader::QueuedCellCount() const {
    return QueuedCellMap.QSize();
}

void ExteriorCellLoader::FinishLoadingAllQueuedCells() {
    while (QueuedCellMap.QSize())
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
}
