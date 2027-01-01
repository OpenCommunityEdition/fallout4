#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsjobs.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/gridarray.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern float fCellAppTime;
void UpdateManagedNodesJob(void *);
#undef BS_FILE
#define BS_FILE "..\\Shared\\Misc\\GridCell.cpp"

SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
SettingT<INISettingCollection> bQueueCellAttachDetach("bQueueCellAttachDetach:General", true);
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);

namespace {

BSSpinLock AttachDetachQueueLock;

}  // namespace

GridCell *GridCellArray::Get(unsigned int aiX, unsigned int aiY) const {
    if (aiX < iDimension && aiY < iDimension)
        return &pGridCellA[aiX * iDimension + aiY];
    return 0;
}

void GridCellArray::Set(unsigned int aiX, unsigned int aiY, GridCell *apGridCell) {
    if (aiX < iDimension && aiY < iDimension) {
        if (apGridCell)
            pGridCellA[aiX * iDimension + aiY].pCell = apGridCell->pCell;
        else
            ClearItem(aiX, aiY);
    }
}

void GridCellArray::Set(unsigned int aiX, unsigned int aiY, TESObjectCELL *apCell) {
    if (apCell) {
        GridCell *pgridcell = aiX < GetDimension() && aiY < GetDimension() ? &pGridCellA[aiX * GetDimension() + aiY] : 0;
        pgridcell->pCell = apCell;
    } else {
        ClearItem(aiX, aiY);
    }
}

bool GridCellArray::HasPendingAttachDetach() const {
    return QueuedDetachA.QSize() != 0 || QueuedAttachA.QSize() != 0;
}

void UpdateManagedNodesJob(void *apData) {
    if (apData)
        static_cast<TESObjectCELL *>(apData)->UpdateManagedNodes(fCellAppTime);
}

void GridCellArray::ClearItem(unsigned int aiX, unsigned int aiY) {
    (aiX < GetDimension() && aiY < GetDimension() ? &pGridCellA[aiX * GetDimension() + aiY] : 0)->pCell = 0;
    bLandAttached = false;
}

void GridCellArray::MoveItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2) {
    GridCell *pGridCell = aiX1 < iDimension && aiY1 < iDimension ? &pGridCellA[aiX1 * iDimension + aiY1] : 0;
    if (aiX2 < iDimension && aiY2 < iDimension) {
        if (pGridCell)
            pGridCellA[iDimension * aiX2 + aiY2].pCell = pGridCell->pCell;
        else
            ClearItem(aiX2, aiY2);
    }
}

void GridCellArray::UpdateDistantLandBlending() {
    unsigned int uiDimension = iDimension;
    for (unsigned int i = 0; i < uiDimension; ++i) {
        unsigned int uiValue = 0;
        do {
            if (i < iDimension && uiValue < iDimension) {
                GridCell *pGridCell = &pGridCellA[uiValue + iDimension * i];
                if (pGridCell && pGridCell->pCell)
                    pGridCell->pCell->GetLand()->InitDistantTextureBlending();
            }
            ++uiValue;
        } while (uiValue < uiDimension);
    }
}

void GridCellArray::RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> > &arOutRefsToMoveToNewSpacesA) {
    unsigned int uiDimension = iDimension;
    for (unsigned int i = 0; i < uiDimension; ++i) {
        unsigned int uiValue = uiDimension;
        for (unsigned int j = 0; j < uiValue; ++j) {
            if (i < uiValue && j < uiValue) {
                GridCell *pGridCell = &pGridCellA[j + uiValue * i];
                if (pGridCell && pGridCell->pCell)
                    pGridCell->pCell->RunReferenceMovement(arOutRefsToMoveToNewSpacesA);
            }
            uiValue = iDimension;
        }
        uiDimension = iDimension;
    }
}

void GridCellArray::UpdateManagedNodes(float afTime, BSJobs::JobList *apJobList) {
    unsigned int uiDimension = iDimension;
    for (unsigned int i = 0; i < uiDimension; ++i) {
        unsigned int uiValue = 0;
        do {
            GridCell *pGridCell = i < iDimension && uiValue < iDimension ? &pGridCellA[uiValue + iDimension * i] : 0;
            if (pGridCell->pCell) {
                if (apJobList)
                    apJobList->AddJob(UpdateManagedNodesJob, pGridCell->pCell, 0);
                else
                    pGridCell->pCell->UpdateManagedNodes(afTime);
            }
            ++uiValue;
        } while (uiValue < uiDimension);
    }
}

void GridCellArray::RunAnimations(const RunAnimationsParams &arParams) const {
    unsigned int uiDimension = iDimension;
    for (unsigned int i = 0; i < uiDimension; ++i) {
        unsigned int uiValue = uiDimension;
        for (unsigned int j = 0; j < uiValue; ++j) {
            GridCell *pGridCell = i < uiValue && j < uiValue ? &pGridCellA[j + uiValue * i] : 0;
            if (pGridCell->pCell)
                pGridCell->pCell->RunAnimations(arParams);
            uiValue = iDimension;
        }
        uiDimension = iDimension;
    }
}

void GridCellArray::ShowLandBorders(bool abShow) {
    for (unsigned int x = 0; x < iDimension; ++x) {
        for (unsigned int y = 0; y < iDimension; ++y) {
            TESObjectCELL *pCell = (x < iDimension && y < iDimension ? &pGridCellA[x * iDimension + y] : 0)->pCell;
            if (pCell && pCell->GetAttached()) {
                TESObjectLAND *pland = pCell->GetLand();
                if (pland)
                    pland->DrawLandBorder(abShow, 0);
            }
        }
    }
}

void GridCellArray::ClearItemForCell(TESObjectCELL *apCell) {
    unsigned int uiDimension = iDimension;
    for (unsigned int i = 0; i < uiDimension; ++i) {
        unsigned int uiValue = uiDimension;
        for (unsigned int j = 0; j < uiValue; ++j) {
            if ((i < uiValue && j < uiValue ? &pGridCellA[j + uiValue * i] : 0)->pCell == apCell)
                ClearItem(i, j);
            uiValue = iDimension;
        }
        uiDimension = iDimension;
    }
}

void GridCellArray::EnableQueuedCellAttachDetach(bool abEnable) {
    if (abEnable) {
        BSASSERT(603, CellAttachDetachQueueDisabled > 0, "EnableQueuedCellAttachDetach enable/disable mismatch");
        --CellAttachDetachQueueDisabled;
    } else {
        if (CellAttachDetachQueueDisabled == 0)
            PerformQueuedCellAttachDetach(true);
        ++CellAttachDetachQueueDisabled;
    }
}
