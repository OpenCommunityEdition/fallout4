#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class CellLoaderTask;
class ExteriorCellLoader;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;
struct CELL_LOAD_DATA;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class NiPointer;
template <class T> struct BSAutoLockReadLockPolicy;

struct CELL_LOAD_DATA {
    CELL_LOAD_DATA(TESObjectCELL *apInterior, bool abFull3D);
    CELL_LOAD_DATA(int aiX, int aiY, TESWorldSpace *apWorld, bool abFull3D, bool abPreload);
    CELL_LOAD_DATA();
    TESWorldSpace *pWorld;
    TESObjectCELL *pCell;
    int iX;
    int iY;
    unsigned int uiState;
    bool bFull3D;
    bool bInterior;
    bool bPreload;
};

class CellLoaderTask : public IOTask {
public:
    CellLoaderTask(ExteriorCellLoader *apLoader, TESObjectCELL *apInterior, bool abFull3D, IO_TASK_PRIORITY aePriority);
    CellLoaderTask(ExteriorCellLoader *apLoader, int aiX, int aiY, TESWorldSpace *apWorld, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload);
    virtual ~CellLoaderTask();
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
    virtual void Cancel(BS_TASK_STATE, void *);
    virtual bool GetDescription(char *apDescription, unsigned int aiBufferSize) const;
    virtual void GenerateKey();
    const CELL_LOAD_DATA &QCellData() const { return CellData; }
    unsigned int GetKey() const;
    bool GetCanCancel();
    bool GetCanAttach();
    void CancelAuxLoad();
private:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader *pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;
};

class ExteriorCellLoader {
public:
    typedef BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> MapType;
    ExteriorCellLoader();
    ~ExteriorCellLoader();
    static void Initialize();
    static void Release();
    bool CellIsQueued(TESObjectCELL *apInterior) const;
    bool CellIsQueued(short aiCellX, short aiCellY) const;
    void GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask> &aspTask) const;
    void QueueCellLoad(TESWorldSpace *apWorld, short aiCellX, short aiCellY, bool abFull3D);
    void QueueCellLoad(TESObjectCELL *apInterior, TESWorldSpace *apWorld, short aiCellX, short aiCellY, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload);
    void CancelAllCellLoads();
    unsigned int TryCancelTasks();
    void WaitForTasks();
    void PostProcessCompletedTasks();
    void RemoveCell(unsigned int auiInteriorID);
    void RemoveCell(short aiCellX, short aiCellY);
    void TryCancelInterior(unsigned int auiInteriorID);
    unsigned int QueuedCellCount() const;
    void FinishLoadingAllQueuedCells();
    static void LoadCellData(CELL_LOAD_DATA &arCellData);
    void AttachLoadedCell(TESObjectCELL *apCell, bool abPreload);
    const BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> &QQueuedCells(BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> &arLockAcqire) const;
protected:
    void ClearData();
    BSReadWriteLock MapLock;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;
};
